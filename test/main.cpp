// Decorates a sample layout and checks the rules that matter in the game.
#include "../src/core/Deco.hpp"
#include "../src/core/Picture.hpp"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <fstream>
#include <sstream>
using namespace deco;
// Written by tools outside of the repo: one object per line, the fields in the order of the struct.
static Layout load(char const* path) {
    Layout l; std::ifstream f(path); std::string line;
    while (std::getline(f, line)) {
        std::istringstream in(line); LayoutObject o; int k, fx, fy;
        if (line[0] == 't') { char t; float x, y; in >> t >> x >> y; l.trail.push_back({x, y}); continue; }      // the way of a playtest
        if (!(in >> k >> o.id >> o.x >> o.y >> o.w >> o.h >> o.px >> o.py >> o.rot >> o.scale >> fy >> fx)) continue;
        o.kind = Kind(k); o.flipY = fy; o.flipX = fx;
        in >> o.scaleX >> o.ow >> o.oh >> o.light >> o.layer;      // newer files only
        l.objects.push_back(o);
    }
    // A slope without a hitbox is written down as decoration.
    std::vector<int> ids; for (auto& o : l.objects) if (o.kind == Kind::Slope) ids.push_back(o.id);
    for (auto& o : l.objects) if (o.kind == Kind::Decor && std::find(ids.begin(), ids.end(), o.id) != ids.end()) { o.kind = Kind::Filler; o.ramp = true; }
    return l;
}
static void write(std::string const& path, Plan const& p, Result r, Layout const* l = nullptr) {
    for (auto& o : r.objects) for (auto c : {&o.slot, &o.detail}) if (*c >= OWN_CHANNEL) *c = *c == OWN_CHANNEL + 1010 ? Fill : Light;     // black and white
    if (l) for (auto& q : r.painted) { auto& o = l->objects[q.index]; float sx = o.scaleX > 0 ? o.scaleX : o.scale; r.objects.push_back({o.id, o.px, o.py, o.rot + (o.flipY ? 180 : 0), sx * (o.flipX != o.flipY ? -1 : 1), o.scale, q.main, q.detail, q.z ? q.z : std::max(1, o.layer), q.zo, ""}); }
    std::ofstream f(path);
    auto part = getenv("SECTION"); auto& c = p.sections[std::min(p.sections.size() - 1, size_t(part ? atoi(part) : 0))].colors;     // the pictures show the colours of one section
    f << c.bg.r << " " << c.bg.g << " " << c.bg.b << " " << c.ground.r << " " << c.ground.g << " " << c.ground.b << "\n";
    for (int s = 0; s < CHANNEL_COUNT; s++) { if (p.build != Build::None) { int v = s == Light ? 255 : 0; f << v << " " << v << " " << v << " 1 0\n"; continue; } f << slotColor(c, s).r << " " << slotColor(c, s).g << " " << slotColor(c, s).b << " " << slotOpacity(p, s) << " " << slotBlending(s) << "\n"; }
    f << toLevelString(r.objects, 100, 777);
}
static std::vector<int> freeGroups() { std::vector<int> g; for (int i = 9000; i > 100; i--) g.push_back(i); return g; }
// The layout with a structure, the way the editor hands it over to a deco style.
static void build(Layout& l, std::string const& style) {
    for (auto& o : decorate(l, preset(style), 7, 1000000, 100).objects) if (o.zo == NEW_BLOCK) {
        bool up = int(std::round(o.rot / 90)) % 2 == 0;
        LayoutObject q {Kind::Filler, o.id, o.x, o.y, 30 * (up ? o.sx : o.sy), 30 * (up ? o.sy : o.sx), o.x, o.y, o.rot, o.sy};
        q.scaleX = o.sx; q.ow = 30 * o.sx; q.oh = 30 * o.sy; q.ramp = o.id == 1747 || o.id == 289 || o.id == 315; q.light = 0; q.layer = 1;
        if (o.id == 40 || o.id == 662) q.h = q.oh = 15;
        if (o.id == 195 || o.id == 661) q.w = q.ow = q.h = q.oh = 15;
        if (o.id == 8 || o.id == 39 || o.id == 103 || o.id == 392) { q.kind = Kind::Hazard; q.w = 6; q.h = 9; }
        if (o.id == 1735 || o.id == 1736) { q.kind = Kind::Hazard; q.w = q.h = o.id == 1735 ? 36 : 27; }
        l.objects.push_back(q);
    }
}
static Layout sample() {
    Layout l;
    auto block = [&](int cx, int cy, int w = 1, int h = 1) { for (int i = 0; i < w; i++) for (int j = 0; j < h; j++) l.objects.push_back({Kind::Solid, 1, (cx + i) * 30.f + 15, (cy + j) * 30.f + 15, 30, 30}); };
    auto spike = [&](int cx, int cy) { l.objects.push_back({Kind::Hazard, 8, cx * 30.f + 15, cy * 30.f + 15, 6, 12, cx * 30.f + 15, cy * 30.f + 15}); };
    block(8, 0, 4, 1); spike(12, 0); spike(13, 0); block(14, 0, 3, 2); block(17, 0, 5, 3); spike(20, 3);
    for (int i = 0; i < 4; i++) { l.objects.push_back({Kind::Solid, 40, (24 + i * 3) * 30.f + 15, (2 + i % 2) * 30.f + 23, 30, 14}); }
    l.objects.push_back({Kind::Interactive, 36, 29 * 30.f, 130, 36, 36});
    block(36, 0, 14, 2); block(36, 7, 14, 4); spike(42, 2); l.objects.push_back({Kind::Hazard, 39, 48 * 30.f + 15, 67, 9, 6, 48 * 30.f + 15, 67}); l.objects.push_back({Kind::Hazard, 88, 56.5f * 30, 135, 50, 50, 56.5f * 30, 135}); block(45, 2, 2, 1); block(50, 0, 6, 1);
    block(58, 3, 5, 1); block(60, 4, 1, 1); block(66, 0, 8, 5); block(66, 9, 8, 3); l.objects.push_back({Kind::Speed, 202, 64 * 30.f, 100, 30, 60});
    l.objects.push_back({Kind::Solid, 1, 78 * 30.f + 22, 40, 30, 30});  // between the grid lines
    l.objects.push_back({Kind::Solid, 1, 80 * 30.f, 40, 42, 42, 80 * 30.f, 40, 45});  // turned, has to stay untouched
    auto slope = [&](float x, float y, float w, float rot, bool fx, bool fy) { l.objects.push_back({Kind::Slope, 289, x, y, w, 30, x, y, rot, 1, fy, fx}); };
    slope(52 * 30.f + 15, 45, 30, 0, false, false); block(53, 1); slope(54 * 30.f + 15, 45, 30, 90, false, false);
    return l;
}
int main(int argc, char** argv) {
    if (argc == 3 && std::string(argv[1]) == "beat") {  // raw mono floats, 22050 Hz
        std::ifstream f(argv[2], std::ios::binary); std::vector<float> d(22050 * 60); f.read((char*)d.data(), d.size() * 4); d.resize(f.gcount() / 4);
        auto b = findBeat(d, 22050); printf("%.2f BPM, start %.3f, clarity %.1f\n", b.bpm, b.start, b.clarity); return 0;
    }
    if (argc == 5) {    // out file, style, layout file, theme
        auto l = load(argv[3]); if (auto s = getenv("STRUCT")) build(l, s); auto p = preset(argv[2], size_t(atoi(argv[4]))); if (getenv("THRIFT")) p.thrift = atoi(getenv("THRIFT")); auto r = decorate(l, p, 7, getenv("LIMIT") ? size_t(atoi(getenv("LIMIT"))) : 1000000, 100, 1, freeGroups());
        size_t blocks = 0, drawn = 0;
        for (auto& o : l.objects) blocks += o.kind == Kind::Solid || o.kind == Kind::Slope;
        for (auto i : r.covered) drawn += l.objects[i].kind == Kind::Solid || l.objects[i].kind == Kind::Slope;
        printf("%s: %zu objects, %zu of %zu blocks drawn\n", argv[2], r.objects.size(), drawn, blocks);
        write(argv[1], p, r, &l);
        auto cam = findCamera(l); std::ofstream way(std::string(argv[1]) + ".cam");
        for (size_t i = 0; i < cam.path.size(); i++) way << cam.path[i] << " " << cam.bottom[i] << " " << cam.low[i] << " " << cam.high[i] << " " << cam.view[i] << "\n";
        std::ofstream rest(std::string(argv[1]) + ".rest");
        for (size_t i = 0; i < l.objects.size(); i++) if (!std::binary_search(r.covered.begin(), r.covered.end(), i)) { auto& o = l.objects[i]; rest << int(o.kind) << " " << o.id << " " << o.px << " " << o.py << " " << o.rot << " " << (o.scaleX > 0 ? o.scaleX : o.scale) << " " << o.scale << " " << o.flipX << " " << o.flipY << "\n"; }
        return 0;
    }
    auto l = sample();
    size_t solids = 0; for (auto& o : l.objects) solids += o.kind == Kind::Solid || o.kind == Kind::Hazard || o.kind == Kind::Slope;
    for (auto& n : presetNames()) {
        auto p = preset(n); p.pulseBpm = 140;
        for (auto& m : p.modules) for (auto& x : m.parts) if (!findObject(x.object)) { printf("unknown object %s in %s\n", x.object.c_str(), n.c_str()); return 1; }
        auto free = freeGroups();
        auto r = decorate(l, p, 7, 20000, 100, 1, free), again = decorate(l, p, 7, 20000, 100, 1, free);
        if (toLevelString(r.objects, 100, 777) != toLevelString(again.objects, 100, 777)) { puts("not deterministic"); return 1; }
        // Nothing may pulse with the music.
        auto text = toLevelString(r.objects, 100, 777);
        size_t still = 0;
        for (size_t at = 0; (at = text.find(",372,1,", at)) != std::string::npos; at++) still++;
        if (still != r.objects.size()) { puts("pulses with the music"); return 1; }
        if (r.covered.size() != solids && p.spikes && p.build == Build::None) { printf("covered %zu of %zu\n", r.covered.size(), solids); return 1; }
        if (p.build == Build::None ? decorate(l, p, 7, 50, 100).objects.size() != 50 : decorate(l, p, 7, 5, 100).objects.size() != 5) { puts("limit ignored"); return 1; }
        for (auto& o : r.objects) if (o.slot >= 0 && (std::abs(o.sx) < .01f || std::abs(o.sy) < .01f)) { printf("zero size object %d\n", o.id); return 1; }
        if (argc > 1) {
            write(std::string(argv[1]) + "/" + n + ".txt", p, r);
        }
        printf("%-8s %5zu objects\n", n.c_str(), r.objects.size());
    }
    // A colour of one's own arrives exactly as picked, in every section.
    for (int role = 0; role < int(OWN_COLORS.size()); role++) {
        auto p = preset("relic", 3);
        setOwnColor(p, role, {12, 200, 90});
        for (auto& x : p.sections) if (auto c = ownColor(x.colors, role); c.r != 12 || c.g != 200 || c.b != 90) { puts("own colour lost"); return 1; }
    }
    // Clicks at 128 BPM, the first one after 0.2 seconds.
    {
        std::vector<float> clicks(22050 * 30);
        for (double t = .2; t < 29.9; t += 60 / 128.) for (int i = 0; i < 900; i++) clicks[size_t(t * 22050) + i] = std::sin(i * .03f) * (1 - i / 900.f);
        auto b = findBeat(clicks, 22050);
        if (std::abs(b.bpm - 128) > .1f || std::abs(b.start - .2f) > .02f) { printf("beat wrong: %f %f\n", b.bpm, b.start); return 1; }
    }
    // Floating always comes back to where it started: as many ways up as down, give or take the last one.
    {
        auto p = preset("space"); p.motion = true;
        auto r = decorate(sample(), p, 1, 30000, 100, 40);
        int triggers = 0, grouped = 0;
        for (auto& o : r.objects) { triggers += o.id == 901; grouped += o.group != 0; }
        if (!triggers || !grouped || toLevelString(r.objects, 100, 777, 40).find(",57,41,") == std::string::npos) { puts("motion missing"); return 1; }
    }
    // A structure never stands on a platform somebody could walk on, unless a playtest went below it.
    for (bool played : {false, true}) for (auto& n : presetNames()) if (presetCategory(n) == Category::Structure) {
        Layout p; for (int i = 0; i < 8; i++) p.objects.push_back({Kind::Solid, 1, 615 + i * 30.f, 165, 30, 30});
        for (int i = 0; i < 14; i++) p.objects.push_back({Kind::Solid, 1, 15 + i * 30.f, 15, 30, 30});
        if (played) for (int x = 0; x < 1200; x += 5) p.trail.push_back({float(x), 45});
        size_t added = 0;
        for (auto& o : decorate(p, preset(n), 7, 20000, 100).objects) if (o.zo == NEW_BLOCK && o.x > 600 && o.x < 855) { added++; if (played ? std::abs(o.y - 45) < 45 : o.y > 165 && o.y < 315) { printf("%s stands in the way\n", n.c_str()); return 1; } }
        if (played && !added) { printf("%s builds nothing\n", n.c_str()); return 1; }
    }
    // A hollow frame of blocks is one structure: its inside gets filled and has no outline of its own.
    {
        Layout h;
        for (int x = 0; x < 5; x++) for (int y = 0; y < 4; y++) if (x == 0 || x == 4 || y == 0 || y == 3) h.objects.push_back({Kind::Solid, 1, 300 + x * 30.f, 75 + y * 30.f, 30, 30});
        Plan p = preset("midnight"); p.background = false; p.modules.clear(); p.support = Support::None;
        float area = 0;
        for (auto& o : decorate(h, p, 1, 5000, 100).objects) if (o.slot == Fill && o.id == 916 && o.z == 5 && o.zo == 1) area += o.sx * o.sy * 225;
        if (std::abs(area - 5 * 4 * 900) > 1) { printf("hollow frame not filled: %f\n", area); return 1; }
    }
    // Blocks that reach far down do not pull the deco with them, it stays where the player is.
    {
        Layout high; auto wall = [&](int x, int y) { high.objects.push_back({Kind::Solid, 1, x * 30.f + 15, y * 30.f + 15, 30, 30, x * 30.f + 15, y * 30.f + 15}); };
        for (int x = 0; x < 120; x++) { wall(x, 40); if (x % 12 == 0) for (int y = 0; y < 40; y++) wall(x, y); }
        auto cam = findCamera(high);
        for (int x = 20; x < 110; x++) if (cam.path[x] < 1200 || cam.low[x] < 1000 || cam.high[x] > 1600) { printf("camera off at %d: player %.0f, screen %.0f to %.0f\n", x, cam.path[x], cam.low[x], cam.high[x]); return 1; }
        size_t seen = 0, all = 0;
        for (auto& o : decorate(high, preset("forest"), 1, 100000, 100).objects) if (o.z == -5 || o.z == -3) { all++; seen += o.y > 950 && o.y < 1650; }
        if (seen < all * .8f) { printf("only %zu of %zu background objects on screen\n", seen, all); return 1; }
        // A playtest beats the estimate.
        for (float x = 0; x < 3600; x += 5) high.trail.push_back({x, 600});
        if (auto c = findCamera(high); c.known < 100 || std::abs(c.path[50] - 600) > 1) { printf("playtest path ignored\n"); return 1; }
    }
    // Whatever the ID is, listed in the editor or not, an object of a kind that can be seen gets something.
    {
        Plan p = preset("midnight"); p.background = false; p.modules.clear(); p.support = Support::None;
        p.modules.push_back({});     // without any modules only the structure is wanted, and orbs get no light
        for (int id = 1; id <= 6000; id++) for (auto k : {Kind::Solid, Kind::Slope, Kind::Hazard, Kind::Filler, Kind::Decor, Kind::Interactive}) {
            Layout one; LayoutObject o {k, id, 300, 200, 30, 30, 300, 200}; o.ow = o.oh = 30; one.objects.push_back(o);
            auto r = decorate(one, p, 1, 5000, 100);
            bool near_ = false;
            for (auto& q : r.objects) near_ |= std::abs(q.x - 300) < 40 && std::abs(q.y - 200) < 40;
            if (!near_ && r.painted.empty()) { printf("object %d of kind %d gets nothing\n", id, int(k)); return 1; }
        }
    }
    // Every object takes part: fillers belong to their block, unknown hazards and loose decoration get the colours.
    {
        Plan p = preset("midnight"); p.background = false; p.modules.clear(); p.support = Support::None;
        auto filledAt = [&](Layout const& l, float x, float y) {
            for (auto& o : decorate(l, p, 1, 5000, 100).objects)
                if (o.slot == Fill && o.id == 916 && std::abs(o.x - x) < std::abs(o.sx) * 7.5f && std::abs(o.y - y) < std::abs(o.sy) * 7.5f) return true;
            return false;
        };
        auto put = [](Layout& l, Kind k, int id, float x, float y, float w = 30, float h = 30, float rot = 0, bool flipX = false) {
            LayoutObject o {k, id, x, y, w, h, x, y, rot}; o.flipX = flipX; o.ow = std::fmod(rot, 180.f) ? h : w; o.oh = std::fmod(rot, 180.f) ? w : h; l.objects.push_back(o);
        };
        Layout all;
        put(all, Kind::Solid, 1, 300, 105); put(all, Kind::Filler, 5, 330, 105); put(all, Kind::Filler, 5, 600, 105); put(all, Kind::Hazard, 12345, 400, 105); put(all, Kind::Decor, 211, 500, 105);
        auto r = decorate(all, p, 1, 5000, 100);
        if (r.covered.size() != 5 || r.painted.size() != 3) { printf("left out: %zu covered, %zu painted\n", r.covered.size(), r.painted.size()); return 1; }
        if (!filledAt(all, 330, 105)) { puts("filler not part of its block"); return 1; }
        r = decorate(all, p, 1, 10, 100);
        if (r.objects.size() + r.painted.size() > 10) { puts("limit ignored by painted objects"); return 1; }
        // Two lines that face each other are a pillar.
        Layout pillar;
        put(pillar, Kind::Solid, 468, 300, 105, 1.5f, 30, 270); put(pillar, Kind::Solid, 468, 330, 105, 1.5f, 30, 90);
        if (!filledAt(pillar, 315, 105)) { puts("pillar of lines not filled"); return 1; }
        // Slopes that form a V are one body, unless something the player needs is inside.
        Layout v;
        for (int i = 0; i < 4; i++) { put(v, Kind::Slope, 291, 315 + i * 30.f, 300 - i * 60.f, 30, 60, 180, true); put(v, Kind::Slope, 291, 525 - i * 30.f, 300 - i * 60.f, 30, 60, 180, false); }
        if (!filledAt(v, 420, 285)) { puts("V not filled"); return 1; }
        put(v, Kind::Interactive, 36, 420, 285);
        if (filledAt(v, 420, 285)) { puts("orb buried"); return 1; }
    }
    if (!decorate({}, preset("cave"), 1, 100, 100).objects.empty()) { puts("empty level"); return 1; }
    // Pictures: close to the original, no gaps, within the limit, transparent parts stay empty.
    {
        Picture p {400, 240, {}};
        for (int y = 0; y < p.h; y++) for (int x = 0; x < p.w; x++) {
            bool in = std::hypot(x - 200, y - 120) < 70;
            for (int v : {in ? 240 : x / 2, in ? 60 + y / 2 : 90, in ? 40 : 200 - y / 2, 255}) p.rgba.push_back(uint8_t(v));
        }
        auto off = [&](Picture const& q) { double d = 0; for (size_t i = 0; i < p.rgba.size(); i++) if (i % 4 < 3 && p.rgba[i / 4 * 4 + 3]) d += std::pow(p.rgba[i] - q.rgba[i], 2); return std::sqrt(d / (p.w * p.h * 3)); };
        for (bool clear : {false, true}) {
            if (clear) for (size_t i = 0; i < p.rgba.size(); i += 4) if (std::hypot(float(i / 4 % p.w) - 200, float(i / 4 / p.w) - 120) >= 70) p.rgba[i + 3] = 0;
            for (size_t limit : {1, 50, 600}) {
                auto m = buildMosaic({&p, 1}, limit); auto q = drawMosaic(m, p.w); auto s = mosaicString(m, 500, 300, 240, {3, 4, 5, 6, 7}, -5, 7768);
                if (limit > 1 && m.shapes.size() > limit) { printf("picture: %zu objects instead of %zu\n", m.shapes.size(), limit); return 1; }
                if (size_t(std::count(s.begin(), s.end(), ';')) != m.shapes.size() || s.find("nan") != s.npos || s.find("inf") != s.npos) { puts("picture: broken level string"); return 1; }
                if (s.find("1,3800,") != s.npos) { puts("picture: the game draws 3800 with the wrong sprite sheet"); return 1; }
                if (limit < 600) continue;
                size_t holes = 0, extra = 0; for (size_t i = 3; i < q.rgba.size(); i += 4) { holes += p.rgba[i] && q.rgba[i] < 200; extra += !p.rgba[i] && q.rgba[i] > 60; }
                if (off(q) > 6 || holes > (clear ? 300u : 0u) || extra > 300) { printf("picture: off by %.1f, %zu holes, %zu too much\n", off(q), holes, extra); return 1; }
            }
        }
        if (!buildMosaic({&p, 1}, 600, {}, [](float f) { return f < .3f; }).shapes.empty() || !buildMosaic({}, 600).shapes.empty()) { puts("picture: does not stop"); return 1; }
        for (auto [w, h] : {std::pair{1, 1}, {3, 2}, {2000, 2}, {2, 700}}) { Picture t {w, h, std::vector<uint8_t>(size_t(w) * h * 4, 255)}; drawMosaic(buildMosaic({&t, 1}, 300), 64); }
        // An animation: every picture is its own, what they share is there once, each one is switched on and off.
        std::vector<Picture> film; for (int f = 0; f < 4; f++) {
            Picture t {320, 200, {}};
            for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { bool in = std::hypot(x - 60 - f * 65, y - 100) < 35; for (int v : {in ? 250 : 30 + x / 4, in ? 200 : 40 + y / 2, in ? 40 : 120, 255}) t.rgba.push_back(uint8_t(v)); }
            film.push_back(t);
        }
        auto m = buildMosaic(film, 800); size_t same = 0; for (auto& s : m.shapes) same += s.frame < 0;
        if (m.frames != 4 || m.shapes.size() > 800 || !same || same == m.shapes.size()) { puts("animation: wrong objects"); return 1; }
        for (int f = 0; f < 4; f++) { auto q = drawMosaic(m, 320, f); double d = 0; for (size_t i = 0; i < q.rgba.size() && i < film[f].rgba.size(); i++) d += std::pow(q.rgba[i] - film[f].rgba[i], 2); d = std::sqrt(d / q.rgba.size()); if (d > 8) { printf("animation: picture %d is off by %.1f\n", f, d); return 1; } }
        for (bool loop : {false, true}) {
            auto s = mosaicString(m, 900, 300, 300, {3, 4, 5, 6, 7}, -5, 7768, {{11, 12, 13, 14, 21, 22, 23, 24}, .2f, loop});
            auto count = [&](std::string const& t) { size_t n = 0; for (size_t i = s.find(t); i != s.npos; i = s.find(t, i + 1)) n++; return n; };
            size_t toggles = count("1,1049,"), spawns = count("1,1268,");
            if (toggles != (loop ? 11u : 9u) || spawns != (loop ? 5u : 3u) || toggles + spawns > triggerCount(4)) { printf("animation: %zu toggles, %zu spawns\n", toggles, spawns); return 1; }
        }
    }
    puts("ok");
}
