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
    auto render = [&](int blocks) {
        for (int b = 0; b < blocks; ++b) engine->render(block);
        ui.tick();
    };
    auto click = [&](int x, int y, int button = 0, int mods = 0) {
        ui.mouseDown(x, y, button, mods);
        ui.mouseUp(x, y, button);
    };
    auto drag = [&](int x, int y, int dx, int dy) {
        ui.mouseDown(x, y, 0, 0);
        ui.mouseMove(x + dx, y + dy, 0);
        ui.mouseUp(x + dx, y + dy, 0);
    };
    // Panel coordinates (see the layout in ui.cpp).
    auto key = [](int i) { return std::pair<int, int>{316 + i * 78 + (i / 4) * 6 + 36, 715}; };
    auto knob = [](int i) { return std::pair<int, int>{1076 + (i % 4) * 127 + 60, 16 + (i / 4) * 190 + 90}; };
    auto pageKey = [](int i) { return std::pair<int, int>{1076 + i * 85 + 39, 425}; };
    auto pressKey = [&](int i, int button = 0, int mods = 0) { click(key(i).first, key(i).second, button, mods); };
    auto page = [&](int i, int mods = 0) { click(pageKey(i).first, pageKey(i).second, 0, mods); };
    auto selectTrack = [&](int t) {
        click(60, 104); // TRK
        pressKey(t);
    };
    const int TRK[2] = {60, 104}, PTN[2] = {159, 104}, MUTE[2] = {258, 104}, FUNC[2] = {60, 162}, PERF[2] = {159, 162},
              SONS[2] = {258, 162};
    const int REC[2] = {60, 715};
    (void)TRK;
    engine->setPlaying(true);
    render(100);
    shot(ui, "ui-1-demo.png");

    // 1. TRK + key 13 = bass track; HOLD (right-click) on step 4, SRC page, drag PITCH = lock.
    click(TRK[0], TRK[1]);
    shot(ui, "ui-6-trk.png");
    pressKey(12);
    pressKey(3, 1); // hold step 4
    page(1);        // SRC
    drag(knob(0).first, knob(0).second, 0, -40);
    auto s = grab(*engine);
    {
        const auto& st = s->sequences[0].trig.tracks[12].steps[3];
        std::cout << "selected=" << ui.selectedTrack << " hold step4 trig=" << st.trig << " locks=" << int(st.lockCount) << " ("
                  << ui.status << ")\n";
    }
    shot(ui, "ui-2-locks.png");
    ui.key(KeyEscape, true, 0);

    // 2. FLTR page of the bass, resonance up.
    page(2);
    ui.wheel(knob(1).first, knob(1).second, 10, 0);
    render(60);
    shot(ui, "ui-10-filter.png");
    // AMP page: envelope + sends
    page(3);
    ui.wheel(knob(1).first, knob(1).second, 20, 0);
    s = grab(*engine);
    std::cout << "bass decay=" << s->edits[12].decay << "\n";
    shot(ui, "ui-12-amp.png");

    // 3. Track 1: click key 3 (empty) = trig + chosen, TRIG page: probability down; condition menu.
    selectTrack(0);
    page(0);
    pressKey(2);
    drag(knob(3).first, knob(3).second, -20, 20);
    host.answers = {3};
    click(knob(4).first, knob(4).second); // CONDITION → list
    s = grab(*engine);
    {
        const auto& st = s->sequences[0].trig.tracks[0].steps[2];
        std::cout << "step3 trig=" << st.trig << " prob=" << int(st.probability) << " cond=" << int(st.condition) << "\n";
    }
    ui.key(KeyRight, true, 0); // micro-timing of the chosen step
    ui.key(KeyUp, true, 0);    // retrig
    s = grab(*engine);
    std::cout << "step3 micro=" << int(s->sequences[0].trig.tracks[0].steps[2].micro)
              << " retrig=" << int(s->sequences[0].trig.tracks[0].steps[2].retrig) << "\n";
    shot(ui, "ui-3-trig.png");
    pressKey(2); // re-click = removed
    s = grab(*engine);
    std::cout << "re-click step3 trig=" << s->sequences[0].trig.tracks[0].steps[2].trig << "\n";

    // 4. FX page: empty slot 3 → choose an effect from the screen; FX key cycles.
    page(4);
    page(4);
    page(4);
    shot(ui, "ui-5-fx-empty.png");
    host.answers = {2};
    click(700, 200); // the big "empty slot" area
    s = grab(*engine);
    std::cout << "fx3 effect=" << int(s->edits[0].inserts[2].effect) << "\n";
    shot(ui, "ui-5-fx.png");

    // 5. MOD page: destination list.
    page(5);
    host.answers = {6};
    click(knob(3).first, knob(3).second);
    ui.wheel(knob(2).first, knob(2).second, 40, 0);
    render(40);
    s = grab(*engine);
    std::cout << "lfo dest=" << int(s->sequences[0].trig.tracks[0].lfo.destination)
              << " depth=" << int(s->sequences[0].trig.tracks[0].lfo.depth) << "\n";
    shot(ui, "ui-9-lfo.png");

    // 6. FUNC + FLTR = shared effects.
    click(FUNC[0], FUNC[1]);
    page(2);
    shot(ui, "ui-13-shared.png");
    page(0);

    // 7. PERF: scene 2 edit, crossfader.
    click(PERF[0], PERF[1]);
    drag(400 + 100, 276, 250, 0);
    s = grab(*engine);
    std::cout << "crossfader=" << s->crossfader << "\n";
    render(20);
    shot(ui, "ui-8-perf.png");
    ui.wheel(knob(5).first, knob(5).second, -10, 0); // macro 6
    click(PERF[0], PERF[1]);

    // 8. MUTE mode: mute the hat.
    click(MUTE[0], MUTE[1]);
    pressKey(2);
    s = grab(*engine);
    std::cout << "hat muted=" << s->sequences[0].tracks[2].mute << "\n";
    render(20);
    shot(ui, "ui-7-mute.png");
    pressKey(2);
    click(MUTE[0], MUTE[1]);

    // 9. PTN + key 2 = pattern B queued.
    click(PTN[0], PTN[1]);
    pressKey(1);
    s = grab(*engine);
    std::cout << "queued pattern=" << s->queuedSequence << "\n";
    engine->selectSequence(0);

    // 10. PADS (REC off): key 1 plays the kick.
    click(REC[0], REC[1]);
    pressKey(0);
    render(10);
    shot(ui, "ui-16-pads.png");
    click(REC[0], REC[1]);

    // 11. MIDI track 16: NOTES page (SRC key), chord + arpeggiator, CC page.
    selectTrack(15);
    click(1076 + 2 * 127 + 90, 504); // MIDI half of SON | MIDI
    page(1);
    ui.wheel(knob(0).first, knob(0).second, 29, 0);
    ui.wheel(knob(1).first, knob(1).second, 32, 0);
    ui.wheel(knob(4).first, knob(4).second, 1, 0);
    s = grab(*engine);
    {
        const auto& tr = s->sequences[0].trig.tracks[15];
        std::cout << "midi type=" << int(tr.type) << " note2=" << tr.extra[size_t(lab::TrigNote2 - lab::TrigExtraFirst)]
                  << " arp=" << int(tr.arpMode) << "\n";
    }
    shot(ui, "ui-4-midi.png");
    page(3);
    shot(ui, "ui-14-cc.png");

    // 12. Browser, resample, chop on track 9.
    selectTrack(8);
    click(SONS[0], SONS[1]);
    shot(ui, "ui-11-browser.png");
    host.answers = {0};
    click(316 + 14 + 150, 860 - 32); // RÉÉCHANTILLONNER
    std::cout << "resample: " << ui.status << "\n";
    host.answers = {1};
    click(316 + 330 + 150, 860 - 32); // DÉCOUPER
    std::cout << "chop: " << ui.status << "\n";
    ui.key(KeyEscape, true, 0);
    page(1);
    shot(ui, "ui-15-src.png");

    // 13. Undo / redo, generator.
    ui.key('Z', true, ModControl);
    std::cout << "undo: " << ui.status << "\n";
    host.answers = {2};
    click(159, 278); // GÉNÉRER
    std::cout << "gen: " << ui.status << "\n";

    // 14. Keyboard: TRK held with T + key 2, then 1–8 / Q–I place trigs.
    ui.key('T', true, 0);
    ui.key('2', true, 0);
    ui.key('T', false, 0);
    ui.key('Q', true, 0);
    s = grab(*engine);
    std::cout << "keyboard: track=" << ui.selectedTrack << " step9 trig=" << s->sequences[0].trig.tracks[1].steps[8].trig << "\n";
    std::cout << "status: " << ui.status << "\n";
    return 0;
}
