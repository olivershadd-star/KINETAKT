// SPDX-License-Identifier: AGPL-3.0-or-later
// TRIG sequencer tests: timing, per-track length/speed, conditions, locks,
// MIDI output, clock, persistence and KICK import.
#include "engine.hpp"
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>
using namespace lab;
static int failures = 0;
static void check(bool ok, const std::string& message) {
    if (!ok) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}
static void wav(const std::string& file, int frames) {
    std::ofstream f(std::filesystem::u8path(file), std::ios::binary);
    auto u16 = [&](unsigned n) {
        char b[2] = {char(n), char(n >> 8)};
        f.write(b, 2);
    };
    auto u32 = [&](unsigned n) {
        u16(n & 65535);
        u16(n >> 16);
    };
    f.write("RIFF", 4);
    u32(36 + frames * 2);
    f.write("WAVEfmt ", 8);
    u32(16);
    u16(1);
    u16(1);
    u32(48000);
    u32(96000);
    u16(2);
    u16(16);
    f.write("data", 4);
    u32(frames * 2);
    for (int i = 0; i < frames; ++i) {
        const short v = short(12000 * std::sin(i * .07));
        u16(unsigned(v) & 65535);
    }
}
struct Rig {
    std::unique_ptr<Engine> engine = std::make_unique<Engine>();
    std::vector<float> audio;
    std::vector<MidiEvent> midi;
    void run(int blocks) {
        float block[Block * 2];
        for (int b = 0; b < blocks; ++b) {
            engine->render(block);
            for (int n = 0; n < Block; ++n) audio.push_back(std::abs(block[n * 2]));
            MidiEvent e;
            while (engine->popMidi(e)) midi.push_back(e);
        }
    }
    std::vector<MidiEvent> notesOn() const {
        std::vector<MidiEvent> r;
        for (auto& e : midi)
            if ((e.message & 0xF0) == 0x90 && ((e.message >> 16) & 127)) r.push_back(e);
        return r;
    }
    int count(uint32_t status) const {
        int n = 0;
        for (auto& e : midi)
            if ((e.message & 0xFF) == status) ++n;
        return n;
    }
};
// Snapshots are large: copy them in a separate frame so main() stays small.
#ifdef _MSC_VER
#define TRIG_NOINLINE __declspec(noinline)
#else
#define TRIG_NOINLINE __attribute__((noinline))
#endif
TRIG_NOINLINE static std::unique_ptr<Snapshot> grabImpl(Engine& e) {
    auto s = std::make_unique<Snapshot>();
    e.snapshotTo(*s);
    return s;
}
static std::unique_ptr<Snapshot> grab(Engine& e) { return grabImpl(e); }
static double stepFrames(double tempo = 120) { return 48000 * 60. / tempo / 4.; }
static TrigTrack midiTrack(int channel) {
    TrigTrack t;
    t.type = TrigTrackType::Midi;
    t.midiChannel = uint8_t(channel);
    t.defaultNote = 60;
    return t;
}
int main(int argc, char** argv) {
    const auto dir = std::filesystem::absolute(argc > 1 ? argv[1] : "trig-test-output");
    std::filesystem::create_directories(dir);
    const std::string sample = (dir / "tone.wav").u8string();
    wav(sample, 4000);
    const double sf = stepFrames();
    // 1. MIDI timing, clock, start/stop.
    {
        Rig r;
        r.engine->setTempo(120);
        r.engine->trigSetTrackConfig(1, midiTrack(2));
        r.engine->trigToggle(1, 0);
        r.engine->trigToggle(1, 4);
        r.engine->setPlaying(true);
        r.run(int(16 * sf / Block) - 1);
        r.engine->stop();
        MidiEvent e;
        while (r.engine->popMidi(e)) r.midi.push_back(e);
        auto on = r.notesOn();
        check(on.size() == 2, "two MIDI notes expected in one bar, got " + std::to_string(on.size()));
        if (on.size() == 2) {
            check(on[0].frame < Block, "first note at frame 0");
            check(std::abs(double(on[1].frame) - 4 * sf) < 2, "second note on step 5 (" + std::to_string(on[1].frame) + ")");
            check((on[0].message & 0x0F) == 2, "MIDI channel 3");
        }
        check(r.count(0xFA) == 1, "clock start sent");
        check(r.count(0xFC) == 1, "clock stop sent");
        const int pulses = r.count(0xF8);
        check(pulses >= 96 && pulses <= 98, "24 ppqn clock: " + std::to_string(pulses));
        bool off = false;
        for (auto& m : r.midi)
            if ((m.message & 0xF0) == 0x80) off = true;
        check(off, "note-off sent");
    }
    // 2. Per-track length and speed.
    {
        Rig r;
        auto t = midiTrack(0);
        t.length = 3;
        r.engine->trigSetTrackConfig(0, t);
        r.engine->trigToggle(0, 0);
        auto u = midiTrack(1);
        u.speed = 0;
        r.engine->trigSetTrackConfig(1, u);
        r.engine->trigToggle(1, 0); // 2x: 16 steps last half a bar
        r.engine->setPlaying(true);
        r.run(int(16 * sf / Block) - 1);
        int a = 0, b = 0;
        for (auto& e : r.notesOn()) {
            if ((e.message & 15) == 0)
                ++a;
            else
                ++b;
        }
        check(a == 6, "length-3 track should fire 6 times in 16 steps, got " + std::to_string(a));
        check(b == 2, "2x track should loop twice per bar, got " + std::to_string(b));
    }
    // 3. Conditions: 1:2, FILL, PRE, NOT FIRST and probability 0.
    {
        Rig r;
        for (int t = 0; t < 5; ++t) {
            auto c = midiTrack(t);
            c.length = 4;
            r.engine->trigSetTrackConfig(t, c);
        }
        TrigStep st;
        st.trig = true;
        st.condition = uint8_t(trigConditionFromCycle(1, 2));
        r.engine->trigSetStep(0, 0, st);
        st.condition = TrigCondFill;
        r.engine->trigSetStep(1, 0, st);
        TrigStep pre = st;
        pre.condition = uint8_t(trigConditionFromCycle(2, 2));
        r.engine->trigSetStep(2, 0, pre);
        pre.condition = TrigCondPre;
        r.engine->trigSetStep(2, 2, pre);
        st.condition = TrigCondNotFirst;
        r.engine->trigSetStep(3, 0, st);
        st.condition = TrigCondNone;
        st.probability = 0;
        r.engine->trigSetStep(4, 0, st);
        r.engine->setPlaying(true);
        r.run(int(16 * sf / Block) - 1); // four loops of 4 steps
        int counts[5] = {};
        for (auto& e : r.notesOn()) ++counts[e.message & 15];
        check(counts[0] == 2, "1:2 fires on loops 1 and 3: " + std::to_string(counts[0]));
        check(counts[1] == 0, "FILL silent without fill");
        check(counts[2] == 4, "2:2 + PRE fire together on loops 2 and 4: " + std::to_string(counts[2]));
        check(counts[3] == 3, "!1ST skips first loop: " + std::to_string(counts[3]));
        check(counts[4] == 0, "probability 0 never fires");
        r.midi.clear();
        r.engine->setFill(true);
        r.run(int(4 * sf / Block) + 1);
        int fill = 0;
        for (auto& e : r.notesOn())
            if ((e.message & 15) == 1) ++fill;
        check(fill >= 1, "FILL plays while fill is held");
    }
    // 4. Locks: CC lock + trigless lock on a MIDI track, micro timing.
    {
        Rig r;
        auto t = midiTrack(5);
        t.ccNumber[0] = 74;
        r.engine->trigSetTrackConfig(0, t);
        r.engine->trigToggle(0, 0);
        check(r.engine->trigSetLock(0, 0, TrigCcFirst, 100 / 127.), "lock written");
        check(r.engine->trigSetLock(0, 2, TrigCcFirst, 20 / 127.), "trigless lock written");
        TrigStep late;
        late.trig = true;
        late.micro = 12;
        r.engine->trigSetStep(0, 8, late);
        auto snap = grab(*r.engine);
        check(!snap->sequences[0].trig.tracks[0].steps[2].trig && snap->sequences[0].trig.tracks[0].steps[2].lockCount == 1,
              "step 3 is a trigless lock");
        r.engine->setPlaying(true);
        r.run(int(10 * sf / Block));
        std::vector<int> ccs;
        for (auto& e : r.midi)
            if ((e.message & 0xF0) == 0xB0 && ((e.message >> 8) & 127) == 74) ccs.push_back(int((e.message >> 16) & 127));
        check(ccs.size() >= 2 && ccs[0] == 100 && ccs[1] == 20, "CC lock then trigless CC lock");
        auto on = r.notesOn();
        check(on.size() == 2 && std::abs(double(on[1].frame) - 8.5 * sf) < 2, "micro +12/24 delays half a step");
    }
    // 5. Audio track: trig, level lock 0 mutes the hit, mute.
    {
        Rig r;
        std::string error;
        check(r.engine->load(0, sample, error), "load sample: " + error);
        r.engine->trigToggle(0, 0);
        r.engine->trigToggle(0, 8);
        r.engine->trigSetLock(0, 8, TrigLevel, 0);
        r.engine->setPlaying(true);
        r.run(int(16 * sf / Block) - 1);
        auto energy = [&](double from, double to) {
            double e = 0;
            for (size_t i = size_t(from); i < size_t(to) && i < r.audio.size(); ++i) e += r.audio[i];
            return e;
        };
        check(energy(0, 3000) > 10, "audio trig on step 1 is audible");
        check(energy(8 * sf, 8 * sf + 3000) < 1e-3, "LEVEL lock 0 silences step 9");
    }
    // 6. Retrig: 4 MIDI hits inside one step.
    {
        Rig r;
        r.engine->trigSetTrackConfig(0, midiTrack(0));
        TrigStep st;
        st.trig = true;
        st.retrig = 4;
        r.engine->trigSetStep(0, 0, st);
        r.engine->setPlaying(true);
        r.run(int(2 * sf / Block));
        check(r.notesOn().size() == 4, "retrig x4");
    }
    // 7. Persistence round trip and KICK import.
    {
        std::string error;
        auto e = std::make_unique<Engine>();
        e->trigSetTrackConfig(3, midiTrack(9));
        TrigStep st;
        st.trig = true;
        st.condition = uint8_t(trigConditionFromCycle(3, 4));
        st.micro = -5;
        st.retrig = 2;
        st.note = 67;
        e->trigSetStep(3, 7, st);
        e->trigSetLock(3, 7, TrigCcFirst + 2, .5);
        e->trigSetMasterLength(32);
        const auto file = (dir / "roundtrip.trig").u8string();
        check(e->save(file, error), "save: " + error);
        auto f = std::make_unique<Engine>();
        check(f->open(file, error), "open: " + error);
        auto s = grab(*f);
        const auto& tr = s->sequences[0].trig.tracks[3];
        check(tr.type == TrigTrackType::Midi && tr.midiChannel == 9, "track type/channel restored");
        check(tr.steps[7].trig && tr.steps[7].note == 67 && tr.steps[7].micro == -5 && tr.steps[7].retrig == 2 &&
                  tr.steps[7].lockCount == 1,
              "step restored");
        int a = 0, b = 0;
        check(trigConditionCycle(tr.steps[7].condition, a, b) && a == 3 && b == 4, "condition 3:4 restored");
        check(s->sequences[0].trig.masterLength == 32, "master length restored");
        // A pure KICK project: strip the TRIG section, the drum grid is imported.
        auto k = std::make_unique<Engine>();
        k->toggle(2, 4);
        k->toggle(2, 12);
        const auto kickFile = (dir / "kick.kicklab").u8string();
        check(k->save(kickFile, error), "kick save");
        std::ifstream in(kickFile);
        std::stringstream text;
        text << in.rdbuf();
        std::string content = text.str();
        content = content.substr(0, content.find("TRIGDATA"));
        in.close();
        std::ofstream(kickFile, std::ios::trunc) << content;
        auto g = std::make_unique<Engine>();
        check(g->open(kickFile, error), "open kick: " + error);
        auto gs = grab(*g);
        check(gs->sequences[0].trig.tracks[2].steps[4].trig && gs->sequences[0].trig.tracks[2].steps[12].trig,
              "KICK steps imported into TRIG");
    }
    // 8. Inherited KICK core: pad playback, inserts, kits and WAV export.
    {
        std::string error;
        auto e = std::make_unique<Engine>();
        check(e->load(4, sample, error), "core load");
        e->trigger(4);
        float block[Block * 2];
        double energy = 0;
        e->render(block);
        for (float v : block) energy += std::abs(v);
        check(energy > 1, "manual pad trigger is audible");
        e->setInsertEffect(4, 0, InsertEffect::Reverb);
        auto s = grab(*e);
        check(s->edits[4].inserts[0].effect == InsertEffect::Reverb, "insert effect set");
        PadEdit edit = s->edits[4];
        edit.gain = .4;
        e->setEdit(4, edit);
        const auto kit = (dir / "core.kickkit").u8string();
        check(e->saveKit(kit, dir.u8string(), error), "kit save: " + error);
        auto f = std::make_unique<Engine>();
        check(f->openKit(kit, dir.u8string(), error), "kit open: " + error);
        auto fs = grab(*f);
        check(std::abs(fs->edits[4].gain - .4) < 1e-9 && fs->edits[4].inserts[0].effect == InsertEffect::Reverb, "kit round trip");
        e->trigToggle(4, 0);
        auto t = s->sequences[0].trig.tracks[4];
        t.length = 32;
        e->trigSetTrackConfig(4, t);
        const auto exported = (dir / "export.wav").u8string();
        check(e->exportCurrentPatternWav(exported, error), "export: " + error);
        const auto bytes = std::filesystem::file_size(std::filesystem::u8path(exported));
        check(bytes == 44 + size_t(std::llround(32 * sf)) * 6, "export covers the longest track (32 steps): " + std::to_string(bytes));
        MidiEvent m;
        int leaked = 0;
        while (e->popMidi(m))
            if (m.message == 0xF8) ++leaked;
        check(leaked == 0, "no MIDI clock during WAV export");
    }
    // 9. v0.2 — parameter slide on a MIDI CC: values glide from 0 to 127 over 4 steps.
    {
        Rig r;
        auto t = midiTrack(0);
        t.ccNumber[0] = 20;
        r.engine->trigSetTrackConfig(0, t);
        TrigStep st;
        st.trig = true;
        st.slide = true;
        r.engine->trigSetStep(0, 0, st);
        r.engine->trigSetLock(0, 0, TrigCcFirst, 0);
        r.engine->trigSetLock(0, 4, TrigCcFirst, 1); // trigless target on step 5
        r.engine->setPlaying(true);
        r.run(int(5 * sf / Block));
        std::vector<int> values;
        for (auto& e : r.midi)
            if ((e.message & 0xF0) == 0xB0 && ((e.message >> 8) & 127) == 20) values.push_back(int((e.message >> 16) & 127));
        bool rising = values.size() > 10;
        for (size_t i = 1; i < values.size(); ++i) rising = rising && values[i] >= values[i - 1];
        check(rising && values.front() == 0 && values.back() == 127,
              "slide sends a rising CC ramp 0→127 (" + std::to_string(values.size()) + " values)");
    }
    // 10. v0.2 — scenes and crossfader.
    {
        Rig r;
        auto t = midiTrack(3);
        t.ccNumber[1] = 30;
        r.engine->trigSetTrackConfig(2, t);
        check(r.engine->trigSetSceneValue(0, 2, TrigCcFirst + 1, 0) && r.engine->trigSetSceneValue(1, 2, TrigCcFirst + 1, 1),
              "scene values written");
        r.engine->setCrossfader(.5);
        r.run(2);
        int last = -1;
        for (auto& e : r.midi)
            if ((e.message & 0xF0) == 0xB0 && ((e.message >> 8) & 127) == 30) last = int((e.message >> 16) & 127);
        check(last == 64, "crossfader halfway sends CC 64, got " + std::to_string(last));
        r.engine->setCrossfader(1);
        r.run(2);
        for (auto& e : r.midi)
            if ((e.message & 0xF0) == 0xB0 && ((e.message >> 8) & 127) == 30) last = int((e.message >> 16) & 127);
        check(last == 127, "crossfader at B sends 127");
        // Audio: scene A sets LEVEL 0 on track 1, fader on A silences its trigs.
        std::string error;
        check(r.engine->load(0, sample, error), "scene sample");
        r.engine->trigToggle(0, 0);
        r.engine->trigSetSceneValue(0, 0, TrigLevel, 0);
        r.engine->setCrossfader(0);
        r.audio.clear();
        r.engine->setPlaying(true);
        r.run(int(4 * sf / Block));
        double e = 0;
        for (size_t i = 0; i < 3000 && i < r.audio.size(); ++i) e += r.audio[i];
        check(e < 1e-3, "scene A LEVEL 0 silences the track");
        r.engine->stop();
        r.engine->setCrossfader(1);
        r.audio.clear();
        r.engine->setPlaying(true);
        r.run(int(4 * sf / Block));
        e = 0;
        for (size_t i = 0; i < 3000 && i < r.audio.size(); ++i) e += r.audio[i];
        check(e > 10, "fader on B (no level) restores the sound");
    }
    // 11. v0.2 — persistence of slides, scenes and A/B, and whole-pattern replace.
    {
        std::string error;
        auto e = std::make_unique<Engine>();
        TrigStep st;
        st.trig = true;
        st.slide = true;
        e->trigSetStep(1, 3, st);
        e->trigSetSceneValue(5, 7, TrigDecay, .25);
        e->trigSetSceneAB(5, 9);
        const auto file = (dir / "v2.kinetakt").u8string();
        check(e->save(file, error), "v2 save");
        auto f = std::make_unique<Engine>();
        check(f->open(file, error) && error.empty(), "v2 open: " + error);
        auto s = grab(*f);
        const auto& p = s->sequences[0].trig;
        check(p.tracks[1].steps[3].slide, "slide restored");
        check(p.sceneA == 5 && p.sceneB == 9, "scene A/B restored");
        const int at = p.scenes[5].find(7, TrigDecay);
        check(at >= 0 && p.scenes[5].locks[size_t(at)].value == 250, "scene value restored");
        TrigPattern empty;
        f->trigSetPattern(0, empty);
        s = grab(*f);
        check(!s->sequences[0].trig.tracks[1].steps[3].slide && s->sequences[0].trig.scenes[5].count == 0, "pattern replaced");
    }
    // 13. v0.3 — LFO: a square LFO on CC 1 alternates high/low every half cycle; saved and reloaded.
    {
        Rig r;
        auto t = midiTrack(0);
        t.ccNumber[0] = 21;
        t.ccValue[0] = 64;
        r.engine->trigSetTrackConfig(0, t);
        TrigLfo lfo;
        lfo.wave = LfoSquare;
        lfo.speed = 2;
        lfo.depth = 100;
        lfo.destination = TrigCcFirst;
        lfo.mode = LfoTrig;
        r.engine->trigSetLfo(0, lfo); // 2-step cycle
        r.engine->trigToggle(0, 0);
        r.engine->setPlaying(true);
        r.run(int(4 * sf / Block));
        std::vector<int> values;
        for (auto& e : r.midi)
            if ((e.message & 0xF0) == 0xB0 && ((e.message >> 8) & 127) == 21) values.push_back(int((e.message >> 16) & 127));
        int high = 0, low = 0;
        for (int v : values) {
            if (v >= 126) ++high;
            if (v <= 1) ++low;
        }
        check(high >= 2 && low >= 2, "square LFO swings CC between 127 and 0 (" + std::to_string(high) + "/" + std::to_string(low) + ")");
        std::string error;
        const auto file = (dir / "lfo.kinetakt").u8string();
        check(r.engine->save(file, error), "lfo save");
        auto f = std::make_unique<Engine>();
        check(f->open(file, error) && error.empty(), "lfo open: " + error);
        auto snap = grab(*f);
        const auto& l = snap->sequences[0].trig.tracks[0].lfo;
        check(l.wave == LfoSquare && l.speed == 2 && l.depth == 100 && l.destination == TrigCcFirst && l.mode == LfoTrig, "LFO restored");
    }
    // 14. v0.3 — LFO on an audio track's LEVEL modulates the output.
    {
        Rig r;
        std::string error;
        check(r.engine->load(0, sample, error), "lfo sample");
        TrigLfo lfo;
        lfo.wave = LfoSquare;
        lfo.speed = 0;
        lfo.depth = -100;
        lfo.destination = TrigLevel;
        r.engine->trigSetLfo(0, lfo);
        auto s = grab(*r.engine);
        check(s->sequences[0].trig.tracks[0].lfo.destination == TrigLevel, "audio LFO set");
        r.engine->trigToggle(0, 0);
        r.engine->setPlaying(true);
        r.run(int(2 * sf / Block));
        s = grab(*r.engine);
        check(std::abs(s->trigLfo[0]) > .99, "LFO output visible");
    }
    // 15. Plugin: host transport sync (start mid-song, loop jump) and tempo.
    {
        Rig r;
        r.engine->setHostSync(true);
        r.engine->trigSetTrackConfig(0, midiTrack(0));
        r.engine->trigToggle(0, 0);
        double q = 4.;
        const double perBlock = Block / (48000. * 60. / 133.);
        float block[Block * 2];
        int fired = 0;
        auto run = [&](int blocks) {
            for (int b = 0; b < blocks; ++b) {
                r.engine->setHostTransport(true, q, 133);
                r.engine->render(block);
                q += perBlock;
                MidiEvent e;
                while (r.engine->popMidi(e))
                    if ((e.message & 0xF0) == 0x90 && ((e.message >> 16) & 127)) ++fired;
            }
        };
        run(3);
        check(fired == 1, "host start on bar 2 plays step 1 at once: " + std::to_string(fired));
        q = 4.;
        run(2);
        check(fired == 2, "host loop jump replays step 1: " + std::to_string(fired));
        auto snap = grab(*r.engine);
        check(std::abs(snap->tempo - 133) < 1e-9 && snap->playing, "tempo and play follow the host");
        r.engine->setHostTransport(false, q, 133);
        r.engine->render(block);
        snap = grab(*r.engine);
        check(!snap->playing, "host stop stops the sequencer");
    }
    // 16. Plugin: a track routed to a separate output leaves the main mix.
    {
        Rig r;
        std::string error;
        check(r.engine->load(0, sample, error), "multi sample");
        r.engine->setMultiOut(true);
        r.engine->setTrackOutput(0, 1);
        r.engine->trigger(0);
        float block[Block * 2];
        r.engine->render(block);
        double main = 0;
        for (float v : block) main += std::abs(v);
        float left[Block], right[Block];
        r.engine->trackBlock(0, left, right);
        double direct = 0;
        for (int i = 0; i < Block; ++i) direct += std::abs(left[i]) + std::abs(right[i]);
        check(main < 1e-6 && direct > 1, "separate output: main silent, track buffer filled");
        r.engine->setTrackOutput(0, 0);
        r.engine->trigger(0);
        r.engine->render(block);
        main = 0;
        for (float v : block) main += std::abs(v);
        check(main > 1, "back to the main mix");
        const auto file = (dir / "outputs.kinetakt").u8string();
        r.engine->setTrackOutput(5, 3);
        check(r.engine->save(file, error), "outputs save");
        auto f = std::make_unique<Engine>();
        check(f->open(file, error), "outputs open");
        check(grab(*f)->trackOutput[5] == 3, "track output restored");
    }
    // 17. v0.7 — audio trigs start on their exact sample, not on the 256-frame block.
    {
        Rig r;
        std::string error;
        check(r.engine->load(0, sample, error), "onset sample");
        r.engine->trigToggle(0, 1);
        r.engine->setPlaying(true);
        r.run(int(3 * sf / Block));
        size_t first = 0;
        for (size_t i = 0; i < r.audio.size(); ++i)
            if (r.audio[i] > 1e-5f) {
                first = i;
                break;
            }
        check(std::abs(double(first) - sf) <= 3, "step 2 starts at frame " + std::to_string(size_t(sf)) + ", got " + std::to_string(first));
    }
    // 18. v0.7 — shared reverb and delay: sends add a tail after the dry sound.
    {
        auto tail = [&](int rev, int del, bool lock) {
            Rig r;
            std::string error;
            check(r.engine->load(0, sample, error), "send sample");
            auto tr = grab(*r.engine)->sequences[0].trig.tracks[0];
            tr.sendReverb = int16_t(rev);
            tr.sendDelay = int16_t(del);
            r.engine->trigSetTrackConfig(0, tr);
            if (lock) {
                TrigStep st;
                st.trig = true;
                st.locks[0] = {uint8_t(TrigSendDelay), 1000};
                st.lockCount = 1;
                r.engine->trigSetStep(0, 0, st);
            } else
                r.engine->trigToggle(0, 0);
            r.engine->setPlaying(true);
            r.run(int(1.2 * sf / Block));
            r.engine->stop();
            r.run(200);
            double e = 0;
            for (size_t i = 12000; i < r.audio.size(); ++i) e += r.audio[i];
            return e;
        };
        const double dry = tail(0, 0, false), reverb = tail(1000, 0, false), delay = tail(0, 1000, false), locked = tail(0, 0, true);
        check(dry < 1e-3, "no tail without sends: " + std::to_string(dry));
        check(reverb > 1, "reverb send adds a tail: " + std::to_string(reverb));
        check(delay > 1, "delay send adds echoes: " + std::to_string(delay));
        check(locked > 1, "send locked on a step: " + std::to_string(locked));
    }
    // 19. v0.7 — sends and shared effect settings survive save/open (TRIGDATA 5).
    {
        Rig r;
        std::string error;
        auto tr = grab(*r.engine)->sequences[0].trig.tracks[2];
        tr.sendReverb = 300;
        tr.sendDelay = 640;
        r.engine->trigSetTrackConfig(2, tr);
        SendFx fx;
        fx.reverbDecay = .2;
        fx.delayDivision = 7;
        fx.delayFeedback = .66;
        fx.delayPingPong = false;
        r.engine->setSendFx(fx);
        const auto file = (dir / "sends.kinetakt").u8string();
        check(r.engine->save(file, error), "sends save: " + error);
        auto f = std::make_unique<Engine>();
        check(f->open(file, error), "sends open: " + error);
        auto s = grab(*f);
        check(s->sequences[0].trig.tracks[2].sendReverb == 300 && s->sequences[0].trig.tracks[2].sendDelay == 640, "track sends restored");
        check(std::abs(s->sendFx.reverbDecay - .2) < 1e-9 && s->sendFx.delayDivision == 7 &&
                  std::abs(s->sendFx.delayFeedback - .66) < 1e-9 && !s->sendFx.delayPingPong,
              "shared FX restored");
        check(trigIsCc(TrigCcFirst + 7) && !trigIsCc(TrigSendReverb) && trigParamName(TrigSendDelay) == "ENVOI DELAY", "param ranges");
    }
    // 22. v0.9 — per-track filter: low-pass closed / high-pass high cut the 535 Hz test tone.
    {
        auto energy = [&](int type, int freq) {
            Rig r;
            std::string error;
            check(r.engine->load(0, sample, error), "filter sample");
            auto tr = grab(*r.engine)->sequences[0].trig.tracks[0];
            tr.extra[0] = int16_t(type * 250);
            tr.extra[1] = int16_t(freq);
            r.engine->trigSetTrackConfig(0, tr);
            r.engine->trigToggle(0, 0);
            r.engine->setPlaying(true);
            r.run(int(sf / Block));
            double e = 0;
            for (float v : r.audio) e += v;
            return e;
        };
        const double open = energy(0, 1000), low = energy(0, 200), high = energy(2, 900), band = energy(3, 470);
        check(low < open * .2, "low-pass closed: " + std::to_string(low) + " vs " + std::to_string(open));
        check(high < open * .2, "high-pass at 10 kHz: " + std::to_string(high));
        check(band > open * .3, "band-pass on the tone keeps it: " + std::to_string(band));
    }
    // 23. v0.9 — sample lock: a step plays a longer sample of the project pool.
    {
        const std::string longer = (dir / "long.wav").u8string();
        wav(longer, 30000);
        Rig r;
        std::string error;
        check(r.engine->load(0, sample, error), "pool track sample");
        const int slot = r.engine->poolAdd(longer, error);
        check(slot == 1, "pool slot 1: " + error);
        TrigStep st;
        st.trig = true;
        st.locks[0] = {uint8_t(TrigSample), int16_t(std::lround(1000. * slot / PoolSize))};
        st.lockCount = 1;
        r.engine->trigSetStep(0, 0, st);
        r.engine->setPlaying(true);
        r.run(int(sf * 8 / Block));
        double tail = 0;
        for (size_t i = 12000; i < 28000 && i < r.audio.size(); ++i) tail += r.audio[i];
        check(tail > 10, "locked pool sample still sounding: " + std::to_string(tail));
        // and the pool travels with the project
        auto tr = grab(*r.engine)->sequences[0].trig.tracks[0];
        tr.extra[size_t(TrigFilterFreq - TrigExtraFirst)] = 640;
        tr.arpMode = 3;
        tr.arpOctaves = 2;
        r.engine->trigSetTrackConfig(0, tr);
        const auto file = (dir / "pool.kinetakt").u8string();
        check(r.engine->save(file, error), "pool save: " + error);
        auto f = std::make_unique<Engine>();
        check(f->open(file, error), "pool open: " + error);
        auto s = grab(*f);
        check(s->poolNames[1] == longer, "pool path restored");
        check(s->sequences[0].trig.tracks[0].extra[size_t(TrigFilterFreq - TrigExtraFirst)] == 640 &&
                  s->sequences[0].trig.tracks[0].arpMode == 3 && s->sequences[0].trig.tracks[0].arpOctaves == 2,
              "filter and arpeggiator restored (TRIGDATA 6)");
        check(s->sequences[0].trig.tracks[0].steps[0].findLock(TrigSample) >= 0, "sample lock restored");
    }
    // 24. v0.9 — MIDI chords, arpeggiator, pitch bend.
    {
        auto midiTrack = [&](Rig& r, int arp, int length) {
            TrigTrack t;
            t.type = TrigTrackType::Midi;
            t.defaultNote = 60;
            t.defaultLength = uint8_t(length);
            t.extra[size_t(TrigNote2 - TrigExtraFirst)] = int16_t(std::lround(1000. * 29 / 49)); // +4
            t.extra[size_t(TrigNote3 - TrigExtraFirst)] = int16_t(std::lround(1000. * 32 / 49)); // +7
            t.arpMode = uint8_t(arp);
            t.arpSpeed = 1;
            t.ccNumber[0] = TrigCcPitchBend;
            t.ccValue[0] = 127;
            r.engine->trigSetTrackConfig(0, t);
            r.engine->trigToggle(0, 0);
            r.engine->setPlaying(true);
            r.run(int(sf * 4 / Block));
        };
        {
            Rig r;
            midiTrack(r, 0, 1);
            const auto on = r.notesOn();
            int atZero = 0;
            for (const auto& e : on)
                if (e.frame == on.front().frame) ++atZero;
            check(atZero == 3, "chord of 3 notes on the same frame: " + std::to_string(atZero));
            bool bend = false;
            for (const auto& e : r.midi)
                if ((e.message & 0xF0) == 0xE0 && ((e.message >> 16) & 127) == 127) bend = true;
            check(bend, "pitch bend sent from the CC page");
        }
        {
            Rig r;
            midiTrack(r, 1, 4);
            const auto on = r.notesOn();
            check(on.size() >= 4, "arpeggiator plays 4 notes over 4 steps: " + std::to_string(on.size()));
            if (on.size() >= 4) {
                const int n0 = (on[0].message >> 8) & 127, n1 = (on[1].message >> 8) & 127, n2 = (on[2].message >> 8) & 127,
                          n3 = (on[3].message >> 8) & 127;
                check(n0 == 60 && n1 == 64 && n2 == 67 && n3 == 60, "arp up: 60 64 67 60");
                check(std::abs(double(on[1].frame - on[0].frame) - sf) < 2, "arp at 1/16");
            }
        }
    }
    // 21. v0.8 — DECAY shortens the sound even with SUSTAIN at 100 % (one-shot decay).
    {
        auto energy = [&](double decay) {
            Rig r;
            std::string error;
            check(r.engine->load(0, sample, error), "decay sample");
            PadEdit edit = grab(*r.engine)->edits[0];
            edit.decay = decay;
            r.engine->setEdit(0, edit);
            r.engine->trigToggle(0, 0);
            r.engine->setPlaying(true);
            r.run(int(sf / Block));
            double e = 0;
            for (float v : r.audio) e += v;
            return e;
        };
        const double full = energy(0), shortened = energy(.1);
        check(shortened < full * .5, "decay at sustain 100 %: " + std::to_string(shortened) + " < " + std::to_string(full));
    }
    // 20. v0.7 — light snapshot keeps the selected pattern and the used-pattern flags.
    {
        Rig r;
        r.engine->trigToggle(3, 5);
        auto s = std::make_unique<Snapshot>();
        r.engine->snapshotTo(*s, true);
        check(s->sequences[0].trig.tracks[3].steps[5].trig && s->patternUsed[0] && !s->patternUsed[1], "light snapshot");
    }
    // 12. Live state reaches the interface snapshot (playheads, fill, clock, crossfader).
    {
        Rig r;
        auto t = midiTrack(0);
        t.length = 4;
        r.engine->trigSetTrackConfig(0, t);
        r.engine->setFill(true);
        r.engine->setMidiClockOut(false);
        r.engine->setCrossfader(.3);
        r.engine->setPlaying(true);
        r.run(int(2.5 * sf / Block));
        auto s = grab(*r.engine);
        check(s->trigPlayStep[0] == 2, "playhead reaches step 3: " + std::to_string(s->trigPlayStep[0]));
        check(s->fill && !s->midiClockOut && std::abs(s->crossfader - .3) < 1e-9, "fill / clock / crossfader visible in snapshot");
    }
    // 12. Condition names.
    check(trigConditionName(trigConditionFromCycle(1, 4)) == "1:4", "cycle label");
    check(trigConditionCount() == 44, "condition count");
    for (int code = 0; code < trigConditionCount(); ++code) {
        int a = 0, b = 0;
        if (trigConditionCycle(code, a, b)) check(trigConditionFromCycle(a, b) == code, "cycle code round trip");
    }
    if (failures) {
        std::cerr << failures << " TRIG test(s) failed\n";
        return 1;
    }
    std::cout << "PASS: timing, length/speed, conditions, locks, micro, retrig, MIDI/clock, slides, scenes, save/open, KICK import, live "
                 "state, sample-accurate onsets, sends, light snapshot, filter, sample locks, chords, arpeggiator\n";
    return 0;
}
