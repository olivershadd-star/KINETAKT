// SPDX-License-Identifier: AGPL-3.0-or-later
// Linux test harness: renders the TRIG interface with Cairo and replays
// clicks, so the layout and interactions can be checked without Windows.
#include "ui.hpp"
#include <cairo.h>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <memory>
#include <thread>
#include <filesystem>
using namespace trig;
struct CairoPainter : Painter {
    cairo_t* c;
    explicit CairoPainter(cairo_t* cr) : c(cr) {}
    void set(Color k) { cairo_set_source_rgb(c, k.r / 255., k.g / 255., k.b / 255.); }
    void path(int x, int y, int w, int h, int r) {
        r = std::min(r, std::min(w, h) / 2);
        cairo_new_sub_path(c);
        cairo_arc(c, x + w - r, y + r, r, -M_PI / 2, 0);
        cairo_arc(c, x + w - r, y + h - r, r, 0, M_PI / 2);
        cairo_arc(c, x + r, y + h - r, r, M_PI / 2, M_PI);
        cairo_arc(c, x + r, y + r, r, M_PI, 1.5 * M_PI);
        cairo_close_path(c);
    }
    void fill(int x, int y, int w, int h, Color k) override {
        set(k);
        cairo_rectangle(c, x, y, w, h);
        cairo_fill(c);
    }
    void frame(int x, int y, int w, int h, Color k, int t) override {
        set(k);
        cairo_set_line_width(c, t);
        cairo_rectangle(c, x + .5, y + .5, w - 1, h - 1);
        cairo_stroke(c);
    }
    void round(int x, int y, int w, int h, int r, Color k) override {
        set(k);
        path(x, y, w, h, r);
        cairo_fill(c);
    }
    void roundFrame(int x, int y, int w, int h, int r, Color k, int t) override {
        set(k);
        cairo_set_line_width(c, t);
        path(x, y, w, h, r);
        cairo_stroke(c);
    }
    void text(int x, int y, int w, int h, const std::string& s, int size, Color k, Align a, bool bold) override {
        cairo_save(c);
        cairo_rectangle(c, x, y, w, h);
        cairo_clip(c);
        set(k);
        cairo_select_font_face(c, "DejaVu Sans", CAIRO_FONT_SLANT_NORMAL, bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
        cairo_set_font_size(c, size * 1.05);
        cairo_text_extents_t e;
        cairo_text_extents(c, s.c_str(), &e);
        double tx = a == Align::Left ? x : a == Align::Center ? x + (w - e.x_advance) / 2 : x + w - e.x_advance;
        cairo_font_extents_t fe;
        cairo_font_extents(c, &fe);
        cairo_move_to(c, tx, y + (h + fe.ascent - fe.descent) / 2);
        cairo_show_text(c, s.c_str());
        cairo_restore(c);
    }
    void line(int x1, int y1, int x2, int y2, Color k, int w) override {
        set(k);
        cairo_set_line_width(c, w);
        cairo_set_line_cap(c, CAIRO_LINE_CAP_ROUND);
        cairo_move_to(c, x1, y1);
        cairo_line_to(c, x2, y2);
        cairo_stroke(c);
    }
    void arc(int cx, int cy, int r, double s, double sw, Color k, int w) override {
        set(k);
        cairo_set_line_width(c, w);
        cairo_set_line_cap(c, CAIRO_LINE_CAP_ROUND);
        cairo_new_path(c);
        cairo_arc(c, cx, cy, r, s * M_PI / 180, (s + sw) * M_PI / 180);
        cairo_stroke(c);
    }
    void disc(int cx, int cy, int r, Color k) override {
        set(k);
        cairo_new_path(c);
        cairo_arc(c, cx, cy, r, 0, 2 * M_PI);
        cairo_fill(c);
    }
};
struct FakeHost : Host {
    std::vector<int> answers;
    std::vector<std::string> titles;
    int popup(const std::vector<MenuItem>& items) override {
        std::cout << "  [menu]";
        for (auto& i : items) std::cout << " | " << (i.separator ? "---" : i.label);
        std::cout << "\n";
        if (answers.empty()) return -1;
        int a = answers.front();
        answers.erase(answers.begin());
        return a;
    }
    std::string openPath(const std::string&, const std::string&) override { return {}; }
    std::string saveAnswer;
    std::string savePath(const std::string&, const std::string&, const std::string&) override {
        auto a = saveAnswer;
        saveAnswer.clear();
        return a;
    }
    bool confirm(const std::string&) override { return true; }
    void setTitle(const std::string& t) override { titles.push_back(t); }
    std::vector<std::string> audioOutputs() override { return {"Haut-parleurs"}; }
    int audioOutput() override { return -1; }
    void selectAudioOutput(int) override {}
    std::vector<std::string> midiInputs() override { return {"LPD8", "MPK mini 3"}; }
    int midiInput() override { return 1; }
    void selectMidiInput(int) override {}
    std::vector<std::string> midiOutputs() override { return {"loopMIDI Port"}; }
    int midiOutput() override { return 0; }
    void selectMidiOutput(int) override {}
    void stopAudio() override {}
    void startAudio() override {}
    void quit() override {}
};
__attribute__((noinline)) static std::unique_ptr<lab::Snapshot> grab(lab::Engine& e) {
    auto s = std::make_unique<lab::Snapshot>();
    e.snapshotTo(*s);
    return s;
}
static void shot(TrigUI& ui, const char* file) {
    auto* surface = cairo_image_surface_create(CAIRO_FORMAT_RGB24, DesignWidth, DesignHeight);
    auto* cr = cairo_create(surface);
    CairoPainter p(cr);
    ui.paint(p);
    cairo_surface_write_to_png(surface, file);
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
    std::cout << "wrote " << file << "\n";
}
int main(int argc, char** argv) {
    const std::string base = argc > 1 ? argv[1] : ".";
    auto engine = std::make_unique<lab::Engine>();
    FakeHost host;
    TrigUI ui(*engine, host, base);
    ui.loadDemo();
    float block[lab::Block * 2];
    shot(ui, "ui-1-demo.png");
    // Play a little so playheads show, then latch steps of the bass and turn a knob.
    ui.key(KeySpace, true, 0);
    for (int b = 0; b < 140; ++b) engine->render(block);
    ui.tick();
    ui.mouseDown(100, 124 + 12 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);                        // select track 13
    ui.mouseDown(376 + 3 * 74 + 30, 280, 1, 0); // right-click step 4 → latch
    ui.page = 1;
    ui.mouseDown(376 + 20, 500, 0, 0);
    ui.mouseMove(376 + 20, 460, 0);
    ui.mouseUp(0, 0, 0); // drag PITCH knob up
    shot(ui, "ui-2-locks.png");
    auto s = grab(*engine);
    const auto& st = s->sequences[0].trig.tracks[12].steps[3];
    std::cout << "bass step 4: trig=" << st.trig << " locks=" << int(st.lockCount) << " latched=" << ui.latched.size() << "\n";
    // Trig page with a condition.
    ui.page = 0;
    ui.wheel(376 + 4 * 151 + 60, 520, 5, 0);
    shot(ui, "ui-3-trigpage.png");
    // MIDI track: track 16 → MIDI via the SON|MIDI switch.
    ui.mouseDown(100, 124 + 15 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.mouseDown(376 + 330 + 110, 148, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.mouseDown(376 + 10, 280, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.mouseDown(376 + 74 * 2 + 10, 280, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 2;
    shot(ui, "ui-4-midi.png");
    s = grab(*engine);
    std::cout << "track16 type=" << int(s->sequences[0].trig.tracks[15].type) << " step1=" << s->sequences[0].trig.tracks[15].steps[0].trig
              << "\n";
    // FX page.
    ui.mouseDown(100, 124 + 0 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 4;
    shot(ui, "ui-5-fx.png");
    // Macro: touch DECAY on track 1 (AMP page), assign it to M1, then turn M1.
    ui.page = 3;
    ui.mouseDown(376 + 151 + 40, 500, 0, 0);
    ui.mouseUp(0, 0, 0);
    host.answers = {0};
    ui.mouseDown(376 + 40, 760, 1, 0);
    ui.mouseDown(376 + 40, 760, 0, 0);
    ui.mouseMove(376 + 40, 700, 0);
    ui.mouseUp(0, 0, 0);
    s = grab(*engine);
    std::cout << "track1 decay after M1=" << s->edits[0].decay << "\n";
    // Trigless lock on an empty step of track 1 (step 3), then a trig-condition change.
    ui.mouseDown(376 + 2 * 74 + 20, 280, 1, 0);
    ui.page = 3;
    ui.wheel(376 + 151 + 40, 500, 10, 0);
    s = grab(*engine);
    const auto& tl = s->sequences[0].trig.tracks[0].steps[2];
    std::cout << "step3 trig=" << tl.trig << " locks=" << int(tl.lockCount) << "\n";
    shot(ui, "ui-6-macro-trigless.png");
    // v0.2: slide on a latched step, copy/paste, undo, scenes + crossfader.
    ui.key(KeyEscape, true, 0);
    ui.mouseDown(100, 124 + 12 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 0;
    ui.mouseDown(376 + 20, 280, 1, 0);
    ui.wheel(376 + 7 * 151 + 60, 520, 1, 0); // latch step 1, SLIDE = OUI
    s = grab(*engine);
    std::cout << "slide step1=" << s->sequences[0].trig.tracks[12].steps[0].slide << "\n";
    ui.key('C', true, ModControl);
    ui.key(KeyEscape, true, 0);
    ui.mouseDown(376 + 74 * 1 + 20, 280, 1, 0);
    ui.key('V', true, ModControl); // paste on step 2
    s = grab(*engine);
    std::cout << "pasted step2 trig=" << s->sequences[0].trig.tracks[12].steps[1].trig
              << " slide=" << s->sequences[0].trig.tracks[12].steps[1].slide << "\n";
    ui.key('Z', true, ModControl);
    s = grab(*engine);
    std::cout << "after undo step2 trig=" << s->sequences[0].trig.tracks[12].steps[1].trig << "\n";
    ui.key('Y', true, ModControl);
    s = grab(*engine);
    std::cout << "after redo step2 trig=" << s->sequences[0].trig.tracks[12].steps[1].trig << "\n";
    shot(ui, "ui-7-slide.png");
    ui.key(KeyEscape, true, 0);
    ui.mouseDown(376 + 176 + 40, 670, 0, 0);
    ui.mouseUp(0, 0, 0); // SCÈNES view
    ui.mouseDown(376 + 1 * 75 + 20, 720, 0, 0);
    ui.mouseUp(0, 0, 0); // edit scene 2
    ui.page = 3;
    ui.wheel(376 + 151 + 40, 500, -30, 0); // track 13 DECAY into scene 2
    ui.mouseDown(376 + 90 + 400, 784, 0, 0);
    std::cout << "fader click: " << ui.status << "\n";
    ui.mouseUp(0, 0, 0); // crossfader
    s = grab(*engine);
    std::cout << "scene2 values=" << int(s->sequences[0].trig.scenes[1].count) << " fader=" << s->crossfader << "\n";
    shot(ui, "ui-8-scenes.png");
    // v0.3: LFO page on track 3 → DECAY, depth 60, then play.
    ui.key(KeyEscape, true, 0);
    ui.mouseDown(376 + 20, 670, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.mouseDown(100, 124 + 2 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 8;
    ui.wheel(376 + 3 * 151 + 60, 520, 2, 0);
    ui.wheel(376 + 2 * 151 + 60, 520, 60, 0);
    ui.wheel(376 + 0 * 151 + 60, 520, 1, 0);
    ui.wheel(376 + 1 * 151 + 60, 520, -2, 0);
    for (int b = 0; b < 200; ++b) engine->render(block);
    ui.tick();
    s = grab(*engine);
    const auto& lf = s->sequences[0].trig.tracks[2].lfo;
    std::cout << "lfo dest=" << int(lf.destination) << " depth=" << int(lf.depth) << " wave=" << int(lf.wave) << " out=" << s->trigLfo[2]
              << "\n";
    shot(ui, "ui-9-lfo.png");
    // v0.4: generator (euclidean 5, then accidents) on track 6, stems export.
    ui.mouseDown(100, 124 + 5 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 0;
    host.answers = {2};
    ui.mouseDown(376 + 756 + 40, 195, 0, 0);
    ui.mouseUp(0, 0, 0);
    std::cout << "gen: " << ui.status << "\n";
    host.answers = {13};
    ui.mouseDown(376 + 756 + 40, 195, 0, 0);
    ui.mouseUp(0, 0, 0);
    std::cout << "gen: " << ui.status << "\n";
    s = grab(*engine);
    int hits = 0;
    for (const auto& st : s->sequences[0].trig.tracks[5].steps) hits += st.trig;
    std::cout << "track6 trigs=" << hits << "\n";
    shot(ui, "ui-10-generate.png");
    std::filesystem::create_directories("/tmp/stems");
    host.saveAnswer = "/tmp/stems/demo.wav";
    host.answers = {11, 2};
    ui.mouseDown(1388, 34, 0, 0);
    ui.mouseUp(0, 0, 0);
    std::cout << "stems: " << ui.status << "\n";
    // v0.5: sound browser, resample on track 9, chop it in 16 slices.
    ui.mouseDown(100, 124 + 8 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.mouseDown(1400, 90, 0, 0);
    ui.mouseUp(0, 0, 0);
    std::cout << "browser: " << ui.status << "\n";
    ui.mouseDown(600, 226 + 4 * 30 + 10, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.tick();
    ui.mouseDown(600, 226 + 4 * 30 + 10, 0, 0);
    ui.mouseUp(0, 0, 0);
    s = grab(*engine);
    std::cout << "track9 sample=" << s->names[8] << "\n";
    shot(ui, "ui-11-browser.png");
    host.answers = {0};
    ui.mouseDown(376 + 14 + 100, 828, 0, 0);
    ui.mouseUp(0, 0, 0);
    std::cout << "resample: " << ui.status << "\n";
    host.answers = {1};
    ui.mouseDown(376 + 330 + 100, 828, 0, 0);
    ui.mouseUp(0, 0, 0);
    std::cout << "chop: " << ui.status << "\n";
    s = grab(*engine);
    {
        const auto& st = s->sequences[0].trig.tracks[8].steps[5];
        std::cout << "slice6 trig=" << st.trig << " locks=" << int(st.lockCount) << "\n";
    }
    ui.key(KeyEscape, true, 0);
    ui.page = 1;
    shot(ui, "ui-12-chop.png");
    // v0.7: AMP page with sends, hold a step + wheel = lock, double-click reset, sound undo, shared FX page.
    ui.mouseDown(100, 124 + 1 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 3;
    ui.wheel(376 + 5 * 151 + 60, 520, 20, 0);
    s = grab(*engine);
    std::cout << "snare delay send=" << s->sequences[0].trig.tracks[1].sendDelay << "\n";
    ui.mouseDown(376 + 4 * 151 + 60, 520, 0, 0);
    ui.mouseUp(0, 0, 0); // touch ENVOI RÉVERBE
    ui.mouseDown(376 + 4 * 74 + 20, 280, 0, 0);
    ui.wheel(376 + 4 * 74 + 20, 280, 25, 0);
    ui.mouseUp(0, 0, 0); // hold step 5 (a trig) + wheel
    s = grab(*engine);
    {
        const auto& st = s->sequences[0].trig.tracks[1].steps[4];
        std::cout << "held step5 trig=" << st.trig << " locks=" << int(st.lockCount) << " (" << ui.status << ")\n";
    }
    ui.mouseDown(376 + 5 * 151 + 60, 520, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.mouseDown(376 + 5 * 151 + 60, 520, 0, 0);
    ui.mouseUp(0, 0, 0); // double-click ENVOI DELAY
    s = grab(*engine);
    std::cout << "after double-click delay send=" << s->sequences[0].trig.tracks[1].sendDelay << "\n";
    shot(ui, "ui-13-sends.png");
    ui.wheel(376 + 1 * 151 + 60, 520, 15, 0);
    s = grab(*engine);
    const double decayBefore = s->edits[1].decay;
    ui.key(KeyEscape, true, 0);
    for (int i = 0; i < 30; ++i) ui.tick();
    ui.key('Z', true, ModControl);
    s = grab(*engine);
    std::cout << "sound undo decay " << decayBefore << " -> " << s->edits[1].decay << "\n";
    ui.page = 9;
    ui.wheel(376 + 4 * 151 + 60, 520, 1, 0);
    ui.mouseDown(376 + 1208 - 50, 410, 0, 0);
    ui.mouseUp(0, 0, 0);
    s = grab(*engine);
    std::cout << "shared fx division=" << s->sendFx.delayDivision << " pingpong=" << s->sendFx.delayPingPong << "\n";
    for (int b = 0; b < 120; ++b) engine->render(block);
    ui.tick();
    shot(ui, "ui-14-shared.png");
    ui.mouseDown(100, 124 + 8 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 1;
    ui.mouseMove(376 + 30, 300, 0);
    shot(ui, "ui-15-waveform.png");
    // v0.8: a click chooses a step for the TRIG page; knobs on an empty step place a trig; empty FX page.
    ui.key(KeyEscape, true, 0);
    ui.mouseDown(100, 124 + 0 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 0;
    ui.mouseDown(376 + 2 * 74 + 30, 280, 0, 0); // empty step 3 → trig + chosen
    ui.mouseUp(0, 0, 0);
    ui.mouseDown(376 + 3 * 151 + 60, 520, 0, 0); // probability: drag LEFT/down
    ui.mouseMove(376 + 3 * 151 + 20, 540, 0);
    ui.mouseUp(0, 0, 0);
    {
        auto s8 = grab(*engine);
        const auto& st = s8->sequences[0].trig.tracks[0].steps[2];
        std::cout << "v0.8 click step3 trig=" << st.trig << " prob=" << int(st.probability) << " (" << ui.status << ")\n";
    }
    ui.mouseDown(376 + 4 * 151 + 60, 520, 0, 0); // click CONDITION → menu
    ui.mouseUp(0, 0, 0);
    shot(ui, "ui-16-trig-chosen.png");
    ui.mouseDown(376 + 2 * 74 + 30, 280, 0, 0); // re-click → removed
    ui.mouseUp(0, 0, 0);
    {
        auto s8 = grab(*engine);
        std::cout << "v0.8 re-click step3 trig=" << s8->sequences[0].trig.tracks[0].steps[2].trig << "\n";
    }
    ui.page = 6;
    shot(ui, "ui-17-fx-empty.png");
    ui.mouseDown(376 + 1 * 96 + 40, 194, 0, 0); // page 17-32 on a 16-step track → extend menu
    ui.mouseUp(0, 0, 0);
    ui.mouseDown(560, 34, 0, 0); // swing click → menu
    ui.mouseUp(0, 0, 0);
    // v0.9: FILTRE page on the bass, NOTES page (chord + arpeggiator) on a MIDI track, SAMPLE knob.
    ui.key(KeyEscape, true, 0);
    ui.mouseDown(100, 124 + 12 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 2;
    ui.wheel(376 + 1 * 151 + 60, 520, 10, 0); // RÉSONANCE
    for (int b = 0; b < 60; ++b) engine->render(block);
    ui.tick();
    shot(ui, "ui-18-filter.png");
    ui.mouseDown(100, 124 + 15 * 46 + 20, 0, 0);
    ui.mouseUp(0, 0, 0);
    ui.page = 1;
    ui.wheel(376 + 0 * 151 + 60, 520, 29, 0); // NOTE 2 → +4
    ui.wheel(376 + 1 * 151 + 60, 520, 32, 0); // NOTE 3 → +7
    ui.wheel(376 + 4 * 151 + 60, 520, 1, 0);  // ARP MODE → MONTANT
    {
        auto s9 = grab(*engine);
        const auto& tr = s9->sequences[0].trig.tracks[15];
        std::cout << "v0.9 notes page: note2=" << tr.extra[size_t(lab::TrigNote2 - lab::TrigExtraFirst)]
                  << " note3=" << tr.extra[size_t(lab::TrigNote3 - lab::TrigExtraFirst)] << " arp=" << int(tr.arpMode) << " (" << ui.status
                  << ")\n";
    }
    shot(ui, "ui-19-notes.png");
    std::cout << "status: " << ui.status << "\n";
    return 0;
}
