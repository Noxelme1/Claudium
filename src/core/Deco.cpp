#include "Pen.hpp"
#include "Shapes.hpp"
#include "Stage.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>
#include <unordered_map>
#include <unordered_set>

namespace deco {

// w/h are the real sprite sizes in units, k is a hidden scale factor.
std::vector<CatalogEntry> const& catalog() {
    static std::vector<CatalogEntry> const c {
        {"rect", 916, 30, 30, 2, "plain filled square, stretch it with sx/sy to build bars, towers, frames"},
        {"fade", 1011, 30, 30, 1, "gradient, solid at the bottom and invisible at the top"},
        {"glow_orb", 1886, 60, 60, 1, "soft round light, use color glow or light"},
        {"circle", 497, 50, 50, 1, "filled"}, {"ring", 236, 50, 50, 1, ""},
        {"triangle", 149, 30, 30, 1, "points up"}, {"diamond", 53, 30, 30, 1, ""},
        {"hexagon", 405, 30, 26, 1, "filled"}, {"hex_ring", 395, 48, 42, 1, ""}, {"hex_ring_small", 396, 22, 19, 1, ""},
        {"square_frame", 496, 40, 40, 1, ""}, {"cross", 150, 44, 44, 1, ""}, {"chevron", 460, 28, 44, 1, "points right"},
        {"star", 54, 30, 28, 1, ""}, {"heart", 52, 30, 25, 1, ""}, {"note", 60, 32, 30, 1, "music note"},
        {"dot", 1764, 8, 8, 1, "small ball"}, {"mini_x", 1765, 8, 8, 1, ""}, {"mini_triangle", 1766, 8, 8, 1, ""},
        {"sparkle", 1519, 13, 13, 1, "animated twinkle"},
        {"line", 1753, 30, 1, 1, "thin line"}, {"fade_line", 1754, 30, 1, 1, "line fading out to the right"},
        {"spikes_wide", 18, 128, 41, 1, "mountain/stalagmite silhouette"}, {"spikes_mid", 19, 104, 36, 1, "same"}, {"spikes_small", 20, 73, 29, 1, "same"},
        {"hills_wide", 48, 115, 38, 1, "round hills/cloud bank"}, {"hills_small", 49, 80, 32, 1, "same"},
        {"skyline_wide", 113, 124, 40, 1, "blocky city silhouette"}, {"skyline_mid", 114, 86, 35, 1, "same"}, {"skyline_small", 115, 55, 27, 1, "same"},
        {"cloud_a", 129, 79, 31, 1, ""}, {"cloud_b", 130, 114, 44, 1, ""}, {"cloud_c", 131, 38, 18, 1, ""},
        {"chain_long", 41, 19, 69, 1, "foot at the bottom, good on ceilings"}, {"chain", 110, 19, 34, 1, "same"}, {"chain_ornate", 106, 27, 65, 1, "same"},
        {"thorn_big", 128, 47, 46, 1, "curly thorn plant"}, {"thorn_a", 123, 27, 30, 1, "curly"}, {"thorn_b", 124, 17, 31, 1, ""}, {"thorn_c", 125, 21, 30, 1, ""}, {"thorn_small", 127, 12, 17, 1, ""},
        {"rune", 134, 14, 31, 1, "stacked diamonds"}, {"rune_tall", 190, 14, 49, 1, "same"},
        {"pike_tall", 151, 12, 40, 1, "ornate metal pike"}, {"pike_mid", 152, 15, 30, 1, ""}, {"pike_small", 153, 9, 21, 1, ""},
        {"steps_big", 450, 47, 60, 1, "floating stacked slabs"}, {"steps_mid", 451, 36, 38, 1, ""}, {"steps_small", 452, 25, 21, 1, ""},
        {"grass_a", 406, 13, 14, 1, ""}, {"grass_b", 407, 11, 8, 1, ""}, {"grass_c", 414, 13, 13, 1, ""}, {"grass_big", 906, 25, 20, 1, ""},
        {"reeds_big", 940, 24, 31, 1, "tall thin blades"}, {"reeds_mid", 941, 12, 16, 1, ""}, {"reeds_small", 942, 8, 11, 1, ""},
        {"mounds_wide", 907, 69, 22, 1, "rounded stones or bushes"}, {"mounds_mid", 908, 29, 16, 1, ""}, {"mound", 909, 20, 17, 1, ""}, {"mound_small", 910, 14, 13, 1, ""},
        {"flower", 939, 16, 17, 1, "two colours: detail = petals"},
        {"bush_a", 1919, 30, 21, 1, "leafy, detail = shading"}, {"bush_b", 1920, 30, 17, 1, ""}, {"bush_c", 1921, 30, 25, 1, ""},
        {"crystal_a", 3086, 28, 25, 1, "crystal cluster, detail = inside"}, {"crystal_b", 3088, 29, 20, 1, "wide crystal cluster, detail = inside"},
        {"gear_big", 86, 53, 54, 1, "rotates"}, {"gear_mid", 87, 37, 37, 1, "rotates"}, {"gear_small", 97, 25, 25, 1, "rotates"},
        {"wheel_big", 181, 36, 36, 1, "rotates"}, {"wheel_small", 182, 24, 24, 1, "rotates"}, {"toothed_ring", 138, 51, 51, 1, "rotates"}, {"toothed_ring_small", 139, 27, 27, 1, "rotates"},
        {"blossom_ring", 223, 57, 63, 1, "rotates"}, {"tri_blade", 155, 47, 54, 1, "rotates, decoration only"},
        {"spiral_big", 1058, 40, 40, 1, "rotates"}, {"spiral_small", 1060, 25, 25, 1, "rotates"},
        {"fire_big", 1937, 32, 35, 1, "animated flame"}, {"fire_mid", 1936, 24, 34, 1, "animated"}, {"fire_small", 1939, 18, 28, 1, "animated"},
        {"skull", 1597, 18, 16, 1, ""}, {"skull_tilted", 1596, 19, 16, 1, ""},
        {"scales", 2988, 30, 30, 1, "hanging leaves/scales, attach the top to a ceiling"},
        {"capsule", 3081, 16, 8, 1, "small tech part, detail = inside"}, {"half_dot", 3085, 16, 8, 1, "small tech part, detail = inside"},
    };
    return c;
}

CatalogEntry const* findObject(std::string const& name) {
    for (auto& e : catalog()) if (name == e.name) return &e;
    return nullptr;
}

float Layout::length() const {
    float m = 0;
    for (auto& o : objects) m = std::max(m, o.x + o.w / 2);
    return m;
}

float slotOpacity(Plan const& p, int s) {
    switch (s) {
        case Texture: return std::clamp(p.textureOpacity, 0.f, 1.f);
        case Glow: return std::clamp(p.glow, 0.f, 1.f) * 0.8f;
        case Shade: return 0.3f + 0.4f * std::clamp(p.glow, 0.f, 1.f);
        case Light: return 0.3f;
        case SIGNAL: return 0.65f;
        case Haze: return 0.85f;
        case Far: return 1;
        case Near: return 1;
        default: return 1.f;
    }
}
bool slotBlending(int s) { return s == Glow || s == Light; }

namespace {

constexpr float C = 15;     // solids are analysed on a half-block grid

int64_t key(int x, int y) { return (int64_t(x) << 32) ^ uint32_t(y); }

// A straight exposed side of a solid. (nx, ny) points into the open air.
// a and b tell what happens at its two ends: -1 outer corner, 1 inner corner, 0 runs into the ground.
struct Run { float x, y, len; int nx, ny; bool ground = false; int a = -1, b = -1; int thick = 1; size_t structure = 0; std::string carry; float tipA = 0, tipB = 0; };
// A straight sloped side. It runs from the foot (x1,y1) to the top (x2,y2), (nx,ny) points into the open air.
struct Ramp { float x1, y1, x2, y2, nx, ny; int sx, sy; size_t structure; bool cut1 = false, cut2 = false; float tip1 = 0, tip2 = 0; };
// A slope on the grid. (sx,sy) is the side its right angle is on.
struct Wedge { int l, b, r, t, sx, sy; size_t structure = 0; };
struct Box { int l = 1 << 30, b = 1 << 30, r = -(1 << 30), t = -(1 << 30); };
struct Tile { float x, y; size_t structure; bool rim, roomy; };

struct Engine {
    Layout const& in;
    Plan const& plan;
    Rng rng;
    size_t maxObjects;
    int firstChannel, firstGroup;
    std::vector<int> const* spare = nullptr;    // more free ones, for real depth
    std::vector<SpikeSpot> spots;               // spikes that were drawn
    Result out;
    int tag = 0;            // group of everything that is added

    // Blocks that share angle, size and offset to the grid form a group with an engine of its own.
    // It works on a straight grid, the results are put back into place at the end.
    struct Group {
        float ox = 0, oy = 0, angle = 0, kx = 1, ky = 1;
        int layer = 0;      // slopes that share cells with others need a grid of their own
        std::string carry;
        std::vector<size_t> members;
        bool plain() const { return angle == 0 && kx == 1 && ky == 1; }
    } frame_;
    std::vector<size_t> undrawn;
    bool main = true;
    int index = 0;
    std::vector<Point> const* air = nullptr;    // in front of every slope, the player needs that space
    Shapes const* shapes = nullptr;
    std::string carry;      // groups for everything that is added

    Point toLevel(Point p) const { return turn({(p.x + frame_.ox) * frame_.kx, (p.y + frame_.oy) * frame_.ky}, frame_.angle); }
    Point toGrid(Point p) const { p = turn(p, -frame_.angle); return {p.x / frame_.kx - frame_.ox, p.y / frame_.ky - frame_.oy}; }
    // A member on the grid: middle and size.
    struct Placed { float x, y, w, h; };
    Placed placed(LayoutObject const& o) const {
        float w = o.w, h = o.h;
        if (frame_.angle != 0) { w = o.ow; h = o.oh; if (int(std::round((o.rot - frame_.angle) / 90)) % 2) std::swap(w, h); }
        auto p = toGrid({o.x, o.y});
        return {p.x, p.y, w / frame_.kx, h / frame_.ky};
    }
    void putBack(Out& o) const {
        if (frame_.plain()) { o.x += frame_.ox; o.y += frame_.oy; return; }
        auto p = toLevel({o.x, o.y});
        o.x = p.x; o.y = p.y;
        auto u = turn({1, 0}, o.rot);
        u = {u.x * frame_.kx, u.y * frame_.ky};
        float l = std::hypot(u.x, u.y);
        o.sx *= l;
        o.sy *= frame_.kx * frame_.ky / l;
        o.rot = std::atan2(-u.y, u.x) * 180 / 3.14159265f + frame_.angle;
    }

    std::vector<Wedge> wedges;
    std::unordered_map<int64_t, size_t> wedgeAt;
    std::vector<Ramp> ramps;
    std::vector<Box> bounds;                     // per structure, in cells
    std::vector<Run> placeable;                  // surfaces of all groups, in level coordinates
    struct Start { float x; Palette const* colors; };
    std::vector<Start> starts;                   // where which palette begins

    std::unordered_set<int64_t> solid;
    std::unordered_map<int64_t, int> depth;
    std::vector<std::pair<int, int>> cells;     // sorted by y, x
    std::vector<Run> runs;
    std::vector<Tile> tiles;                     // whole blocks inside the solids
    std::unordered_map<int64_t, size_t> structure;   // which connected shape a cell belongs to
    std::vector<Pattern> style;                  // pattern per structure
    std::unordered_set<int64_t> strangers;       // cells of the level grid that other groups fill
    std::vector<LayoutObject const*> busy;      // things the player has to see, sorted by x

    bool underground(int y) const { return frame_.plain() && y < (frame_.oy > 0 ? -1 : 0); }
    bool isSolid(int x, int y) const { return underground(y) || solid.count(key(x, y)); }
    Wedge const* wedge(int x, int y) const { auto it = wedgeAt.find(key(x, y)); return it == wedgeAt.end() ? nullptr : &wedges[it->second]; }
    // Does the cell touch something when it looks towards (nx,ny)? The straight sides of a slope count.
    bool closed(int x, int y, int nx, int ny) const {
        if (isSolid(x + nx, y + ny)) return true;
        auto w = wedge(x + nx, y + ny);
        if (!w) return false;
        if (nx) return w->sx == -nx && (nx > 0 ? w->l : w->r - 1) == x + nx;
        return w->sy == -ny && (ny > 0 ? w->b : w->t - 1) == y + ny;
    }
    bool filled(int x, int y) const { return isSolid(x, y) || wedgeAt.count(key(x, y)); }
    // Free space in front of a surface, in units.
    float space(float x, float y, int nx, int ny) const {
        int cx = int(std::floor((x + nx * 7) / C)), cy = int(std::floor((y + ny * 7) / C)), n = 0;
        while (n < 24 && !filled(cx + nx * n, cy + ny * n) && !(n > 0 && strangers.count(key(cx + nx * n, cy + ny * n)))) n++;
        return n * C;
    }

    // Far out of the picture the blocks keep their body and outline, more would never be seen.
    bool unseen(Out const& o) const { return cam && o.slot >= 0 && o.slot != Fill && o.slot != Edge && !seen(o.x, o.y, 150 + std::abs(o.sy) * 20); }
    void add(Out o) {
        if (unseen(o)) return;
        if (out.objects.size() >= maxObjects) { out.truncated = true; return; }
        if (tag) o.group = tag;
        if (o.carry.empty()) o.carry = carry;
        out.objects.push_back(std::move(o));
    }
    void rect(float x, float y, float w, float h, int slot, int z, int zo) {
        add({916, x, y, 0, w / 15, h / 15, slot, slot, z, zo, ""});
    }
    // Gradient that is strongest on the line (x,y) and fades out along (dx,dy).
    void fade(float x, float y, float len, float reach, int dx, int dy, int slot, int z, int zo) {
        float rot = dy > 0 ? 0.f : dy < 0 ? 180.f : dx > 0 ? 90.f : 270.f;
        int n = std::max(1, int(std::ceil(len / MAX_W)));
        float part = len / n;
        for (int i = 0; i < n; i++) {
            float o = -len / 2 + part * (i + 0.5f);
            add({1011, x + dx * reach / 2 + (dy ? o : 0), y + dy * reach / 2 + (dx ? o : 0),
                 rot, part / 30, reach / 30, slot, slot, z, zo, ""});
        }
    }

    // Puts every block into the group it fits into.
    std::vector<Group> group() {
        std::vector<Group> groups(1);
        std::unordered_map<std::string, size_t> special;
        auto phase = [](float v) { float p = v - std::floor(v / C) * C; return p > C - 1.6f ? p - C : p; };
        for (size_t i = 0; i < in.objects.size(); i++) {
            auto& o = in.objects[i];
            if (o.kind == Kind::Other || o.kind == Kind::Decor || o.kind == Kind::Filler) continue;
            if (o.kind != Kind::Solid && o.kind != Kind::Slope) { busy.push_back(&o); continue; }
            if (o.warped) { paint(i, Edge, Shade, 5, 1); busy.push_back(&o); continue; }
            Group g;
            g.carry = o.groups;
            float quarter = std::round(o.rot / 90);
            float w = o.w, h = o.h;
            if (std::abs(o.rot / 90 - quarter) > .01f) {
                g.angle = o.rot - quarter * 90;
                w = o.ow; h = o.oh;
                if (int(quarter) % 2) std::swap(w, h);
            }
            if (w < .5f || h < .5f) { busy.push_back(&o); continue; }
            // Odd sizes get a grid that is stretched to fit them.
            auto fit = [](float size) {
                float n = std::clamp(std::round(size / C), 1.f, 200.f);
                return std::abs(size - n * C) <= 1.6f ? 1.f : size / (n * C);
            };
            g.kx = fit(w); g.ky = fit(h);
            float ch = std::round(h / g.ky / C);
            auto p = turn({o.x, o.y}, -g.angle);
            float l = p.x / g.kx - std::round(w / g.kx / C) * C / 2, b = p.y / g.ky - ch * C / 2;
            // Slabs are a little thinner than half a block. Their top is what the player stands on.
            if (g.ky == 1 && std::abs(h - ch * C) > .1f) b = p.y + h / 2 - ch * C;
            g.ox = phase(l); g.oy = phase(b);
            size_t at = groups.size();
            if (g.plain()) {
                for (size_t n = 0; n < groups.size(); n++) if (groups[n].plain() && std::abs(groups[n].ox - g.ox) <= 1.6f && std::abs(groups[n].oy - g.oy) <= 1.6f && groups[n].layer == 0 && groups[n].carry == g.carry) { at = n; break; }
            } else {
                char id[96];
                std::snprintf(id, sizeof id, "%.1f %.2f %.2f %.0f %.0f ", g.angle, g.kx, g.ky, g.ox * 2, g.oy * 2);
                at = special.try_emplace(id + g.carry, at).first->second;
            }
            if (at == groups.size()) groups.push_back(g);
            groups[at].members.push_back(i);
            out.covered.push_back(i);
        }
        for (size_t n = 0, count = groups.size(); n < count; n++) separate(groups, n);
        std::sort(busy.begin(), busy.end(), [](auto a, auto b) { return a->x < b->x; });
        std::sort(out.covered.begin(), out.covered.end());
        return groups;
    }

    // Where a member lies on the grid of its group: left, bottom, width, height in cells, and the corner with the right angle.
    struct Spot { int l, b, w, h, sx, sy; };
    Spot spot(LayoutObject const& o) const {
        auto at = placed(o);
        int w = std::max(1, int(std::round(at.w / C))), h = std::max(1, int(std::round(at.h / C)));
        // Slopes rise to the right, so the right angle is at the bottom right until it is turned.
        int sx = o.flipX ? -1 : 1, sy = o.flipY ? 1 : -1;
        for (int q = ((int(std::round((o.rot - frame_.angle) / 90)) % 4) + 4) % 4; q > 0; q--) { int t = sx; sx = sy; sy = -t; }
        return {int(std::round((at.x - at.w / 2) / C)), int(std::round((at.y + at.h / 2) / C)) - h, w, h, sx, sy};
    }

    // Slopes that cross each other can't share a grid. Whole diagonals move to the next layer together.
    void separate(std::vector<Group>& groups, size_t n) {
        frame_ = groups[n];
        std::unordered_set<int64_t> blocks;
        std::vector<std::pair<size_t, Spot>> slopes;
        for (size_t i : frame_.members) {
            auto s = spot(in.objects[i]);
            if (in.objects[i].kind == Kind::Slope) slopes.push_back({i, s});
            else for (int x = s.l; x < s.l + s.w; x++) for (int y = s.b; y < s.b + s.h; y++) blocks.insert(key(x, y));
        }
        if (slopes.empty()) return;
        std::unordered_map<int64_t, std::vector<size_t>> corner;
        auto ends = [](Spot const& s) { return std::array<int64_t, 2> {key(s.sx > 0 ? s.l : s.l + s.w, s.sy < 0 ? s.b : s.b + s.h), key(s.sx > 0 ? s.l + s.w : s.l, s.sy < 0 ? s.b + s.h : s.b)}; };
        for (size_t i = 0; i < slopes.size(); i++) for (auto k : ends(slopes[i].second)) corner[k].push_back(i);
        std::vector<std::unordered_set<int64_t>> used(1);
        std::vector<std::vector<size_t>> layers(1);
        std::vector<char> seen(slopes.size());
        for (size_t f = 0; f < slopes.size(); f++) {
            if (seen[f]) continue;
            std::vector<size_t> line {f};
            seen[f] = 1;
            for (size_t k = 0; k < line.size(); k++) for (auto e : ends(slopes[line[k]].second)) for (size_t i : corner[e]) if (!seen[i]) { seen[i] = 1; line.push_back(i); }
            auto each = [&](auto&& f) { for (size_t i : line) { auto& s = slopes[i].second; for (int x = s.l; x < s.l + s.w; x++) for (int y = s.b; y < s.b + s.h; y++) f(key(x, y)); } };
            for (size_t layer = 0;; layer++) {
                if (layer == used.size()) { used.emplace_back(); layers.emplace_back(); }
                bool free = true;
                each([&](int64_t k) { if (used[layer].count(k) || (layer == 0 && blocks.count(k))) free = false; });
                if (!free && layer < 40) continue;
                each([&](int64_t k) { used[layer].insert(k); });
                for (size_t i : line) layers[layer].push_back(slopes[i].first);
                break;
            }
        }
        if (layers.size() < 2) return;
        std::erase_if(groups[n].members, [&](size_t i) { return in.objects[i].kind == Kind::Slope && std::find(layers[0].begin(), layers[0].end(), i) == layers[0].end(); });
        for (size_t l = 1; l < layers.size(); l++) {
            Group g = frame_;
            g.layer = int(l);
            g.members = std::move(layers[l]);
            groups.push_back(std::move(g));
        }
    }

    // Many layouts only have an outline of blocks. What they enclose belongs to the structure.
    void fillHoles() {
        if (cells.empty()) return;
        Box b;
        for (auto [x, y] : cells) { b.l = std::min(b.l, x); b.r = std::max(b.r, x + 1); b.b = std::min(b.b, y); b.t = std::max(b.t, y + 1); }
        int w = b.r - b.l + 2, h = b.t - b.b + 2, x0 = b.l - 1, y0 = b.b - 1;
        if (int64_t(w) * h > 6000000) return;
        std::vector<char> seen(size_t(w) * h);
        auto at = [&](int x, int y) -> char& { return seen[size_t(y - y0) * w + (x - x0)]; };
        std::unordered_set<int64_t> occupied;
        for (auto o : busy) { auto p = toGrid({o->x, o->y}); occupied.insert(key(int(std::floor(p.x / C)), int(std::floor(p.y / C)))); }
        std::vector<std::pair<int, int>> region;
        for (int sy = y0 + h - 1; sy >= y0; sy--) for (int sx = x0; sx < x0 + w; sx++) {
            if (at(sx, sy) || filled(sx, sy)) continue;
            region.assign(1, {sx, sy});
            at(sx, sy) = 1;
            bool outside = false;
            for (size_t i = 0; i < region.size(); i++) {
                auto [x, y] = region[i];
                if (x == x0 || x == x0 + w - 1 || y == y0 + h - 1 || occupied.count(key(x, y))) outside = true;
                for (auto [dx, dy] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                    int a = x + dx, c = y + dy;
                    if (a < x0 || a >= x0 + w || c < y0 || c >= y0 + h || at(a, c) || filled(a, c)) continue;
                    at(a, c) = 1;
                    region.push_back({a, c});
                }
            }
            if (!outside && region.size() < 3000) for (auto [x, y] : region) { solid.insert(key(x, y)); cells.push_back({x, y}); }
        }
    }

    // A long diagonal is only drawn as a row of slopes. The area behind it, up to its ends, belongs to it.
    void fillRamps() {
        std::unordered_map<int64_t, std::vector<size_t>> corner;
        auto side = [](Wedge const& w) { return (w.sx > 0) * 2 + (w.sy > 0); };
        // Both ends of the long side.
        auto ends = [](Wedge const& w) { return std::array<std::pair<int, int>, 2> {{{w.sx > 0 ? w.l : w.r, w.sy < 0 ? w.b : w.t}, {w.sx > 0 ? w.r : w.l, w.sy < 0 ? w.t : w.b}}}; };
        for (size_t i = 0; i < wedges.size(); i++) for (auto [x, y] : ends(wedges[i])) corner[key(x, y)].push_back(i);
        std::unordered_set<int64_t> occupied, added;
        for (auto o : busy) { auto p = toGrid({o->x, o->y}); occupied.insert(key(int(std::floor(p.x / C)), int(std::floor(p.y / C)))); }
        if (air) for (auto q : *air) { auto p = toGrid(q); occupied.insert(key(int(std::floor(p.x / C)), int(std::floor(p.y / C)))); }
        std::vector<char> seen(wedges.size());
        for (size_t s = 0; s < wedges.size(); s++) {
            if (seen[s]) continue;
            std::vector<size_t> chain {s};
            seen[s] = 1;
            Box box;
            for (size_t n = 0; n < chain.size(); n++) {
                auto& w = wedges[chain[n]];
                box.l = std::min(box.l, w.l); box.r = std::max(box.r, w.r); box.b = std::min(box.b, w.b); box.t = std::max(box.t, w.t);
                for (auto [x, y] : ends(w)) for (size_t i : corner[key(x, y)]) if (!seen[i] && side(wedges[i]) == side(w)) { seen[i] = 1; chain.push_back(i); }
            }
            if (chain.size() < 2) continue;
            int sx = wedges[s].sx, sy = wedges[s].sy;
            // Walks from the slope away from the player until something closes the row. False: there is a way through behind it.
            std::unordered_set<int64_t> rows, columns;
            bool ok = true;
            auto walk = [&](int x, int y, int dx, int dy, std::unordered_set<int64_t>& into) {
                for (; x >= box.l && x < box.r && y >= box.b && y < box.t; x += dx, y += dy) {
                    if (underground(y) || solid.count(key(x, y))) return;
                    if (auto w = wedge(x, y)) { if (dx ? w->sx == sx : w->sy == sy) if (side(*w) != side(wedges[s])) ok = false; return; }
                    if (occupied.count(key(x, y))) { ok = false; return; }
                    into.insert(key(x, y));
                }
            };
            for (size_t i : chain) {
                auto& w = wedges[i];
                for (int y = w.b; y < w.t; y++) walk(sx > 0 ? w.r : w.l - 1, y, sx, 0, rows);
                for (int x = w.l; x < w.r; x++) walk(x, sy > 0 ? w.t : w.b - 1, 0, sy, columns);
            }
            if (ok) for (auto k : rows) if (columns.count(k)) added.insert(k);
        }
        for (auto k : added) { solid.insert(k); cells.push_back({int(k >> 32), int(int32_t(uint32_t(k)))}); }
        fillPockets(added, occupied);
    }

    // What is left between two filled diagonals that meet, like the space between the legs of an A.
    // The slopes close it on one side and it has a wall to the left and to the right, so nobody passes through.
    void fillPockets(std::unordered_set<int64_t> const& ramps, std::unordered_set<int64_t> const& occupied) {
        constexpr int WIDEST = 8;       // cells, four blocks
        if (ramps.empty()) return;
        auto sloped = [&](int x, int y) { return ramps.count(key(x, y)) || wedgeAt.count(key(x, y)); };
        for (int up : {1, -1}) {
            std::vector<std::pair<int, int>> order;
            for (auto k : ramps) order.push_back({int(k >> 32), int(int32_t(uint32_t(k)))});
            std::sort(order.begin(), order.end(), [&](auto a, auto b) { return a.second != b.second ? (a.second - b.second) * up > 0 : a.first < b.first; });
            for (auto [x, y] : order) {
                int n = 1;
                while (n <= WIDEST && !filled(x + n, y)) n++;
                if (n < 2 || n > WIDEST || !sloped(x + n, y)) continue;
                bool ok = true;
                for (int i = 1; i < n && ok; i++) ok = filled(x + i, y + up) && !occupied.count(key(x + i, y));
                if (ok) for (int i = 1; i < n; i++) { solid.insert(key(x + i, y)); cells.push_back({x + i, y}); }
            }
        }
    }

    void scan() {
        // Blocks first: a slope that lies inside of them adds nothing.
        auto& members = frame_.members;
        std::stable_partition(members.begin(), members.end(), [&](size_t i) { return in.objects[i].kind == Kind::Solid; });
        for (size_t i : members) {
            auto& o = in.objects[i];
            auto [L, B, w, h, sx, sy] = spot(o);
            if (o.kind == Kind::Slope) {
                int taken = 0;
                for (int x = L; x < L + w; x++) for (int y = B; y < B + h; y++) taken += solid.count(key(x, y)) || wedgeAt.count(key(x, y));
                if (taken) { if (taken < w * h) undrawn.push_back(i); continue; }
                for (int x = L; x < L + w; x++) for (int y = B; y < B + h; y++) wedgeAt[key(x, y)] = wedges.size();
                wedges.push_back({L, B, L + w, B + h, sx, sy});
                continue;
            }
            for (int x = L; x < L + w; x++) for (int y = B; y < B + h; y++) solid.insert(key(x, y));
        }
        for (auto k : solid) cells.push_back({int(k >> 32), int(int32_t(uint32_t(k)))});
        auto order = [](auto a, auto b) { return a.second != b.second ? a.second < b.second : a.first < b.first; };
        fillRamps();
        std::sort(cells.begin(), cells.end(), order);
        fillHoles();
        std::sort(cells.begin(), cells.end(), order);

        // Distance to the open air: textures and light only live near the surface.
        std::vector<std::pair<int, int>> front, next;
        constexpr int D[4][2] {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (auto [x, y] : cells) for (auto& d : D) if (!closed(x, y, d[0], d[1])) {
            if (depth.emplace(key(x, y), 0).second) front.push_back({x, y});
        }
        for (int n = 1; !front.empty(); n++, front.swap(next), next.clear())
            for (auto [x, y] : front) for (auto& d : D) {
                int a = x + d[0], b = y + d[1];
                if (solid.count(key(a, b)) && depth.emplace(key(a, b), n).second) next.push_back({a, b});
            }

        // Connected shapes. Each one gets its own pattern so that neighbours do not look copy-pasted.
        auto part = [&](int x, int y) { return solid.count(key(x, y)) || wedgeAt.count(key(x, y)); };
        auto collect = [&](int x, int y) {
            if (structure.count(key(x, y))) return;
            size_t id = style.size();
            style.push_back(plan.patterns.empty() ? Pattern::Plain : plan.patterns[(id + size_t(rng.next() * 1.5f)) % plan.patterns.size()]);
            bounds.emplace_back();
            std::vector<std::pair<int, int>> todo {{x, y}};
            structure[key(x, y)] = id;
            while (!todo.empty()) {
                auto [a, b] = todo.back();
                todo.pop_back();
                auto& box = bounds[id];
                box.l = std::min(box.l, a); box.r = std::max(box.r, a + 1); box.b = std::min(box.b, b); box.t = std::max(box.t, b + 1);
                for (auto& d : D) if (part(a + d[0], b + d[1]) && structure.emplace(key(a + d[0], b + d[1]), id).second) todo.push_back({a + d[0], b + d[1]});
            }
        };
        for (auto [x, y] : cells) collect(x, y);
        for (auto& w : wedges) { collect(w.l, w.b); w.structure = structure[key(w.l, w.b)]; }
        std::unordered_set<int64_t> used;
        // First everything that lines up with the left and bottom side of its shape, then what is left over.
        for (int pass = 0; pass < 2; pass++) for (auto [x, y] : cells) {
            auto& box = bounds[structure[key(x, y)]];
            if (pass == 0 && ((x - box.l) % 2 || (y - box.b) % 2)) continue;
            bool ok = true;
            int deepest = 0;
            for (int i = 0; i < 4 && ok; i++) {
                auto k = key(x + i % 2, y + i / 2);
                ok = solid.count(k) && !used.count(k);
                if (ok) deepest = std::max(deepest, depth[k]);
            }
            if (!ok) continue;
            bool roomy = true;
            for (int i = -2; i < 4 && roomy; i++) for (int j = -2; j < 4 && roomy; j++) roomy = solid.count(key(x + i, y + j)) > 0;
            for (int i = 0; i < 4; i++) used.insert(key(x + i % 2, y + i / 2));
            tiles.push_back({(x + 1) * C, (y + 1) * C, structure[key(x, y)], deepest < 2, roomy});
        }
        centre();

        for (auto& d : D) {
            auto [nx, ny] = std::pair{d[0], d[1]};
            auto open = [&](int x, int y) { return solid.count(key(x, y)) && !closed(x, y, nx, ny); };
            for (auto [x, y] : cells) {
                int sx = ny ? 1 : 0, sy = nx ? 1 : 0;
                if (!open(x, y) || open(x - sx, y - sy)) continue;
                int n = 1;
                while (open(x + sx * n, y + sy * n)) n++;
                Run r;
                r.nx = nx; r.ny = ny; r.len = n * C;
                r.x = ny ? x * C + r.len / 2 : (x + (nx > 0)) * C;
                r.y = nx ? y * C + r.len / 2 : (y + (ny > 0)) * C;
                // 2 and -2: a slope continues here, upwards or downwards.
                auto end = [&](int ex, int ey) {
                    if (underground(ey)) return 0;
                    if (wedgeAt.count(key(ex + nx, ey + ny))) return 2;
                    if (wedgeAt.count(key(ex, ey))) return -2;
                    return solid.count(key(ex, ey)) ? 1 : -1;
                };
                r.a = end(x - sx, y - sy);
                r.b = end(x + sx * n, y + sy * n);
                r.thick = 0;
                while (r.thick < 7 && part(x + sx * (n / 2) - nx * r.thick, y + sy * (n / 2) - ny * r.thick)) r.thick++;
                r.structure = structure[key(x, y)];
                runs.push_back(r);
            }
        }
        slopes();
        merge();
        if (!main) return;
        // The level's own ground counts as a floor wherever nothing stands on it.
        int end = int(in.length() / C) + 20;
        for (int x = 0; x < end;) {
            if (part(x, 0)) { x++; continue; }
            int n = 0;
            while (x + n < end && !part(x + n, 0)) n++;
            runs.push_back({x * C + n * C / 2, 0, n * C, 0, 1, true});
            x += n;
        }
    }

    // Motifs in a plain rectangle start from its middle, otherwise one side has a gap and the other one has none.
    std::vector<char> whole;                     // per structure: is it a rectangle?
    static bool covers(Pattern p) { return p == Pattern::Ribs || p == Pattern::Facets || p == Pattern::Glass || p == Pattern::Planks || p == Pattern::Strata || p == Pattern::Checker || p == Pattern::Scales || p == Pattern::Stripes || p == Pattern::Tiles || p == Pattern::Bricks || p == Pattern::Rock || p == Pattern::GlassBrick || p == Pattern::Weave; }
    void centre() {
        std::vector<int> count(style.size());
        for (auto [x, y] : cells) count[structure[key(x, y)]]++;
        whole.assign(style.size(), 0);
        for (size_t i = 0; i < style.size(); i++) whole[i] = count[i] == (bounds[i].r - bounds[i].l) * (bounds[i].t - bounds[i].b);
        for (auto& w : wedges) whole[w.structure] = 0;
        auto moved = [&](size_t i) { return whole[i] && !covers(style[i]) && plan.texture == 0; };
        std::erase_if(tiles, [&](Tile const& t) { return moved(t.structure); });
        for (size_t i = 0; i < style.size(); i++) if (moved(i)) {
            auto& b = bounds[i];
            int w = b.r - b.l, h = b.t - b.b, nx = w / 2, ny = h / 2;
            for (int y = 0; y < ny; y++) for (int x = 0; x < nx; x++) {
                bool rim = x == 0 || y == 0 || x == nx - 1 || y == ny - 1;
                tiles.push_back({(b.l + w / 2.f + (x - (nx - 1) / 2.f) * 2) * C, (b.b + h / 2.f + (y - (ny - 1) / 2.f) * 2) * C, i, rim, x > 1 && y > 1 && x < nx - 2 && y < ny - 2});
            }
        }
    }

    // The body as few stretched squares as possible.
    struct Body { int x, y, w, h; };
    std::vector<Body> boxes;
    void merge() {
        std::unordered_set<int64_t> used;
        for (auto [x, y] : cells) {
            if (used.count(key(x, y))) continue;
            auto freeCell = [&](int a, int b) { return solid.count(key(a, b)) && !used.count(key(a, b)); };
            int w = 1, h = 1;
            while (w * C < MAX_W && freeCell(x + w, y)) w++;
            while (h * C < MAX_W) {
                bool ok = true;
                for (int i = 0; i < w && ok; i++) ok = freeCell(x + i, y + h);
                if (!ok) break;
                h++;
            }
            for (int i = 0; i < w; i++) for (int j = 0; j < h; j++) used.insert(key(x + i, y + j));
            boxes.push_back({x, y, w, h});
        }
    }
    void share(Shapes& all) const {
        auto put = [&](std::vector<Point> p) { for (auto& q : p) q = toLevel(q); all.add({std::move(p), index, frame_.carry}); };
        for (auto& b : boxes) put({{b.x * C, b.y * C}, {(b.x + b.w) * C, b.y * C}, {(b.x + b.w) * C, (b.y + b.h) * C}, {b.x * C, (b.y + b.h) * C}});
        for (auto& w : wedges) {
            float x = (w.sx > 0 ? w.r : w.l) * C, y = (w.sy > 0 ? w.t : w.b) * C, x2 = (w.sx > 0 ? w.l : w.r) * C, y2 = (w.sy > 0 ? w.b : w.t) * C;
            put({{x, y}, {x2, y}, {x, y2}});
        }
    }

    bool hidden(float x, float y, bool below = false) const { return shapes && shapes->inside(toLevel({x, y}), index, frame_.carry, below); }

    // Sides that lie inside of another group's shapes disappear, so that everything that overlaps looks like one piece.
    void clip() {
        if (!shapes || shapes->all().empty()) return;
        std::vector<Run> kept;
        for (auto& r : runs) {
            float tx = r.ny ? 1.f : 0.f, ty = r.nx ? 1.f : 0.f, h = r.len / 2;
            Point a {r.x - tx * h, r.y - ty * h}, b {r.x + tx * h, r.y + ty * h};
            Point n = turn({float(r.nx), float(r.ny)}, frame_.angle), la = toLevel(a), lb = toLevel(b);
            auto shift = [&](Point p, float d) { return Point{p.x + n.x * d, p.y + n.y * d}; };
            for (auto [f, t] : shapes->exposed(shift(la, 1.2f), shift(lb, 1.2f), index, frame_.carry)) {
                if ((t - f) * r.len < 1.5f) continue;
                Run k = r;
                k.len = (t - f) * r.len;
                float o = ((f + t) / 2 - .5f) * r.len;
                k.x = r.x + tx * o; k.y = r.y + ty * o;
                // Where the side runs into another shape, its lines go on until they meet the ones over there.
                auto meets = [&](float at, float dir) { return !r.ground && hidden(k.x + tx * (at + dir * 1.5f) - r.nx, k.y + ty * (at + dir * 1.5f) - r.ny); };
                if (f > 0 || meets(-k.len / 2, -1)) { k.a = 1; k.tipA = 0; }
                if (t < 1 || meets(k.len / 2, 1)) { k.b = 1; k.tipB = 0; }
                kept.push_back(k);
            }
        }
        runs = std::move(kept);
        std::vector<Ramp> slanted;
        for (auto& r : ramps) {
            Point a = toLevel({r.x1, r.y1}), b = toLevel({r.x2, r.y2}), out = toLevel({r.x1 + r.nx, r.y1 + r.ny});
            float l = std::hypot(b.x - a.x, b.y - a.y), nx = -(b.y - a.y) / l, ny = (b.x - a.x) / l;
            if (nx * (out.x - a.x) + ny * (out.y - a.y) < 0) { nx = -nx; ny = -ny; }
            for (auto [f, t] : shapes->exposed({a.x + nx * 1.2f, a.y + ny * 1.2f}, {b.x + nx * 1.2f, b.y + ny * 1.2f}, index, frame_.carry)) {
                if ((t - f) * l < 1.5f) continue;
                Ramp k = r;
                k.x1 = r.x1 + (r.x2 - r.x1) * f; k.y1 = r.y1 + (r.y2 - r.y1) * f;
                k.x2 = r.x1 + (r.x2 - r.x1) * t; k.y2 = r.y1 + (r.y2 - r.y1) * t;
                // A tip that touches another shape is no tip any more.
                k.cut1 = r.cut1 || f > 0 || hidden(r.x1 + r.sx * .5f, r.y1 + r.sy * 1.5f); k.cut2 = r.cut2 || t < 1 || hidden(r.x2 + r.sx * 1.5f, r.y2 + r.sy * .5f);
                slanted.push_back(k);
            }
        }
        ramps = std::move(slanted);
        std::erase_if(tiles, [&](Tile const& t) { return hidden(t.x, t.y, true); });
    }

    // Does a slope end in a sharp tip? Returns how far a line of width 1 along its sides has to stay away from the tip,
    // measured on the straight side. second: the tip at the vertical side instead of the horizontal one.
    float tip(Wedge const& w, bool second) const {
        int x = second ? (w.sx > 0 ? w.r - 1 : w.l) : (w.sx > 0 ? w.l : w.r - 1), y = second ? (w.sy < 0 ? w.t - 1 : w.b) : (w.sy < 0 ? w.b : w.t - 1);
        int nx = second ? w.sx : 0, ny = second ? 0 : w.sy;                 // across the straight side
        int ox = second ? 0 : -w.sx, oy = second ? -w.sy : 0;               // past the tip
        if (filled(x + ox, y + oy) || filled(x + ox + nx, y + oy + ny)) return 0;
        float run = float(second ? w.t - w.b : w.r - w.l), rise = float(second ? w.r - w.l : w.t - w.b), l = std::hypot(run, rise);
        if (!closed(x, y, nx, ny)) return run / rise + l / rise;
        // Two slopes back to back form the tip together.
        auto o = wedge(x + nx, y + ny);
        if (o && (second ? o->sy == w.sy && o->sx == -w.sx && (w.sy < 0 ? o->t == w.t : o->b == w.b) : o->sx == w.sx && o->sy == -w.sy && (w.sx > 0 ? o->l == w.l : o->r == w.r))) return l / rise;
        return 0;
    }

    // Free straight sides of slopes become normal runs, the long sides are joined to ramps.
    void slopes() {
        std::unordered_map<int64_t, size_t> foot;
        std::vector<Ramp> all;
        for (auto& w : wedges) {
            auto side = [&](int nx, int ny) {
                int n = ny ? w.r - w.l : w.t - w.b;
                for (int i = 0; i < n;) {
                    auto free = [&](int k) { return k < n && !closed(ny ? w.l + k : (nx > 0 ? w.r - 1 : w.l), nx ? w.b + k : (ny > 0 ? w.t - 1 : w.b), nx, ny); };
                    if (!free(i)) { i++; continue; }
                    int m = 1;
                    while (free(i + m)) m++;
                    Run r;
                    r.nx = nx; r.ny = ny; r.len = m * C; r.a = r.b = 0; r.structure = w.structure;
                    r.x = ny ? (w.l + i) * C + r.len / 2 : (nx > 0 ? w.r : w.l) * C;
                    r.y = nx ? (w.b + i) * C + r.len / 2 : (ny > 0 ? w.t : w.b) * C;
                    if (float t = tip(w, nx != 0); t > 0) {
                        bool low = ny ? w.sx > 0 : w.sy > 0;     // the tip is at the lower end of this side
                        if (low && i == 0) r.tipA = t;
                        if (!low && i + m == n) r.tipB = t;
                    }
                    runs.push_back(r);
                    i += m;
                }
            };
            side(w.sx, 0);
            side(0, w.sy);
            Ramp r;
            r.sx = w.sx; r.sy = w.sy; r.structure = w.structure;
            r.x1 = (w.sx > 0 ? w.l : w.r) * C; r.y1 = (w.sy < 0 ? w.b : w.t) * C;
            r.x2 = (w.sx > 0 ? w.r : w.l) * C; r.y2 = (w.sy < 0 ? w.t : w.b) * C;
            float dx = r.x2 - r.x1, dy = r.y2 - r.y1, l = std::hypot(dx, dy);
            r.nx = -w.sx * std::abs(dy) / l; r.ny = -w.sy * std::abs(dx) / l;
            r.tip1 = tip(w, false); r.tip2 = tip(w, true);
            foot[key(int(r.x1 / C), int(r.y1 / C)) * 4 + (r.sx > 0) * 2 + (r.sy > 0)] = all.size();
            all.push_back(r);
        }
        std::vector<char> joined(all.size());
        auto follow = [&](Ramp const& r) -> int {
            auto it = foot.find(key(int(std::round(r.x2 / C)), int(std::round(r.y2 / C))) * 4 + (r.sx > 0) * 2 + (r.sy > 0));
            return it == foot.end() || std::abs(all[it->second].nx - r.nx) > .01f ? -1 : int(it->second);
        };
        for (auto& r : all) if (int n = follow(r); n >= 0) joined[n] = 1;
        for (size_t i = 0; i < all.size(); i++) {
            if (joined[i]) continue;
            Ramp r = all[i];
            for (int n = follow(r), guard = 0; n >= 0 && guard < 500; n = follow(r), guard++) { r.x2 = all[n].x2; r.y2 = all[n].y2; r.tip2 = all[n].tip2; }
            ramps.push_back(r);
        }
    }

    // The lines of an outline, from outside to inside.
    struct Line { float inset, width; int slot, zo; };
    std::array<Line, 2> outline(float w) const {
        if (plan.edge == 3) return {{{0, w * 1.4f, Frame, 8}, {w * 1.4f, w * .5f, Shade, 7}}};
        if (plan.edge == 4) return {{{0, w * .9f, Frame, 8}, {w * .9f, w, Edge, 7}}};
        if (plan.edge == 6) return {{{0, w, Frame, 8}, {w, w * .45f, Edge, 7}}};
        return {{{0, w, Edge, 8}, {w, w * .8f, Frame, 7}}};
    }
    bool innerLine() const { return plan.edge == 1 || plan.edge == 2; }
    bool capped() const { return plan.cap != Cap::None && plan.cap != Cap::Neon; }

    Pen pen() {
        Pen p;
        p.add = [this](Out o) { add(std::move(o)); };
        p.floor = [this](float x) { return horizon(x); };
        p.ceiling = [this](float x) { return ceilingLevel(x); };
        p.solid = [this](float x, float y) { return shapes && shapes->inside(toLevel({x, y}), -1, frame_.carry); };
        p.part = [this](float x) {
            Palette const* at = nullptr;
            for (auto& s : starts) if (!at || s.x <= x) at = s.colors;
            for (size_t i = 0; i < plan.sections.size(); i++) if (&plan.sections[i].colors == at) return int(i);
            return 0;
        };
        p.length = in.length() + BEYOND;
        p.rng = Rng{uint64_t(rng.next() * 1e6f)};
        return p;
    }

    float halo() const { return std::clamp(plan.halo, 4.f, 40.f); }
    // Composed styles have one light from above: what looks down or to the side throws a shadow instead of glowing.
    bool shadows() const { return plan.craft != Craft::None && plan.craft != Craft::Flat && !plan.depth; }
    int aura(float ny) const { return shadows() && ny <= .3f ? Frame : Glow; }
    // Not along slopes: in a narrow zigzag the frame reads as a second outline that belongs to nothing.
    std::vector<char> sloped;       // which structures have slopes
    bool deepened(size_t structure) const { return plan.extrude > 0 && frame_.angle == 0 && !(structure < sloped.size() && sloped[structure]); }
    float contourInset(float w) const { return plan.contour == Contour::Bricks ? w + 8 : plan.contour == Contour::Zigzag ? w + 1.5f : w + 6; }
    float contourWidth() const { return plan.contour == Contour::Bricks ? 7.f : plan.contour == Contour::Zigzag ? 6.f : 1.3f; }
    // Designs that fill the rim themselves leave no room for a second line.
    bool lined(size_t i) const { return plan.contour != Contour::None && (plan.contour == Contour::Thorns || style[i] == Pattern::Plain || style[i] == Pattern::Marks || style[i] == Pattern::Holes); }
    // The second line inside of a side. (x,y) is its start, (ux,uy) the direction, (nx,ny) points outwards.
    void contour(float x, float y, float ux, float uy, float nx, float ny, float lo, float hi) {
        float l = hi - lo, h = contourWidth(), rot = -std::atan2(uy, ux) * 180 / 3.14159265f;
        if (plan.contour == Contour::None || l < (plan.build == Build::None ? 10 : 16)) return;
        auto pieces = [&](float length, auto&& f) {
            int n = std::max(1, int(l / length + .5f));
            for (int i = 0; i < n; i++) { float a = lo + l / n * (i + .5f); f(x + ux * a, y + uy * a, l / n, i); }
        };
        switch (plan.contour) {
            case Contour::Wire: pieces(MAX_W, [&](float px, float py, float w, int) { int slot = plan.build == Build::None ? Shade : Main; add({916, px - nx * h / 2, py - ny * h / 2, rot, w / 15, h / 15, slot, slot, 5, 6, ""}); }); break;
            case Contour::Dashes: pieces(24, [&](float px, float py, float w, int i) { add({916, px - nx * h, py - ny * h, rot, w * (i % 2 ? .25f : .7f) / 15, h * 1.6f / 15, i % 2 ? Accent : Shade, Shade, 5, 6, ""}); }); break;
            case Contour::Bricks: pieces(19, [&](float px, float py, float w, int i) {
                add({916, px - nx * h / 2, py - ny * h / 2, rot, (w - 2.4f) / 15, h / 15, i % 2 ? Accent : Texture, Accent, 5, 6, ""});
            }); break;
            case Contour::Zigzag: pieces(9, [&](float px, float py, float w, int) {
                add({3034, px - nx * h / 2, py - ny * h / 2, std::atan2(-nx, -ny) * 180 / 3.14159265f, w / 30, h / 30, Accent, Accent, 5, 6, ""});
            }); break;
            case Contour::Thorns: {
                // Small teeth on the outside, never on top: there the player runs.
                if (ny > .3f) break;
                float out = contourInset(std::clamp(plan.edgeWidth, 1.f, 6.f)) + 2.6f;
                pieces(13, [&](float px, float py, float, int i) { float k = i % 3 == 1 ? .26f : .17f;
                    add({3034, px + nx * (out + k * 6), py + ny * (out + k * 6), std::atan2(nx, ny) * 180 / 3.14159265f, k, k * 1.25f, Edge, Edge, 1, 2, ""}); });
                break;
            }
            default: break;
        }
    }

    // The matching slope piece of the pattern, if there is one in this proportion.
    void slopeTile(Wedge const& g) {
        auto pattern = style[g.structure];
        int square = pattern == Pattern::Bricks ? 888 : pattern == Pattern::Panel ? 826 : pattern == Pattern::Crust ? 762 : pattern == Pattern::Chain || pattern == Pattern::Lattice ? 707 : pattern == Pattern::Circuit ? 703 : pattern == Pattern::Mesh ? 705 : 0;
        float w = (g.r - g.l) * C, h = (g.t - g.b) * C, x = (g.l + g.r) * C / 2, y = (g.b + g.t) * C / 2;
        int main = pattern == Pattern::Bricks ? Texture : CapTop;
        if (!square || std::min(w, h) < 15) return;
        // Made for a right angle at the bottom right. Turned upside down is half a turn and a mirror.
        bool flip = (g.sx < 0) != (g.sy > 0);
        float turn = g.sy > 0 ? 180.f : 0.f, k = w / h;
        if (k > .7f && k < 1.5f) add({square, x, y, turn, (flip ? -1 : 1) * w / 30, h / 30, main, Accent, 5, 4, ""});
        else if (k >= 1.5f && k < 3) add({square + 1, x, y, turn, (flip ? -1 : 1) * w / 60, h / 30, main, Accent, 5, 4, ""});
        else if (k > .33f && k <= .7f) add({square + 1, x, y, g.sx > 0 ? 270.f : 90.f, ((g.sx > 0) != (g.sy > 0) ? -1 : 1) * h / 60, w / 30, main, Accent, 5, 4, ""});
    }

    void drawSlopes(float w) {
        for (auto& g : wedges) {
            // 693 is a filled triangle with its right angle at the bottom right.
            float rot = g.sy < 0 ? (g.sx > 0 ? 0.f : 90.f) : (g.sx < 0 ? 180.f : 270.f);
            float gw = (g.r - g.l) * C / 30, gh = (g.t - g.b) * C / 30;
            bool turned = rot == 90 || rot == 270;
            add({693, (g.l + g.r) * C / 2, (g.b + g.t) * C / 2, rot, turned ? gh : gw, turned ? gw : gh, Fill, Fill, 5, 1, ""});
            if (plan.kit == Kit::None) slopeTile(g);
            if (plan.craft != Craft::None) {
                // Only where at least one of its straight sides is free, otherwise it is part of something larger.
                float cx = (g.sx > 0 ? g.r : g.l) * C, cy = (g.sy < 0 ? g.b : g.t) * C, ox = (g.sx > 0 ? g.l : g.r) * C, oy = (g.sy < 0 ? g.t : g.b) * C, dx = g.sx > 0 ? 5.f : -5.f, dy = g.sy < 0 ? -5.f : 5.f;
                auto taken = [&](float x, float y) { return filled(int(std::floor(x / C)), int(std::floor(y / C))); };
                if (!taken(cx + dx, (cy + oy) / 2) || !taken((cx + ox) / 2, cy + dy)) { auto p = pen(); drawCraftWedge(p, plan.craft, {ox, cy}, {cx, oy}, {cx, cy}); }
            }
        }
        for (auto& r : ramps) {
            float dx = r.x2 - r.x1, dy = r.y2 - r.y1, l = std::hypot(dx, dy), ux = dx / l, uy = dy / l;
            auto pattern = style[r.structure];
            auto range = [&](float inset, float width) {
                // Joins the lines of the flat sides next to it at half the angle.
                float d = inset + width / 2, lo = -inset * .41f, hi = l - inset * .41f;
                // Ends at the ground and at sharp tips have no line to join, they stop inside of the shape.
                auto beside = [&](float x, float y) { return filled(int(std::floor((x + r.sx * 7) / C)), int(std::floor((y + r.sy * 7) / C))); };
                if (r.sy < 0 && underground(int(std::floor((r.y1 - 7) / C)))) lo = d * r.ny / uy;
                else if (!beside(r.x1, r.y1)) lo = inset * 2.4f;
                if (!beside(r.x2, r.y2)) hi = l - inset * 2.4f;
                // Sharp tips are drawn as small triangles, the lines start behind them.
                if (r.tip1 > 0) lo = (inset + width) * r.tip1 * l / std::abs(dx) - width * std::abs(dy / dx);
                if (r.tip2 > 0) hi = l - (inset + width) * r.tip2 * l / std::abs(dy) + width * std::abs(dx / dy);
                if (r.cut1) lo = 0;
                if (r.cut2) hi = l;
                return std::pair{lo, hi};
            };
            auto line = [&](float inset, float width, int slot, int zo) {
                auto [lo, hi] = range(inset, width);
                float d = inset + width / 2;
                if (hi - lo < 8) return;
                float px = r.x1 - r.nx * d, py = r.y1 - r.ny * d;
                int n = std::max(1, int(std::ceil((hi - lo) / MAX_W)));
                for (int i = 0; i < n; i++) {
                    float p = lo + (hi - lo) * i / n, q = lo + (hi - lo) * (i + 1) / n;
                    beam(px + ux * p, py + uy * p, px + ux * q, py + uy * q, width, slot, 5, zo);
                }
            };
            auto lines = outline(w);
            bool top = r.ny > .3f && capped();
            if (top) line(0, 1.4f, Edge, 10); else for (auto& q : lines) line(q.inset, q.width, q.slot, q.zo);
            if (plan.edge == 6 && l > 40) line(w * 1.45f, 9, Texture, 6);
            auto point = [&](float x, float y, float along, bool second, float reach, int slot, int zo) {
                float a = std::min(reach * along, .9f * std::abs(second ? dy : dx)), b = a * std::abs(second ? dx / dy : dy / dx);
                float pw = second ? b : a, ph = second ? a : b;
                float cx = second ? x - r.sx * pw / 2 : x + r.sx * pw / 2, cy = second ? y + r.sy * ph / 2 : y - r.sy * ph / 2;
                float rot = r.sy < 0 ? (r.sx > 0 ? 0.f : 90.f) : (r.sx < 0 ? 180.f : 270.f);
                bool turned = rot == 90 || rot == 270;
                add({693, cx, cy, rot, (turned ? ph : pw) / 30, (turned ? pw : ph) / 30, slot, slot, 5, zo, ""});
            };
            if (r.tip1 > 0 && !r.cut1) { point(r.x1, r.y1, r.tip1, false, w, lines[0].slot, 8); point(r.x1, r.y1, r.tip1, false, w * 1.8f, lines[1].slot, 7); }
            if (r.tip2 > 0 && !r.cut2) { point(r.x2, r.y2, r.tip2, true, w, lines[0].slot, 8); point(r.x2, r.y2, r.tip2, true, w * 1.8f, lines[1].slot, 7); }
            // A studded belt along the slope with beams below it.
            if (plan.kit != Kit::None && !isReplica(plan.kit) && l > 30) {
                auto [lo, hi] = range(5, 3);
                lo += 2; hi -= 2;
                int n = std::max(1, int((hi - lo) / 12));
                float px = r.x1 - r.nx * 6, py = r.y1 - r.ny * 6;
                for (int i = 0; i < n; i++) { float o = lo + (hi - lo) * (i + .5f) / n; beam(px + ux * (o - 3.7f), py + uy * (o - 3.7f), px + ux * (o + 3.7f), py + uy * (o + 3.7f), 3, Detail, 5, 7); }
                if (l > 60) { line(10, 1.1f, CapTop, 7); line(14, .9f, Main, 7); }
            }
            if (plan.kit == Kit::Tartarus && pen().part((r.x1 + r.x2) / 2) % 3 == 2) line(3, 6, Main, 7);
            if (pattern == Pattern::Chain && plan.kit == Kit::None && l > 40) line(13, 4, Accent, 6);
            bool truss = pattern == Pattern::Truss;
            if (l > 60 && !top && (truss || innerLine() || pattern == Pattern::Nodes)) line(truss ? 15.f : plan.edge == 2 ? 9.f : 8.f, std::max(1.f, w * .45f), Edge, 6);
            if (l > 75 && !top && lined(r.structure)) {
                auto [lo, hi] = range(contourInset(w), contourWidth());
                contour(r.x1 - r.nx * contourInset(w), r.y1 - r.ny * contourInset(w), ux, uy, r.nx, r.ny, lo + 3, hi - 3);
            }
            auto glow = [&](float reach, float nx, float ny, int slot, int z, int zo) {
                float lo = 0, hi = l;
                // The shade inside must not reach out on the other side of a sharp corner.
                if (z == 5 && shapes) for (;; reach *= .6f) {
                    auto outside = [&](float o) { return !shapes->inside(toLevel({r.x1 + ux * o + nx * reach * .85f, r.y1 + uy * o + ny * reach * .85f}), -1, frame_.carry); };
                    lo = 0; hi = l;
                    while (lo < hi && outside(lo + .5f)) lo += 2;
                    while (hi > lo && outside(hi - .5f)) hi -= 2;
                    if (hi - lo > l * .5f || reach < 5) break;
                }
                if (hi - lo < 4) return;
                int n = std::max(1, int(std::ceil((hi - lo) / MAX_W)));
                for (int i = 0; i < n; i++) {
                    float o = lo + (hi - lo) * (i + .5f) / n;
                    add({1011, r.x1 + ux * o + nx * reach / 2, r.y1 + uy * o + ny * reach / 2, std::atan2(nx, ny) * 180 / 3.14159265f, (hi - lo) / n / 30, reach / 30, slot, slot, z, zo, ""});
                }
            };
            if (plan.edge != 6 && plan.build == Build::None) glow(16, -r.nx, -r.ny, r.ny > 0 ? Shade : Frame, 5, 3);
            if (plan.glow > 0) {
                float reach_ = r.ny > 0 ? halo() * .8f : halo() / 2;
                glow(reach_, r.nx, r.ny, aura(r.ny), -1, 2);
                if (shadows()) for (bool end : {false, true}) {
                    float x = end ? r.x2 : r.x1, y = end ? r.y2 : r.y1; bool right = ((x - (r.x1 + r.x2) / 2) * r.ny - (y - (r.y1 + r.y2) / 2) * r.nx) > 0;
                    float px = x + (right ? r.ny : -r.ny) * 4 + r.nx * 4, py = y + (right ? -r.nx : r.nx) * 4 + r.ny * 4;
                    if (!filled(int(std::floor(px / C)), int(std::floor(py / C))) && !hidden(px, py)) bend(x, y, r.nx, r.ny, right, std::min(reach_, 20.f), reach_, aura(r.ny), -1, 2);
                }
            }
            if (plan.build != Build::None) { auto p = pen(); drawBuildSide(p, plan.build, {(r.x1 + r.x2) / 2, (r.y1 + r.y2) / 2, r.ny, -r.nx, l - 8, 16}, true, false, false, w, plan.thrift); }
            if (plan.craft != Craft::None && l > 20) { auto p = pen(); drawCraftEdge(p, plan.craft, {(r.x1 + r.x2) / 2, (r.y1 + r.y2) / 2, r.ny, -r.nx, l - 8, 16}, capped(), plan.thrift); }
            // Material on top of it. The slope is as thick as it is high, less towards its foot.
            if (std::abs(r.ny) > .3f && plan.cap != Cap::None && l > 20) {
                bool turn = r.x2 < r.x1 == r.ny > 0;
                Surface s {(r.x1 + r.x2) / 2, (r.y1 + r.y2) / 2, turn ? -ux : ux, turn ? -uy : uy, l - (r.tip1 > 0 || r.tip2 > 0 ? 10.f : 1.f), 16};
                auto p = pen();
                if (r.ny > 0) drawCap(p, plan, s); else drawTrim(p, plan, s);
            }
        }
    }

    // The same at the end of a slope: (nx,ny) points away from it, right is the end that lies to the right when looking that way.
    void bend(float x, float y, float nx, float ny, bool right, float wide, float reach, int slot, int z, int zo) {
        float tx = right ? ny : -ny, ty = right ? -nx : nx, rot = std::atan2(nx, ny) * 180 / 3.14159265f + (right ? 90 : 0);
        x += tx * .4f; y += ty * .4f;     // additive light would double where they touch
        add({1012, x + tx * wide / 2 + nx * reach / 2, y + ty * wide / 2 + ny * reach / 2, rot, (right ? reach : wide) / 30, (right ? wide : reach) / 30, slot, slot, z, zo, ""});
    }
    // Shadows of two sides that face each other meet in the middle instead of adding up.
    float dim(Run const& r) const {
        float h = r.ny > 0 ? halo() : halo() / 2;
        if (!shadows() || r.ny > 0) return h;
        float n = space(r.x + r.nx * 1.f, r.y + r.ny * 1.f, r.nx, r.ny);
        return n > 0 ? std::min(h, n / 2) : h;
    }
    // Round gradient piece, strongest at (x,y) and fading out diagonally towards (dx,dy).
    void corner(float x, float y, int dx, int dy, float rx, float ry, int slot, int z, int zo) {
        float rot = dy > 0 ? (dx > 0 ? 90.f : 0.f) : (dx > 0 ? 180.f : 270.f);
        bool turned = rot == 90 || rot == 270;
        add({1012, x + dx * rx / 2, y + dy * ry / 2, rot, (turned ? ry : rx) / 30, (turned ? rx : ry) / 30, slot, slot, z, zo, ""});
    }
    // Closes the gaps that the straight gradients leave at outer and inner corners.
    void corners() {
        std::unordered_set<int64_t> seen;
        for (auto [cx, cy] : cells) for (int i = 0; i < 4; i++) {
            int x = cx + i % 2, y = cy + i / 2;
            if (!seen.insert(key(x, y)).second) continue;
            if (wedgeAt.count(key(x, y)) || wedgeAt.count(key(x - 1, y)) || wedgeAt.count(key(x, y - 1)) || wedgeAt.count(key(x - 1, y - 1))) continue;
            int n = 0, sx = 0, sy = 0;
            if (hidden(x * C, y * C) || hidden(x * C + 1.5f, y * C + 1.5f) || hidden(x * C - 1.5f, y * C - 1.5f) || hidden(x * C + 1.5f, y * C - 1.5f) || hidden(x * C - 1.5f, y * C + 1.5f)) continue;
            for (int dx : {-1, 1}) for (int dy : {-1, 1})
                if (isSolid(x + (dx < 0 ? -1 : 0), y + (dy < 0 ? -1 : 0))) { n++; sx += dx; sy += dy; }
            if (n == 1 && plan.glow > 0) shadows() ? corner(x * C, y * C, -sx, -sy, halo() / 2, sy < 0 ? halo() : halo() / 2, aura(-sy), -1, 2) : corner(x * C, y * C, -sx, -sy, halo() * .6f, sy < 0 ? halo() * .9f : halo() * .6f, aura(-sy), -1, 2);
            // Three solid quarters: the sum points away from the open one.
            if (n == 3 && solid.count(key(x + (sx < 0 ? -1 : 0), y + (sy < 0 ? -1 : 0))))
                if (plan.build == Build::None) corner(x * C, y * C, sx, sy, 22, sy < 0 ? 45.f : 22.f, Shade, 5, 3);
        }
    }

    static constexpr int TEXTURES[] {0, 1861, 1865, 1869, 1878, 1874, 1882, 2808};     // four pictures each
    void blocks() {
        sloped.assign(style.size(), 0);
        for (auto& g : wedges) sloped[g.structure] = 1;
        for (auto& b : boxes) {
            Out o {916, (b.x + b.w / 2.f) * C, (b.y + b.h / 2.f) * C, 0, b.w * C / 15, b.h * C / 15, Fill, Fill, 5, 1, ""};
            bodies.push_back(o);
            add(std::move(o));
            if (deepened(structure[key(b.x, b.y)]) && plan.solidSide) for (float e = 1.5f; e <= plan.extrude; e += 1.5f) rect((b.x + b.w / 2.f) * C + e, (b.y + b.h / 2.f) * C + e, b.w * C, b.h * C, Main, -1, 5);
        }
        if (plan.texture > 0) {
            for (auto& t : tiles) {
                int id = TEXTURES[plan.texture] + int(rng.next() * 3.99f);
                add({id, t.x, t.y, 0, 1, 1, Texture, Texture, 5, 2, ""});
            }
        }
        float w = std::clamp(plan.edgeWidth, 1.f, 6.f);
        drawSlopes(w);
        std::vector<int> slim(style.size(), 99);     // thinnest side of every structure
        for (auto& r : runs) if (!r.ground) slim[r.structure] = std::min(slim[r.structure], r.thick);
        bool hasInside = std::any_of(plan.modules.begin(), plan.modules.end(), [](auto& m) { return m.anchor == Anchor::Inside; });
        for (auto& r : runs) {
            if (r.ground) continue;
            auto pattern = style[r.structure];
            // Light falls in from the top, the other sides only catch a little.
            float reach = std::min(r.thick * C, r.ny > 0 ? 45.f : 24.f);
            if (plan.build != Build::None) {}     // flat, the creator adds the light
            else if (r.ny >= 0) fade(r.x, r.y, r.len, r.ny > 0 ? reach : reach * .6f, -r.nx, -r.ny, Shade, 5, 3);
            else fade(r.x, r.y, r.len, reach * .8f, -r.nx, -r.ny, plan.kit == Kit::None && plan.edge != 6 ? Frame : Shade, 5, 3);
            if (plan.glow > 0) fade(r.x, r.y, r.len, dim(r), r.nx, r.ny, aura(r.ny), -1, 2);

            // The gradients end at right angles. Where nothing joins them, a rounded piece takes away the hard edge.
            if (plan.glow > 0) for (int side : {-1, 1}) {
                float ex = r.x + (r.ny ? side * r.len / 2 : 0), ey = r.y + (r.nx ? side * r.len / 2 : 0);
                int cx = int(std::round(ex / C)), cy = int(std::round(ey / C));
                bool drawn = std::abs(ex - cx * C) < 1 && std::abs(ey - cy * C) < 1 && !(wedgeAt.count(key(cx, cy)) || wedgeAt.count(key(cx - 1, cy)) || wedgeAt.count(key(cx, cy - 1)) || wedgeAt.count(key(cx - 1, cy - 1)));
                float px = ex + (r.ny ? side * 4.f : r.nx * 4.f), py = ey + (r.nx ? side * 4.f : r.ny * 4.f), qx = ex + (r.ny ? side * 4.f : -r.nx * 4.f), qy = ey + (r.nx ? side * 4.f : -r.ny * 4.f);
                auto taken = [&](float x, float y) { return filled(int(std::floor(x / C)), int(std::floor(y / C))) || hidden(x, y); };
                if (drawn || taken(px, py) || taken(qx, qy)) continue;
                float reach = dim(r);
                if (r.ny) corner(ex, ey, side, r.ny, halo() / 2, reach, aura(r.ny), -1, 2); else corner(ex, ey, r.nx, side, reach, halo() / 2, aura(0), -1, 2);
            }

            // A line parallel to the side that follows the outline around corners.
            auto range = [&](float inset, float width) {
                auto ext = [&](int e) { return e == 2 ? inset * .41f : e == -2 ? -inset * .41f : e < 0 ? -inset : e > 0 ? inset + width : 0.f; };
                return std::pair{-r.len / 2 - (r.tipA > 0 ? -(inset + width) * r.tipA : ext(r.a)), r.len / 2 + (r.tipB > 0 ? -(inset + width) * r.tipB : ext(r.b))};
            };
            auto line = [&](float inset, float width, int slot, int zo) {
                auto [lo, hi] = range(inset, width);
                float l = hi - lo;
                if (l < width) return;
                int n = std::max(1, int(std::ceil(l / MAX_W)));
                float d = inset + width / 2;
                for (int i = 0; i < n; i++) {
                    float o = lo + l / n * (i + .5f);
                    rect(r.x - r.nx * d + (r.ny ? o : 0), r.y - r.ny * d + (r.nx ? o : 0), r.ny ? l / n : width, r.ny ? width : l / n, slot, 5, zo);
                }
            };
            bool top = r.ny > 0 && capped();
            if (top) line(0, 1.4f, Edge, 10);
            else for (auto& q : outline(w)) line(q.inset, q.width, q.slot, q.zo);
            if (plan.edge == 6 && r.thick >= 2) line(w * 1.45f, 9, Texture, 6);
            if (r.ny != 0 && plan.cap != Cap::None && r.len >= 8) {
                auto p = pen();
                Surface s {r.x, r.y, float(r.ny), 0, r.len, float(r.thick) * C};
                // At a sharp end the material has to stop before it hangs out below.
                if (plan.craft != Craft::None && r.ny > 0) { float e = std::min(r.len * .35f, 8 * r.tipA), f = std::min(r.len * .35f, 8 * r.tipB); s.x += (e - f) / 2; s.len -= e + f; }
                if (r.ny > 0) drawCap(p, plan, s); else drawTrim(p, plan, s);
            }
            if (float d = contourInset(w); !top && lined(r.structure) && r.thick * C >= (plan.contour == Contour::Thorns ? 15 : 2 * (d + contourWidth()) + 8)) {
                auto [lo, hi] = plan.contour == Contour::Thorns ? std::pair{-r.len / 2 + 5, r.len / 2 - 5} : range(d, contourWidth());
                // Bricks meet at the corners without lying on each other: the upright ones make room.
                float cut = plan.contour == Contour::Wire ? 0 : contourWidth() + 1.5f;
                if (r.nx && plan.contour != Contour::Thorns) { lo += cut; hi -= cut; }
                contour(r.x - r.nx * d, r.y - r.ny * d, r.ny ? 1.f : 0.f, r.nx ? 1.f : 0.f, float(r.nx), float(r.ny), lo, hi);
            }
            if (plan.build != Build::None) { auto p = pen(); drawBuildSide(p, plan.build, {r.x, r.y, r.ny ? float(r.ny) : 0, r.nx ? -float(r.nx) : 0, r.len, float(r.thick) * C}, false, r.ny && (r.ny > 0 ? r.a : r.b) == -1, r.ny && (r.ny > 0 ? r.b : r.a) == -1, w, plan.thrift); }
            if (plan.craft != Craft::None && r.len >= 12) { auto p = pen(); drawCraftEdge(p, plan.craft, {r.x, r.y, r.ny ? float(r.ny) : 0, r.nx ? -float(r.nx) : 0, r.len, float(r.thick) * C}, capped(), plan.thrift); }
            // The open frame behind the block. If it is filled, slanted stripes run across it.
            if (deepened(r.structure) && (r.nx > 0 || r.ny > 0)) {
                float e = plan.extrude, tx = r.ny ? 1.f : 0.f, ty = r.nx ? 1.f : 0.f;
                if (plan.solidSide) for (float o = -r.len / 2 + 6; o < r.len / 2 - 2; o += 12) beam(r.x + tx * o, r.y + ty * o, r.x + tx * o + e, r.y + ty * o + e, 5, Fill, -1, 5);
                rect(r.x + e, r.y + e, r.ny ? r.len + 1.4f : 1.4f, r.nx ? r.len : 1.4f, Accent, -1, 6);
                for (int side : {-1, 1}) {
                    int end = side < 0 ? r.a : r.b;
                    if (end == 1 || (r.nx && side > 0 && end == -1)) continue;     // the upper side draws the corner they share
                    float x = r.x + tx * side * r.len / 2, y = r.y + ty * side * r.len / 2;
                    beam(x, y, x + e, y + e, 1.4f, Accent, -1, 6);
                }
            }
            // Riveted plates on the corners.
            if (plan.edge == 5 && r.ny != 0 && r.len >= 24 && r.thick >= 2) for (int side : {-1, 1}) if ((side < 0 ? r.a : r.b) == -1) {
                float x = r.x + side * (r.len / 2 - 5), y = r.y - r.ny * 5;
                if (top) continue;
                rect(x, y, 10, 10, Edge, 5, 9); rect(x, y, 6.5f, 6.5f, Frame, 5, 10);
                add({1764, x, y, 0, .35f, .35f, Accent, Accent, 5, 11, ""});
            }

            bool truss = pattern == Pattern::Truss && r.thick >= 2;
            float band = truss ? 15.f : plan.edge == 2 ? 9.f : 8.f;
            // The steps behind a slope are too short for a second line.
            bool inner = !top && r.thick * C >= band * 2 + 4 && (!sloped[r.structure] || r.len > 60) && (truss || innerLine() || pattern == Pattern::Nodes);
            if (inner) line(band, std::max(1.f, w * .45f), Edge, 6);
            if (inner && plan.edge == 2 && !truss)
                for (float o = 15; o < r.len - 10; o += 30) {
                    float d = (w + band) / 2, p = o - r.len / 2;
                    rect(r.x - r.nx * d + (r.ny ? p : 0), r.y - r.ny * d + (r.nx ? p : 0), r.ny ? 1.2f : band - w, r.ny ? band - w : 1.2f, Edge, 5, 6);
                }
            // Thick shapes would be empty in the middle, so the outline repeats once more, fainter.
            if (slim[r.structure] >= 5 && !hasInside && plan.build == Build::None && plan.texture == 0 && pattern <= Pattern::Truss) {
                if (plan.kit == Kit::None && !sloped[r.structure]) line(30, 1.2f, Shade, 5);
                if (plan.kit == Kit::None && !sloped[r.structure]) line(33.5f, .8f, Shade, 5);
            }
            if (truss) {
                int n = int((r.len - (r.a == 0 && r.b == 0 ? 4 : 24)) / 13);
                float rot = r.ny > 0 ? 0.f : r.ny < 0 ? 180.f : r.nx > 0 ? 90.f : 270.f;
                for (int i = 0; i < n; i++) {
                    float d = (w * 1.8f + band) / 2, p = (i - (n - 1) / 2.f) * 13;
                    add({1766, r.x - r.nx * d + (r.ny ? p : 0), r.y - r.ny * d + (r.nx ? p : 0), rot + (i % 2 ? 180.f : 0.f),
                         1.05f, .85f, i % 2 ? Shade : Edge, Shade, 5, 5, ""});
                }
            }
        }
        interiors();
        emblems();
        crests();
    }

    // One symmetric design in the middle of a block, the way a creator would build it once and copy it.
    void motif(float x, float y, float s, int kind) {
        auto square = [&](float size, int slot, int zo, float rot = 0) { add({916, x, y, rot, size / 15, size / 15, slot, slot, 7, zo, ""}); };
        switch (kind % 4) {
            case 0:     // squares inside each other
                square(s, Edge, 2); square(s - 3, Fill, 3); square(s * .62f, Shade, 4); square(s * .62f - 3, Fill, 5); square(s * .26f, Accent, 6);
                break;
            case 1:     // a diamond between four small ones
                square(s * .7f, Edge, 2, 45); square(s * .7f - 3, Fill, 3, 45); square(s * .3f, Accent, 4, 45);
                for (int dx : {-1, 1}) for (int dy : {-1, 1}) rect(x + dx * s * .42f, y + dy * s * .42f, s * .13f, s * .13f, Shade, 7, 2);
                break;
            case 2:     // a wheel
                for (auto [d, slot] : {std::pair{1.f, int(Edge)}, {.9f, int(Fill)}, {.6f, int(Shade)}, {.5f, int(Fill)}, {.24f, int(Accent)}}) add({497, x, y, 0, s * d / 50, s * d / 50, slot, slot, 7, int(12 - d * 10), ""});
                for (int i = 0; i < 4; i++) beam(x + (i % 2 ? 0 : (i - 1) * s * .3f), y + (i % 2 ? (i - 2) * s * .3f : 0), x + (i % 2 ? 0 : (i - 1) * s * .46f), y + (i % 2 ? (i - 2) * s * .46f : 0), s * .1f, Edge, 7, 12);
                break;
            default:    // two triangles that look at each other
                for (int d : {-1, 1}) { add({3034, x, y + d * s * .27f, d > 0 ? 180.f : 0.f, s * .8f / 30, s * .44f / 30, Edge, Fill, 7, 2, ""}); add({3034, x, y + d * s * .29f, d > 0 ? 180.f : 0.f, s * .3f / 30, s * .17f / 30, Accent, Accent, 7, 3, ""}); }
                break;
        }
    }
    void crests() {
        for (size_t i = 0; i < bounds.size(); i++) {
            if (style[i] != Pattern::Marks || !whole[i]) continue;
            auto& b = bounds[i];
            float w = (b.r - b.l) * C, h = (b.t - b.b) * C, x = (b.l + b.r) * C / 2, y = (b.b + b.t) * C / 2, m = std::min(w, h);
            if (m < 28 || hidden(x, y)) continue;
            // Low platforms are read from the top, so the design keeps its size and repeats.
            float s = std::min(m >= 60 ? m * .5f : m - 14, 48.f), in = std::clamp(plan.edgeWidth, 1.f, 6.f) + 7, l = std::max(w, h);
            bool wide = w >= h;
            int n = std::max(1, int((l - in * 2) / std::max(90.f, s * 2.6f) + .3f));
            if (n % 2 == 0) n--;
            float step = (l - in * 2 - s) / std::max(1, n - 1);
            step = std::min(step, std::max(90.f, s * 2.6f) * 1.4f);
            for (int k = 0; k < n; k++) {
                float o = (k - (n - 1) / 2.f) * step;
                motif(x + (wide ? o : 0), y + (wide ? 0 : o), s, int(i) % 2);
                if (k == 0 || m < 45) continue;
                float q = o - step / 2;     // a pair of bars between two of them
                for (int d : {-1, 1}) rect(x + (wide ? q : d * s * .22f), y + (wide ? d * s * .22f : q), wide ? step - s - 16 : 1.4f, wide ? 1.4f : step - s - 16, Shade, 7, 1);
            }
        }
    }

    // Small blocks and narrow pillars get a motif of their own, the big patterns do not fit into them.
    void emblems() {
        if (plan.texture > 0 || plan.kit != Kit::None || plan.craft != Craft::None || plan.build != Build::None) return;
        for (size_t i = 0; i < bounds.size(); i++) {
            auto& b = bounds[i];
            int w = b.r - b.l, h = b.t - b.b;
            if (std::min(w, h) < 2 || std::min(w, h) > 3 || (style[i] != Pattern::Plain && style[i] != Pattern::Hatch && style[i] != Pattern::Ribs)) continue;
            bool wide = w > h;
            int n = std::max(1, std::max(w, h) / 4);
            if (std::max(w, h) > 8 && wide) continue;
            for (int k = 0; k < n; k++) {
                float along = (std::max(w, h) * (k + .5f) / n) * C, x = b.l * C + (wide ? along : w * C / 2), y = b.b * C + (wide ? h * C / 2 : along);
                if (!solid.count(key(int(std::floor(x / C - .1f)), int(std::floor(y / C - .1f)))) || hidden(x, y)) continue;
                add({1886, x, y, 0, .5f, .5f, Glow, Glow, 7, 1, ""});
                add({916, x, y, 45, .42f, .42f, Edge, Edge, 7, 2, ""});
                add({916, x, y, 45, .2f, .2f, Frame, Frame, 7, 3, ""});
            }
        }
    }

    // A short line between two points.
    void beam(float x1, float y1, float x2, float y2, float width, int slot, int z, int zo) {
        float dx = x2 - x1, dy = y2 - y1;
        add({916, (x1 + x2) / 2, (y1 + y2) / 2, -std::atan2(dy, dx) * 180 / 3.14159265f, std::hypot(dx, dy) / 15, width / 15, slot, slot, z, zo, ""});
    }

    // The block parts that GD itself brings along, laid so that they connect. Each family has a piece for every
    // number of neighbours, open to the south first; clockwise from there.
    enum Side { North = 1, East = 2, South = 4, West = 8 };
    struct Family { int none, end, bend, straight, tee, cross; };
    static constexpr Family LINKS {916, 241, 238, 237, 239, 240}, CIRCUIT {477, 478, 479, 480, 481, 482};
    static std::pair<int, float> piece(Family const& f, int mask) {
        switch (mask) {
            case 0: return {f.none, 0.f};
            case South: return {f.end, 0.f}; case West: return {f.end, 90.f}; case North: return {f.end, 180.f}; case East: return {f.end, 270.f};
            case East | South: return {f.bend, 0.f}; case South | West: return {f.bend, 90.f}; case West | North: return {f.bend, 180.f}; case North | East: return {f.bend, 270.f};
            case North | South: return {f.straight, 0.f}; case East | West: return {f.straight, 90.f};
            case East | South | West: return {f.tee, 0.f}; case South | West | North: return {f.tee, 90.f}; case West | North | East: return {f.tee, 180.f}; case North | East | South: return {f.tee, 270.f};
            default: return {f.cross, 0.f};
        }
    }
    // A frame piece for the sides that face the air. The pieces are drawn for: top, top left, left and right, all but the bottom, all.
    static std::pair<int, float> frame(int open, int one, int two, int opposite, int three, int all) {
        switch (open) {
            case 0: return {0, 0.f};
            case North: return {one, 0.f}; case East: return {one, 90.f}; case South: return {one, 180.f}; case West: return {one, 270.f};
            case North | West: return {two, 0.f}; case North | East: return {two, 90.f}; case East | South: return {two, 180.f}; case South | West: return {two, 270.f};
            case East | West: return {opposite, 0.f}; case North | South: return {opposite, 90.f};
            case North | East | West: return {three, 0.f}; case North | East | South: return {three, 90.f}; case East | South | West: return {three, 180.f}; case North | South | West: return {three, 270.f};
            default: return {all, 0.f};
        }
    }
    // A rail with its bed: 641 lies along one side, 642 around a corner, 643 around an end, 645 and 647 fill a quarter.
    void rail(float x, float y, int mask, bool dense, int color) {
        auto bed = [&](int id, float rot) { add({id, x, y, rot, 1, 1, CapTop, color, 5, 5, ""}); };
        auto quarter = [&](int i) { bed(dense ? 647 : 645, i * 90.f); };     // 0: north west, then clockwise
        static constexpr int PAIR[] {North | West, North | East, East | South, South | West};
        for (int i = 0; i < 4; i++) if ((mask & PAIR[i]) == PAIR[i]) quarter(i);
        static constexpr int SIDE[] {North, East, South, West};
        int open = 0;
        for (int i = 0; i < 4; i++) open += !(mask & SIDE[i]);
        if (open == 4) bed(644, 0);
        else if (open == 3) bed(643, piece(LINKS, mask).second);
        else if (open == 2 && mask != (North | South) && mask != (East | West)) bed(642, piece(LINKS, mask).second);
        else for (int i = 0; i < 4; i++) if (!(mask & SIDE[i])) bed(641, i * 90.f);
        // The rail itself, with a crossbar in the middle of every block.
        float n = mask & North ? 15.f : 7.5f, e = mask & East ? 15.f : 7.5f, so = mask & South ? 15.f : 7.5f, w = mask & West ? 15.f : 7.5f;
        rect(x + (e - w) / 2, y, e + w, 4, color, 5, 6);
        rect(x, y + (n - so) / 2, 4, n + so, color, 5, 6);
    }

    // Materials also cover what no whole tile fits into: half blocks and the slopes.
    void leftovers() {
        auto p = pen();
        auto faced = [&](size_t structure) { return plan.kit == Kit::None && style[structure] >= Pattern::Moons; };
        auto material = [&](size_t structure) { return plan.texture > 0 || style[structure] == Pattern::Bricks || style[structure] == Pattern::Rock; };
        auto patch = [&](size_t structure, float x, float y, float size) {      // lower left corner
            float px = x + size / 2, py = y + size / 2, k = size / 30 * 1.02f;
            if (hidden(px, py, true)) return;
            if (faced(structure)) { if (size > 10) drawFace(p, style[structure], {px, py, 0, structure}, size / 30); return; }
            int turn = (int(std::floor(px / 7)) + int(std::floor(py / 7)) * 3) & 3;
            if (plan.texture > 0) add({TEXTURES[plan.texture] + turn, px, py, 0, k, k, Texture, Texture, 5, 2, ""});
            if (style[structure] == Pattern::Bricks) add({880, px, py, 0, size / 30, size / 30, Texture, Texture, 5, 2, ""});
            if (style[structure] == Pattern::Rock) add({1461 + turn, px, py, 0, k, k, Texture, Texture, 5, 2, ""});
        };
        std::unordered_set<int64_t> done;
        for (auto& t : tiles) { int x = int(std::round(t.x / C)), y = int(std::round(t.y / C)); for (int i = 0; i < 4; i++) done.insert(key(x - i % 2, y - i / 2)); }
        for (auto [x, y] : cells) if (auto s = structure[key(x, y)]; (material(s) || (faced(s) && covers(style[s]))) && !done.count(key(x, y))) patch(s, x * C, y * C, C);
        // On slopes the pieces get smaller towards the long side.
        for (auto& w : wedges) {
            if (!material(w.structure) && !faced(w.structure)) continue;
            float W = (w.r - w.l) * C, H = (w.t - w.b) * C;
            auto piece = [&](auto&& self, float x, float y, float size) -> void {
                float l = x - w.l * C, b = y - w.b * C;
                float u = w.sx > 0 ? W - l : l + size, v = w.sy > 0 ? H - b : b + size;     // its corner that is furthest from the right angle
                if (u / W + v / H <= 1.01f) patch(w.structure, x, y, size);
                else if (size > 8 && (u - size) / W + (v - size) / H < 1) for (int i : {0, 1}) for (int j : {0, 1}) self(self, x + i * size / 2, y + j * size / 2, size / 2);
            };
            for (int x = w.l; x < w.r; x++) for (int y = w.b; y < w.t; y++) piece(piece, x * C, y * C, C);
        }
    }

    void interiors() {
        std::unordered_map<int64_t, size_t> at;
        auto tileKey = [](float x, float y) { return key(int(std::round(x / C)), int(std::round(y / C))); };
        for (size_t i = 0; i < tiles.size(); i++) at[tileKey(tiles[i].x, tiles[i].y)] = i;
        // Which neighbours a tile has, and which of them continue along the border. A tile that only touches the
        // air with its corner belongs to the border too, otherwise the rail would break there.
        // open: sides that face the air. notch: only that corner does, north west first.
        struct Around { int sides, rim; bool border; int open = 0, notch = 0; };
        auto around = [&](Tile const& t) {
            static constexpr float DX[] {0, 30, 0, -30}, DY[] {30, 0, -30, 0};
            auto full = [&](float x, float y) { return filled(int(std::floor((x - 1) / C)), int(std::floor((y - 1) / C))) && filled(int(std::floor((x + 1) / C)), int(std::floor((y + 1) / C))); };
            auto border = [&](float x, float y) { for (int i = -1; i <= 1; i++) for (int j = -1; j <= 1; j++) if (!full(x + i * 30, y + j * 30)) return true; return false; };
            Around a {0, 0, border(t.x, t.y)};
            for (int i = 0; i < 4; i++) if (!full(t.x + DX[i], t.y + DY[i])) a.open |= 1 << i;
            for (int i = 0; i < 4; i++) { int j = (i + 3) % 4; if (!(a.open >> i & 1) && !(a.open >> j & 1) && !full(t.x + DX[i] + DX[j], t.y + DY[i] + DY[j])) a.notch |= 1 << i; }
            for (int i = 0; i < 4; i++) {
                float x = t.x + DX[i], y = t.y + DY[i];
                if (!at.count(tileKey(x, y))) continue;
                a.sides |= 1 << i;
                if (!border(x, y)) continue;
                if (!a.border) { a.rim |= 1 << i; continue; }
                for (int side : {-1, 1}) {
                    float sx = DY[i] * side, sy = DX[i] * side;
                    if (!full(t.x + sx, t.y + sy) || !full(x + sx, y + sy)) a.rim |= 1 << i;
                }
            }
            return a;
        };
        auto p = pen();
        leftovers();
        if (plan.craft != Craft::None || plan.build != Build::None) {
            // Whole fields instead of tiles: as wide and high as the shape allows.
            std::unordered_set<size_t> used;
            auto open = [&](size_t i) { return around(tiles[i]).open; };
            std::vector<size_t> order(tiles.size());
            for (size_t i = 0; i < order.size(); i++) order[i] = i;
            std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { auto &s = tiles[a], &t = tiles[b]; return std::abs(s.y - t.y) > 1 ? s.y > t.y : s.x < t.x; });
            for (size_t i : order) {
                auto& t = tiles[i];
                if (used.count(i) || hidden(t.x, t.y, true)) continue;
                auto get = [&](int a, int b) { auto it = at.find(tileKey(t.x + a * 30.f, t.y - b * 30.f)); return it == at.end() || used.count(it->second) || tiles[it->second].structure != t.structure || hidden(tiles[it->second].x, tiles[it->second].y, true) ? -1 : int(it->second); };
                int w = 1, h = 1;
                while (w < 9 && get(w, 0) >= 0) w++;
                for (bool ok = true; ok && h < 6;) {
                    for (int a = 0; a < w && ok; a++) ok = get(a, h) >= 0;
                    if (w < 9 && (get(-1, h) >= 0 || get(w, h) >= 0)) ok = false;     // a wider part begins here, it stays in one piece
                    h += ok;
                }
                int sides = 15;
                for (int a = 0; a < w; a++) for (int b = 0; b < h; b++) { size_t j = size_t(get(a, b)); used.insert(j); }
                for (int a = 0; a < w; a++) for (int b = 0; b < h; b++) { int o = open(at[tileKey(t.x + a * 30.f, t.y - b * 30.f)]); if (b == 0 && !(o & 1)) sides &= ~1; if (a == w - 1 && !(o & 2)) sides &= ~2; if (b == h - 1 && !(o & 4)) sides &= ~4; if (a == 0 && !(o & 8)) sides &= ~8; }
                if (plan.build != Build::None) { drawBuildBox(p, plan.build, {t.x + (w - 1) * 15.f, t.y - (h - 1) * 15.f, w * 30.f, h * 30.f, sides}, plan.thrift); continue; }
                drawCraftBox(p, plan.craft, {t.x + (w - 1) * 15.f, t.y - (h - 1) * 15.f, w * 30.f, h * 30.f, sides, sides & 1 && capped() ? 9.f : 0.f}, plan.thrift);
            }
            if (plan.build != Build::None) return;
            // The light lies on the edges and gets lost inside.
            for (auto& r : runs) if (!r.ground) {
                float d = std::min(r.thick * C * .7f, r.ny > 0 ? 54.f : 30.f), rot = r.ny > 0 ? 180.f : r.ny < 0 ? 0.f : r.nx > 0 ? 270.f : 90.f;
                for (int i = 0, n = std::max(1, int(std::ceil(r.len / MAX_W))); i < n; i++) {
                    float o = r.len * ((i + .5f) / n - .5f);
                    add({1011, r.x - r.nx * d / 2 + (r.ny ? o : 0), r.y - r.ny * d / 2 + (r.nx ? o : 0), rot, r.len / n / 30, d / 30, Shade, Shade, 5, 3, ""});
                }
            }
            return;
        }
        if (plan.kit != Kit::None) {
            std::vector<WorkTile> list;
            for (auto& t : tiles) if (!hidden(t.x, t.y, true)) list.push_back({t.x, t.y, around(t).open, t.structure});
            return ownBlocks(plan.kit) ? drawReplica(p, plan.kit, list) : drawWorks(p, plan.kit, list);
        }
        for (auto& t : tiles) {
            if (style[t.structure] >= Pattern::Moons) { if (!hidden(t.x, t.y, true)) drawFace(p, style[t.structure], {t.x, t.y, around(t).open, t.structure}); continue; }
            switch (style[t.structure]) {
                case Pattern::Nodes: {
                    // Glowing joints that follow the shape, connected by a thin wire.
                    if (!t.rim) break;
                    for (auto [dx, dy] : {std::pair{30.f, 0.f}, {0.f, 30.f}}) {
                        auto it = at.find(tileKey(t.x + dx, t.y + dy));
                        if (it != at.end() && tiles[it->second].rim) beam(t.x, t.y, t.x + dx, t.y + dy, 1, Shade, 5, 4);
                    }
                    add({1886, t.x, t.y, 0, .42f, .42f, Glow, Glow, 7, 1, ""});
                    add({1764, t.x, t.y, 0, .32f, .32f, Edge, Edge, 7, 2, ""});
                    break;
                }
                case Pattern::Panels: {
                    // Neighbouring tiles share a motif, so the wall reads as larger fields.
                    auto& box = bounds[t.structure];
                    int field = int(std::abs(t.x - (box.l + box.r) * C / 2) / 60) * 2 + int(std::abs(t.y - (box.b + box.t) * C / 2) / 60) * 3 + int(t.structure) * 5;
                    switch (((field % 5) + 5) % 5) {
                        case 0: add({2975, t.x, t.y, 0, .8f, .8f, Shade, Shade, 7, 1, ""}); add({2975, t.x, t.y, 0, .4f, .4f, Shade, Shade, 7, 1, ""}); break;
                        case 1: add({282, t.x, t.y, 0, .9f, .9f, Shade, Shade, 5, 4, ""}); break;
                        case 2: add({1001, t.x, t.y, 0, 1, 1, Shade, Edge, 5, 4, ""}); break;
                        case 3: add({280, t.x, t.y, 0, .9f, .9f, Shade, Shade, 5, 4, ""}); break;
                        default: add({2975, t.x, t.y, 45, .6f, .6f, Shade, Shade, 7, 1, ""}); add({1764, t.x, t.y, 0, .5f, .5f, Edge, Edge, 7, 2, ""}); break;
                    }
                    break;
                }
                case Pattern::Tiles:
                    add({rng.next() < .12f ? 2974 : 2973, t.x, t.y, 0, .92f, .92f, Shade, Shade, 7, 1, ""});
                    break;
                case Pattern::Marks: break;     // see crests()
                case Pattern::Crest: {
                    // Framed boxes on the corners, a line between them, dim framed squares inside.
                    int open = around(t).open;
                    bool corner = (open & (North | South)) && (open & (East | West));
                    if (!open) { add({658, t.x, t.y, 0, .5f, .5f, Texture, Texture, 5, 5, ""}); break; }
                    if (corner) {
                        rect(t.x, t.y, 30, 30, Edge, 5, 5); rect(t.x, t.y, 27.8f, 27.8f, Fill, 5, 6);
                        add({658, t.x, t.y, 0, .66f, .66f, Accent, Accent, 5, 7, ""});
                        break;
                    }
                    for (int side : {-1, 1}) {
                        if (open & (side > 0 ? North : South)) rect(t.x, t.y - side * 14.4f, 30, 1.2f, Edge, 5, 5), rect(t.x, t.y, 18, 3, Texture, 5, 5);
                        if (open & (side > 0 ? East : West)) rect(t.x - side * 14.4f, t.y, 1.2f, 30, Edge, 5, 5), rect(t.x, t.y, 3, 18, Texture, 5, 5);
                    }
                    break;
                }
                case Pattern::Bricks: add({880, t.x, t.y, 0, 1, 1, Texture, Texture, 5, 2, ""}); break;
                case Pattern::Rock:
                    add({1461 + ((int(std::floor(t.x / 30)) + int(std::floor(t.y / 30)) * 3) & 3), t.x, t.y, 0, 1.01f, 1.01f, Texture, Texture, 5, 2, ""});
                    break;
                case Pattern::Bevel: add({282, t.x, t.y, 0, .94f, .94f, t.rim ? Texture : Shade, Texture, 5, 2, ""}); break;
                case Pattern::Panel: {
                    auto [id, rot] = frame(around(t).open, 807, 809, 811, 813, 815);
                    if (id) add({id, t.x, t.y, rot, 1, 1, CapTop, Accent, 5, 5, ""});
                    else add({(int(std::floor(t.x / 30)) + int(std::floor(t.y / 30)) * 2) % 5 == 0 ? 821 : 823, t.x, t.y, 0, 1, 1, CapDark, Accent, 5, 5, ""});
                    break;
                }
                case Pattern::Crust: {
                    auto a = around(t);
                    auto [id, rot] = frame(a.open, 752, 753, 757, 756, 759);
                    if (id) add({id, t.x, t.y, rot, 1, 1, CapTop, Accent, 5, 5, ""});
                    for (int i = 0; i < 4; i++) if (a.notch >> i & 1) add({754, t.x, t.y, i * 90.f, 1, 1, CapTop, Accent, 5, 5, ""});
                    break;
                }
                case Pattern::Chain: {
                    // A rail runs along the border, a dim chain of squares fills what is left.
                    auto [sides, rim, border, open, notch] = around(t);
                    // Behind a slope the steps get no rail, a straight one runs along the slope instead.
                    if (border && !open && sloped[t.structure]) {
                        bool behind = false;
                        int cx = int(std::round(t.x / C)), cy = int(std::round(t.y / C));
                        for (int i = -3; i < 3 && !behind; i++) for (int j = -3; j < 3 && !behind; j++) behind = wedgeAt.count(key(cx + i, cy + j)) > 0;
                        if (behind) border = false, rim = 0;
                    }
                    if (border) { rail(t.x, t.y, rim, false, Accent); break; }
                    auto [id, rot] = piece(LINKS, sides & ~rim);
                    if (id == 916) rect(t.x, t.y, 12, 12, CapDark, 5, 5); else add({id, t.x, t.y, rot, 1, 1, CapDark, CapDark, 5, 5, ""});
                    break;
                }
                case Pattern::Lattice:
                    rail(t.x, t.y, around(t).sides, true, Accent);
                    break;
                case Pattern::Holes:
                    if (t.rim && plan.contour != Contour::None && plan.contour != Contour::Thorns) break;
                    for (int i = 0; i < 4; i++) rect(t.x - 7.5f + i % 2 * 15, t.y - 7.5f + i / 2 * 15, 6.5f, 6.5f, t.rim ? Texture : Shade, 5, 4);
                    break;
                case Pattern::Cells:
                    // Every block on its own, like in the first levels.
                    for (int d : {-1, 1}) { rect(t.x + d * 14.2f, t.y, 1.6f, 30, Edge, 5, 6); rect(t.x, t.y + d * 14.2f, 30, 1.6f, Edge, 5, 6); }
                    add({1011, t.x, t.y - 5, 180, 25.f / 30, 17.f / 30, Shade, Shade, 5, 5, ""});
                    break;
                case Pattern::Circuit: {
                    auto [id, rot] = piece(CIRCUIT, around(t).sides);
                    add({id, t.x, t.y, rot, 1, 1, CapTop, Accent, 5, 5, ""});
                    break;
                }
                case Pattern::Mesh:
                    // Neighbouring pieces close to circles at their corners.
                    add({491, t.x, t.y, 0, 1, 1, CapTop, Accent, 5, 5, ""});
                    break;
                case Pattern::Stripes:
                    // Diagonal stripes from triangles, that way they end exactly at the border.
                    for (int i : {0, 1}) for (int j : {0, 1}) add({693, t.x - 7.5f + i * 15, t.y - 7.5f + j * 15, i == j ? 90.f : 270.f, .5f, .5f, Texture, Texture, 5, 2, ""});
                    break;
                case Pattern::Frames: {
                    // Corners carry a framed emblem, the sides between them long narrow fields.
                    auto part = [&](float dx, float dy) { return at.count(tileKey(t.x + dx, t.y + dy)) > 0; };
                    bool l = part(-30, 0), r = part(30, 0), u = part(0, 30), d = part(0, -30);
                    if (!around(t).open) break;     // steps behind a slope are no corners
                    bool across = l && r && !(u && d), along = u && d && !(l && r);
                    if (l && r && u && d) break;
                    if (across || along) {
                        int phase = int(std::floor((across ? t.x : t.y) / 30));
                        if (phase % 4 == 0) { add({1764, t.x, t.y, 0, .7f, .7f, Accent, Accent, 7, 1, ""}); break; }
                        for (int i = -1; i <= 1; i += 2) {
                            if (across) rect(t.x, t.y + i * 4.5f, 30, 1.1f, Shade, 7, 1);
                            else rect(t.x + i * 4.5f, t.y, 1.1f, 30, Shade, 7, 1);
                        }
                        if (across) rect(t.x, t.y, 18, 2.4f, Shade, 7, 1); else rect(t.x, t.y, 2.4f, 18, Shade, 7, 1);
                        break;
                    }
                    add({1886, t.x, t.y, 0, .45f, .45f, Glow, Glow, 7, 1, ""});
                    add({2975, t.x, t.y, 0, .62f, .62f, Edge, Edge, 7, 2, ""});
                    if (t.structure % 3 == 0) add({916, t.x, t.y, 45, .42f, .42f, Accent, Accent, 7, 3, ""});
                    else if (t.structure % 3 == 1) add({2975, t.x, t.y, 45, .3f, .3f, Accent, Accent, 7, 3, ""});
                    else add({1764, t.x, t.y, 0, .95f, .95f, Accent, Accent, 7, 3, ""});
                    break;
                }
                case Pattern::Hatch: {
                    // Diagonal stripes in every second field.
                    int field = int(std::floor(t.x / 90)) + int(std::floor(t.y / 60)) + int(t.structure);
                    if (field % 2 == 0) for (int i = -1; i <= 1; i++) beam(t.x - 7 + i * 9, t.y - 8, t.x + 7 + i * 9, t.y + 8, 2.2f, Shade, 5, 4);
                    else if (!t.rim) add({1764, t.x, t.y, 0, .4f, .4f, Shade, Shade, 7, 1, ""});
                    break;
                }
                case Pattern::Ribs:
                    // Upright bars, every one lit from the side.
                    rect(t.x - 5, t.y, 5, 30, Shade, 5, 4);
                    rect(t.x - 8, t.y, 1, 30, Edge, 5, 4);
                    rect(t.x + 8, t.y, 2, 30, Shade, 5, 4);
                    break;
                case Pattern::Maze: {
                    // Lines from the middle of a tile to its neighbours. Both sides agree because the choice depends on the border.
                    auto open = [&](float dx, float dy) {
                        if (!at.count(tileKey(t.x + dx, t.y + dy))) return false;
                        int a = int(std::round((t.x + dx / 2) / 15)), b = int(std::round((t.y + dy / 2) / 15));
                        uint32_t h = uint32_t(a) * 73856093u ^ uint32_t(b) * 19349663u;
                        h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15;
                        return h % 100 < 52;
                    };
                    int n = 0;
                    for (auto [dx, dy] : {std::pair{30.f, 0.f}, {-30.f, 0.f}, {0.f, 30.f}, {0.f, -30.f}}) if (open(dx, dy)) {
                        n++;
                        if (dx) rect(t.x + dx / 4, t.y, 16.4f, 1.4f, Edge, 7, 1); else rect(t.x, t.y + dy / 4, 1.4f, 16.4f, Edge, 7, 1);
                    }
                    if (n <= 1) add({2975, t.x, t.y, 0, n ? .22f : .42f, n ? .22f : .42f, Edge, Edge, 7, 2, ""});
                    break;
                }
                case Pattern::Facets: {
                    // Each tile is folded along a diagonal, like cut stone.
                    float rot = 90.f * int(rng.next() * 4);
                    add({693, t.x, t.y, rot, 1, 1, rng.next() < .5f ? Shade : Texture, Shade, 5, 2, ""});
                    if (rng.next() < .22f) { bool up = rot == 0 || rot == 180; beam(t.x - 15, t.y + (up ? -15 : 15), t.x + 15, t.y + (up ? 15 : -15), .9f, Edge, 5, 4); }
                    break;
                }
                case Pattern::Glass: {
                    // Reflections, neighbouring structures get different ones.
                    static constexpr int IDS[] {2962, 2961, 2964, 2963};
                    int k = (int(std::floor(t.x / 30)) + int(std::floor(t.y / 30)) * 3 + int(t.structure)) & 3;
                    add({IDS[k], t.x, t.y, 0, .94f, .94f, Shade, Shade, 5, 4, ""});
                    add({2975, t.x, t.y, 0, 1, 1, Frame, Frame, 5, 5, ""});
                    break;
                }
                case Pattern::Planks: {
                    int row = int(std::floor(t.y / 30)), column = int(std::floor(t.x / 30));
                    for (int i = 0; i < 3; i++) {
                        float y = t.y - 10 + i * 10;
                        rect(t.x, y + 5, 30, 1.2f, Frame, 5, 4); rect(t.x, y + 3.8f, 30, 1.1f, Texture, 5, 4);
                        if ((column + row * 2 + i * 5) % 3 == 0) {
                            float x = t.x + rng.range(-8, 8);
                            rect(x, y, 1.2f, 9, Frame, 5, 4);
                            for (int side : {-1, 1}) add({1764, x + side * 3.f, y, 0, .18f, .18f, Frame, Frame, 5, 4, ""});
                        } else if (rng.next() < .4f) rect(t.x + rng.range(-8, 8), y - 1, rng.range(6, 14), .8f, Texture, 5, 4);
                    }
                    break;
                }
                case Pattern::Strata: {
                    // Bands of rock. Where they lie only depends on the height, so they run through the whole shape.
                    auto noise = [](int v) { uint32_t h = uint32_t(v) * 2654435761u; h ^= h >> 15; return float(h % 1000) / 1000; };
                    int row = int(std::floor(t.y / 15)), step = int(std::floor(t.x / 30));
                    for (int i = 0; i < 2; i++) {
                        float h = 2 + noise(row + i) * 6, y = (row + i) * 15.f + 1 + noise(row * 3 + i) * 5 - 7.5f + std::round(noise(step * 7 + (row + i) / 4) * 2) * 2;
                        rect(t.x, y, 30.4f, h, Texture, 5, 4);
                        if (h > 5) rect(t.x, y + h / 2, 30.4f, .9f, Shade, 5, 4);
                        if (noise(step * 31 + row + i) < .25f) rect(t.x + 8, y, 1.2f, h, Fill, 5, 5);
                    }
                    break;
                }
                case Pattern::Checker:
                    for (int i : {-1, 1}) rect(t.x + i * 7.5f, t.y + i * 7.5f, 15, 15, Texture, 5, 4);
                    break;
                case Pattern::Dots:
                    for (int i = 0; i < 4; i++) { float k = t.rim ? .75f : .45f; add({1764, t.x - 7.5f + i % 2 * 15, t.y - 7.5f + i / 2 * 15, 0, k, k, Texture, Texture, 5, 4, ""}); }
                    break;
                case Pattern::Scales: {
                    // These lie on another texture sheet and would cover the material on top.
                    float cut = capped() && !isSolid(int(std::floor(t.x / C)), int(std::floor((t.y + 17) / C))) ? 13.f : 0.f;
                    add({2987 + int((int(std::floor(t.x / 30)) + int(std::floor(t.y / 30)) * 2) & 3), t.x, t.y - 1 - cut / 2, 0, 1.02f, (32 - cut) / 30, Texture, Texture, 5, 2, ""});
                    break;
                }
                default: break;
            }
        }
    }

    // Size of a module: half width and height above its anchor point.
    static std::pair<float, float> extent(Module const& m) {
        float w = 0, h = 0;
        for (auto& p : m.parts) if (auto e = findObject(p.object)) {
            float a = p.rot * 3.14159265f / 180, c = std::abs(std::cos(a)), s = std::abs(std::sin(a));
            float hw = e->w * std::abs(p.sx) / 2, hh = e->h * std::abs(p.sy) / 2;
            w = std::max(w, std::abs(p.x) + hw * c + hh * s);
            h = std::max(h, p.y + hw * s + hh * c);
        }
        return {w, h};
    }

    bool blocked(float x, float y, float hw, float h, int ny) const {
        auto it = std::lower_bound(busy.begin(), busy.end(), x - hw - 80, [](auto o, float v) { return o->x < v; });
        for (; it != busy.end() && (*it)->x < x + hw + 80; ++it) {
            auto& o = **it;
            if (std::abs(o.x - x) > hw + o.w / 2 + 6) continue;
            float lo = ny > 0 ? y : y - h, hi = ny > 0 ? y + h : y;
            if (o.y + o.h / 2 > lo - 4 && o.y - o.h / 2 < hi + 4) return true;
        }
        return false;
    }

    void stamp(Module const& m, float x, float y, float rot, float scale, bool flip, int z) {
        float a = rot * 3.14159265f / 180, c = std::cos(a), s = std::sin(a);
        int zo = 0;
        for (auto& p : m.parts) {
            auto e = findObject(p.object);
            if (!e) continue;
            float px = (flip ? -p.x : p.x) * scale, py = p.y * scale;
            // GD rotates clockwise.
            add({e->id, x + px * c + py * s, y - px * s + py * c, rot + (flip ? -p.rot : p.rot),
                 p.sx * e->k * scale * (flip ? -1 : 1), p.sy * e->k * scale, p.color, p.detail, z, ++zo, ""});
        }
    }

    float size(Module const& m) { return plan.orderly ? 1 : 1 + rng.range(-1, 1) * std::clamp(m.jitter, 0.f, .5f); }

    void modules() {
        float end = in.length() + 200;
        std::vector<std::vector<std::pair<float, float>>> taken(placeable.size());
        for (auto& m : plan.modules) {
            if (m.parts.empty()) continue;
            auto [hw, h] = extent(m);
            float gap = std::max(m.spacing, 12.f);
            bool large = gap >= 60;
            size_t rank = 0, rivals = 0;
            for (auto& o : plan.modules) if (o.anchor == m.anchor && o.spacing >= 60) { if (&o < &m) rank++; rivals++; }
            auto surface = [&](int nx, int ny, float rot) {
                for (auto& r : placeable) {
                    if (r.nx != nx || r.ny != ny || r.len < hw * 1.2f) continue;
                    int spot = std::abs(int(r.x / 30) * 7 + int(r.y / 30) * 3);
                    // A short platform carries one kind of large piece, not all of them.
                    if (large && !r.ground && r.len < 200 && rivals > 1 && size_t(spot) % rivals != rank) continue;
                    if (!r.ground && r.len < 60 && h > 26 && ny > 0) continue;

                    std::vector<std::pair<float, bool>> spots;
                    int n = int(r.len / gap + .5f);
                    if (r.ground && plan.orderly) for (float o = std::ceil((r.x - r.len / 2) / gap) * gap - (r.x - r.len / 2); o < r.len; o += gap) spots.push_back({o, int(std::round((r.x - r.len / 2 + o) / gap)) % 2 != 0});
                    else if (r.ground) for (float o = rng.range(0, gap * .6f); o < r.len; o += gap * rng.range(.75f, 1.25f)) spots.push_back({o, rng.next() < .5f});
                    else if (large && n <= 2 && r.len > hw * 5) {
                        // Frames both ends of the platform.
                        spots = {{hw * 1.05f, false}, {r.len - hw * 1.05f, true}};
                    } else if (n <= 1) spots.push_back({r.len / 2, spot % 2 == 0});
                    else for (int i = 0; i < n; i++) spots.push_back({r.len * (i + .5f + (large || plan.orderly ? 0 : rng.range(-.25f, .25f))) / n, large || plan.orderly ? i * 2 >= n : rng.next() < .5f});

                    for (auto [o, flip] : spots) {
                        float s = size(m), half = hw * s;
                        float at = r.len < half * 2 ? r.len / 2 : std::clamp(o, half, r.len - half);
                        float x = r.x + (ny ? at - r.len / 2 : 0), y = r.y + (nx ? at - r.len / 2 : 0);
                        if (r.ground && (x < 90 || !groundSeen(x))) continue;
                        // Low corridors get small deco, so that the way through stays clear.
                        float room = std::min(space(x - half * .7f * (ny != 0), y, nx, ny), space(x + half * .7f * (ny != 0), y, nx, ny));
                        if (h * s > room * .5f) { s = room * .5f / std::max(h, 1.f); half = hw * s; }
                        if (s < .5f) continue;
                        if (blocked(x, y, ny ? half : h * s, ny ? h * s : half, ny)) continue;
                        if (large) {
                            auto& t = taken[size_t(&r - placeable.data())];
                            if (std::any_of(t.begin(), t.end(), [&](auto& q) { return at + half > q.first && at - half < q.second; })) continue;
                            t.push_back({at - half, at + half});
                        }
                        carry = r.carry;
                        stamp(m, x, y, rot, s, flip, m.front ? 7 : 1);
                        carry.clear();
                    }
                }
            };
            switch (m.anchor) {
                case Anchor::Floor: surface(0, 1, 0); break;
                case Anchor::Ceiling: surface(0, -1, 180); break;
                case Anchor::Wall: surface(1, 0, 90); surface(-1, 0, 270); break;
                case Anchor::Hazard: {
                    float last = -1e9f;
                    for (auto o : busy) if (o->kind == Kind::Hazard && o->x - last >= gap) {
                        stamp(m, o->x, o->y, 0, size(m), false, -1);
                        last = o->x;
                    }
                    break;
                }
                case Anchor::Inside: {
                    // Only where the module fits completely into a solid area.
                    int need = std::max(1, int(std::ceil(hw / C)));
                    std::vector<std::pair<float, float>> placed;
                    for (auto [cx, cy] : cells) {
                        if (depth[key(cx, cy)] < need) continue;
                        float x = (cx + .5f) * C, y = (cy + .5f) * C;
                        bool ok = true;
                        for (size_t i = placed.size(); i-- > 0 && ok;) {
                            if (placed.size() - i > 400) break;
                            ok = std::hypot(placed[i].first - x, placed[i].second - y) >= gap;
                        }
                        if (!ok || rng.next() < .3f) continue;
                        for (int i = 0; i < 8 && ok && shapes; i++) ok = shapes->inside(toLevel({x + std::cos(i * .7854f) * (hw + 5), y + std::sin(i * .7854f) * (hw + 5)}), -1, frame_.carry);
                        if (!ok) continue;      // would stick out of a slope
                        placed.push_back({x, y});
                        stamp(m, x, y, 0, size(m), rng.next() < .5f, 5);
                        for (int i = 0; i < int(m.parts.size()) && !out.objects.empty(); i++)
                            if (out.objects.size() > size_t(i)) out.objects[out.objects.size() - 1 - i].zo = 4;
                    }
                    break;
                }
                case Anchor::Background:
                    if (plan.orderly) { int i = 0; for (float x = gap / 2; x < end; x += gap) stamp(m, x, floorLevel(x), 0, 1, i++ % 2, -3); break; }
                    for (float x = rng.range(0, gap); x < end; x += gap * rng.range(.8f, 1.2f))
                        stamp(m, x, floorLevel(x), 0, size(m), rng.next() < .5f, -3);
                    break;
                case Anchor::Sky:
                    if (plan.orderly) {
                        static constexpr float HEIGHT[] {150, 240, 190, 280};
                        int i = 0;
                        for (float x = gap / 2; x < end; x += gap, i++) { if (plan.motion) tag = 1 + i % 2; stamp(m, x, floorLevel(x) + HEIGHT[i % 4], 0, 1, i % 2, -5); tag = 0; }
                        break;
                    }
                    for (float x = rng.range(0, gap); x < end; x += gap * rng.range(.7f, 1.3f)) {
                        if (plan.motion) tag = rng.next() < .5f ? 1 : 2;
                        stamp(m, x, floorLevel(x) + rng.range(110, 300), 0, size(m), rng.next() < .5f, -5);     // behind the near scenery
                        tag = 0;
                    }
                    break;
            }
        }
    }

    // What the player sees. Scenery stands on the ground as long as that is in the picture, further up on the lower edge of the screen.
    Camera const* cam = nullptr;
    float floorLevel(float x) const {
        if (!cam) return 0;
        float b = (cam->at(cam->bottom, x) + cam->at(cam->low, x)) / 2;     // the lowest place counts too, or gaps open up below
        return b < 50 ? 0 : std::min(b - 10, (b - 50) * 1.6f);
    }
    bool groundSeen(float x) const { return !cam || cam->at(cam->low, x) < 0; }
    bool seen(float x, float y, float margin) const { return !cam || (y > cam->at(cam->low, x) - margin && y < cam->at(cam->high, x) + margin); }
    // The same without steps, for what is drawn far behind.
    float horizon(float x) const {
        float sum = 0;
        for (int d = -3; d <= 3; d++) sum += floorLevel(x + d * 60);        // climbs gently where the level jumps up
        return sum / 7;
    }
    // 1 where the level runs level, 0 where it jumps far up or down. A horizon makes no sense there.
    float calm(float x) const { return std::clamp(1.6f - std::abs(horizon(x + 150) - horizon(x - 150)) / 200, 0.f, 1.f); }
    // A copy of the object itself, in the plan's colours.
    void paint(size_t i, int main, int detail, int z, int zo) {
        if (out.objects.size() + out.painted.size() >= maxObjects) { out.truncated = true; return; }
        out.painted.push_back({i, main, detail, z, zo});
        out.covered.push_back(i);
    }

    struct Spike { float w, h; };
    static Spike spike(int id) {
        switch (id) {
            case 8: case 144: case 177: case 216: return {30, 30};
            case 39: case 205: case 178: case 217: return {30, 14.1f};
            case 103: case 145: case 179: case 218: return {20, 19};
            case 392: case 458: case 459: return {12.5f, 12};
            default: return {0, 0};
        }
    }
    // Diameter of a saw or a gear, and how much of it the dark middle takes.
    struct Saw { float size, middle; };
    static Saw saw(int id) {
        switch (id) {
            case 88: case 1705: return {82, .56f}; case 89: case 1706: return {60, .56f}; case 98: case 1707: return {40, .56f};
            case 397: case 1708: return {85, .46f}; case 398: case 1709: return {60, .46f}; case 399: case 1710: return {43, .4f};
            case 675: case 1734: return {80, .66f}; case 676: case 1735: return {52, .66f}; case 677: case 1736: return {39, .64f};
            case 678: return {79, .52f}; case 679: return {54, .52f}; case 680: return {36, .52f};
            case 186: case 740: return {84, .34f}; case 187: case 741: return {60, .34f}; case 188: case 742: return {42, .3f};
            default: return {0, 0};
        }
    }

    // Everything that kills is redrawn in the level's own style.
    void hazards() {
        auto p = pen();
        std::map<std::pair<int, std::string>, std::vector<SpikeSpot>> rows;
        for (size_t i = 0; i < in.objects.size(); i++) {
            auto& o = in.objects[i];
            if (o.kind != Kind::Hazard) continue;
            carry = o.groups;
            auto shape = spike(o.id);
            auto disc = saw(o.id);
            float sy = o.scale, sx = o.scaleX > 0 ? o.scaleX : o.scale;
            bool spiky = shape.w && !o.warped && plan.spikes != 0;
            if (plan.glow > 0 && !spiky) {
                float g = shape.w ? shape.w / 30 * 1.1f : disc.size ? disc.size * sy / 34 : std::clamp(std::max(o.w, o.h) / 26, .8f, 3.f);
                add({1886, o.px, o.py, 0, g, g, Glow, Glow, 1, -1, ""});
            }
            if (plan.spikes == 0) continue;
            if (spiky) {
                SpikeSpot spot {o.px, o.py, shape.w * sx, shape.h * sy, std::fmod(o.rot + (o.flipY ? 180 : 0) + 720, 360.f)};
                drawSpike(p, plan, spot);
                rows[{int(std::round(spot.rot)), o.groups}].push_back(spot);
                if (plan.depth && o.groups.empty() && seen(spot.x, spot.y, 60)) spots.push_back(spot);
                out.covered.push_back(i);
            } else if (disc.size) {
                // The teeth turn like before. What lies on top is round, so it fits at every angle.
                paint(i, Edge, Shade, 3, 1);
                float d = disc.size * disc.middle;
                auto round = [&](int id, float size, int slot, int zo) { add({id, o.px, o.py, 0, size * sx, size * sy, slot, slot, 3, zo, ""}); };
                round(497, d / 50, Fill, 2);
                round(236, d * .74f / 50, Shade, 3);
                round(1764, d * .34f / 8, Accent, 4);
            } else paint(i, Edge, Fill, 0, 0);
        }
        // Spikes on one line that touch each other share a foot.
        for (auto& [key, list] : rows) {
            carry = key.second;
            float r = key.first * 3.14159265f / 180, sn = std::sin(r), cs = std::cos(r);
            auto line = [&](SpikeSpot const& s) { return std::round((s.x * sn + s.y * cs - s.h / 2) / 2); };
            auto along = [&](SpikeSpot const& s) { return s.x * cs - s.y * sn; };
            std::sort(list.begin(), list.end(), [&](auto& a, auto& b) { return std::pair(line(a), along(a)) < std::pair(line(b), along(b)); });
            std::vector<SpikeSpot> row;
            for (auto& s : list) {
                if (!row.empty() && (line(s) != line(row.back()) || along(s) - along(row.back()) > (s.w + row.back().w) / 2 + 6)) { drawSpikeRow(p, plan, row); row.clear(); }
                row.push_back(s);
            }
            if (!row.empty()) drawSpikeRow(p, plan, row);
            if (plan.craft != Craft::None && !plan.depth) drawCraftSpikes(p, plan.craft, list, plan.thrift);
        }
        carry.clear();
    }

    // Orbs, pads and portals keep their look, the player has to recognise them. They get light and a setting.
    void interactives() {
        auto p = pen();
        auto way = [&](LayoutObject const& o, int ny) {
            float n = space(o.px, o.py, 0, ny), cell = std::floor((o.py + ny * 7) / C);
            if (n >= 24 * C) return 999.f;
            float edge = ny > 0 ? (cell * C + n) - o.py : o.py - ((cell + 1) * C - n);
            // Nothing is hung up on or put on a spike.
            for (auto b : busy) if (b != &o && b->kind == Kind::Hazard && std::abs(b->x - o.px) < b->w / 2 + 8 && (b->y - o.py) * ny > 0 && (b->y - o.py) * ny < edge + 10) return 999.f;
            return edge;
        };
        std::vector<LayoutObject const*> done;
        for (auto& o : in.objects) {
            if (o.kind != Kind::Interactive && o.kind != Kind::Speed) continue;
            // Several in one place, for dual or to be safe: one setting is enough.
            if (std::any_of(done.rbegin(), done.rbegin() + std::min<size_t>(done.size(), 12), [&](auto d) { return std::hypot(d->px - o.px, d->py - o.py) < 9; })) continue;
            done.push_back(&o);
            carry = o.groups;
            drawFixture(p, plan, o, way(o, 1), way(o, -1));
        }
        carry.clear();
    }

    // Decoration that was already there takes on the colours, dark things stay dark.
    void decorations() {
        for (size_t i = 0; i < in.objects.size(); i++) {
            auto& o = in.objects[i];
            if (o.kind != Kind::Decor) continue;
            bool front = o.layer >= 5;
            paint(i, o.light < .2f ? Fill : o.light < .55f ? Main : Edge, o.light < .55f ? Shade : Accent, front ? 5 : 0, front ? 9 : 0);
        }
    }

    // Lines that enclose nothing: a glowing edge, and the body fades out behind it.
    void drawWalls(std::vector<Wall> const& walls) {
        for (auto& w : walls) {
            float dx = w.b.x - w.a.x, dy = w.b.y - w.a.y, l = std::hypot(dx, dy);
            if (l < 1) continue;
            carry = w.carry;
            float rot = -std::atan2(dy, dx) * 180 / 3.14159265f, width = std::max(w.thick, std::clamp(plan.edgeWidth, 1.f, 6.f) * .8f);
            for (auto [f, t] : shapes->exposed(w.a, w.b, -1, w.carry)) {
                int n = std::max(1, int(std::ceil((t - f) * l / MAX_W)));
                float part = (t - f) * l / n;
                if (part < 1) continue;
                for (int i = 0; i < n; i++) {
                    float at = f + (t - f) * (i + .5f) / n, x = w.a.x + dx * at, y = w.a.y + dy * at;
                    add({916, x, y, rot, part / 15, width / 15, Edge, Edge, 5, 8, ""});
                    auto side = [&](Point d, float reach, int slot, int z, int zo) {
                        add({1011, x + d.x * reach / 2, y + d.y * reach / 2, std::atan2(d.x, d.y) * 180 / 3.14159265f, part / 30, reach / 30, slot, slot, z, zo, ""});
                    };
                    Point in = w.inward;
                    if (in.x == 0 && in.y == 0) in = {-dy / l, dx / l};
                    side(in, 24, Fill, 5, 1);
                    side(in, 15, Shade, 5, 2);
                    if (plan.glow > 0) side({-in.x, -in.y}, 14, Glow, -1, 2);
                }
            }
        }
        // Where such a line ends, the light closes around a small stud.
        if (shadows()) for (auto& w : walls) for (bool second : {false, true}) {
            auto p = second ? w.b : w.a, q = second ? w.a : w.b; float l = std::hypot(p.x - q.x, p.y - q.y);
            if (l < 1 || std::any_of(walls.begin(), walls.end(), [&](auto& o) { return &o != &w && (std::hypot(o.a.x - p.x, o.a.y - p.y) < 3 || std::hypot(o.b.x - p.x, o.b.y - p.y) < 3); })) continue;
            float ux = (p.x - q.x) / l, uy = (p.y - q.y) / l; Point in = w.inward; if (in.x == 0 && in.y == 0) in = {-(w.b.y - w.a.y) / l, (w.b.x - w.a.x) / l};
            if (shapes->inside({p.x + ux * 3, p.y + uy * 3}, -1, w.carry)) continue;
            carry = w.carry;
            for (float k : {1.f, -1.f}) { float nx = in.x * k, ny = in.y * k; bool right = ux * ny - uy * nx > 0; if (k > 0) bend(p.x, p.y, nx, ny, right, 13, 24, Fill, 5, 1); else if (plan.glow > 0) bend(p.x, p.y, nx, ny, right, 13, 14, Glow, -1, 2); }
            float rot = -std::atan2(uy, ux) * 180 / 3.14159265f + 45;
            add({916, p.x, p.y, rot, 7 / 15.f, 7 / 15.f, Edge, Edge, 5, 9, ""}); add({916, p.x, p.y, rot, 3.6f / 15, 3.6f / 15, Frame, Frame, 5, 10, ""});
        }
        carry.clear();
    }

    // A shifted copy of the structures makes the scene look built instead of floating.
    std::vector<Out> bodies;
    void echo() {
        if (!plan.background || std::find(plan.backdrop.begin(), plan.backdrop.end(), Backdrop::Echo) == plan.backdrop.end()) return;
        for (auto o : bodies) {
            float w = o.sx * 15, h = o.sy * 15;
            if (w * h < 1500) continue;
            rect(o.x + 15, o.y + 13, w, h, Far, -3, 5);
            rect(o.x + 15, o.y + 12, w - 1.5f, h - 1.5f, Near, -3, 6);
        }
    }

    // Floating blocks get something that carries them.
    // Structure styles: what is on the far side of the player turns into something that stands, hangs or ends in the air.
    void growths() {
        if (!plan.growth || !cam) return;
        auto p = pen();
        for (auto& r : placeable) {
            if (r.ground || !r.ny || !r.carry.empty() || r.len < 12) continue;
            bool up = r.ny > 0;
            float deep = 360;
            // The player must not fly through it, not even at one end.
            bool away = true;
            for (float o : {-.48f, -.25f, 0.f, .25f, .48f}) {
                float x = r.x + r.len * o, path = cam->at(cam->path, x);
                away = away && (up ? path < r.y - 10 : path > r.y + 10) && !filled(int(std::floor(x / C)), int(std::floor(path / C)));     // inside of a block the way is only a guess
                deep = std::min(deep, space(x, r.y, 0, r.ny));
            }
            // Spikes, orbs and pads on this side: somebody plays there.
            for (auto b = std::lower_bound(busy.begin(), busy.end(), r.x - r.len / 2 - 10, [](auto o, float x) { return o->x < x; }); away && b != busy.end() && (*b)->x < r.x + r.len / 2 + 10; ++b)
                away = !(((*b)->kind == Kind::Hazard || (*b)->kind == Kind::Interactive) && ((*b)->y - r.y) * r.ny > 0 && ((*b)->y - r.y) * r.ny < 50);
            if (!away) continue;
            bool stands = deep < 360;
            float end = up ? cam->at(cam->high, r.x) + 40 : cam->at(cam->low, r.x) - 40, room = up ? end - r.y : r.y - end;
            if (room < deep) { deep = room; stands = false; }
            drawBuildGrowth(p, plan.build, r.x, r.y, {r.len, deep, stands, up}, plan.thrift);
        }
        // Where the level leaves the upper part of the screen empty, something hangs down from its edge. The same from
        // below where the ground is out of sight.
        if (plan.thrift > 1) return;
        for (bool up : {false, true}) {
            if (up && plan.build == Build::Chains) continue;      // chains only hang
            auto own = Rng{p.rng.s + up};
            for (float x = own.range(40, 160); x < in.length() + 200;) {
                float w = own.next() < .3f ? own.range(50, 90) : own.range(110, 260), mid = x + w / 2;
                float edge = up ? 1e6f : -1e6f, deep = up ? own.range(50, 110) : own.range(60, 150);
                for (float o = 0; o <= 1; o += .125f) { float q = x + w * o; edge = up ? std::min(edge, cam->at(cam->low, q) - 4) : std::max(edge, cam->at(cam->high, q) + 4); }
                bool ok = !up || edge > 20;
                for (float o = -.1f; o <= 1.11f && ok; o += .1f) {
                    float q = x + w * o, path = cam->at(cam->path, q);
                    deep = std::min(deep, (up ? path - edge : edge - path) - 120);
                    for (float v = 8; v < std::abs(edge - path) && ok; v += 15) { float y = edge + (up ? v : -v); ok = !filled(int(std::floor(q / C)), int(std::floor(y / C))) && !hidden(q, y); }
                }
                // It ends well before orbs, portals and spikes.
                for (auto b = std::lower_bound(busy.begin(), busy.end(), x - 20, [](auto o, float v) { return o->x < v; }); b != busy.end() && (*b)->x < x + w + 20; ++b)
                    if (float v = up ? (*b)->y - edge : edge - (*b)->y; v > -40) deep = std::min(deep, v - 50);
                if (ok && deep > 30) drawBuildGrowth(p, plan.build, mid, edge, {w, deep, false, up}, plan.thrift);
                x += w + own.range(70, 260);
            }
        }
    }

    void supports() {
        if (plan.build != Build::None) return growths();
        if (plan.support == Support::None) return;
        std::vector<std::pair<float, float>> placed;     // stairs have many short undersides, they share their columns
        for (auto& r : placeable) {
            bool up = plan.support == Support::Chains;
            if (!r.carry.empty() || r.ground || r.ny != (up ? 1 : -1) || r.len < 25 || r.len > 420 || r.thick > 4) continue;
            int n = r.len < 100 ? 1 : std::max(2, int(r.len / 150) + 1);
            float w = std::clamp(r.len * .4f, 10.f, 22.f);
            for (int i = 0; i < n; i++) {
                float x = r.x + (n == 1 ? 0 : (r.len - w * 2) * (float(i) / (n - 1) - .5f));
                if (std::any_of(placed.begin(), placed.end(), [&](auto& q) { return std::abs(q.first - x) < 85 && std::abs(q.second - r.y) < 200; })) continue;
                float d = space(x, r.y, 0, r.ny);
                if (d < 30) continue;
                if (up) {
                    if (isReplica(plan.kit)) continue;
                    float top = d < 360 ? r.y + d : ceilingLevel(x);
                    if (top - r.y > 330 || top - r.y < 30) continue;
                    auto e = findObject("chain_long");
                    float step = e->h * .72f;
                    placed.push_back({x, r.y});
                    for (float y = r.y + step / 2; y < top; y += step) add({e->id, x, y, 0, .72f * e->k, .72f * e->k, Far, Near, -3, 8, ""});
                    continue;
                }
                float floor = r.y - d;
                if (d >= 360) { floor = floorLevel(x); d = r.y - floor; }
                if (d > 230 || d < 30) continue;
                // The column has to stand on something along its whole width.
                if (floor > 1 && std::abs(space(x - w / 2, r.y, 0, -1) - space(x + w / 2, r.y, 0, -1)) > 1) continue;
                float y = floor + d / 2;
                placed.push_back({x, r.y});
                if (plan.support == Support::Pillars) {
                    rect(x, y, w, d, Near, -3, 7);
                    rect(x - w / 2 + 1, y, 2, d, Far, -3, 8);
                    rect(x + w / 2 - .5f, y, 1, d, Far, -3, 8);
                    rect(x, r.y - 4, w + 8, 8, Far, -3, 9);
                    rect(x, floor + 3, w + 8, 6, Far, -3, 9);
                } else {
                    rect(x - w / 2, y, 2.5f, d, Far, -3, 8);
                    rect(x + w / 2, y, 2.5f, d, Far, -3, 8);
                    int k = std::max(1, int(d / w + .5f));
                    for (int j = 0; j < k; j++) {
                        float a = floor + d * j / k, b = floor + d * (j + 1) / k;
                        beam(x - w / 2, j % 2 ? b : a, x + w / 2, j % 2 ? a : b, 1.8f, Far, -3, 8);
                    }
                }
            }
        }
    }

    // The colours change where the gameplay changes: at the portal closest to the planned place.
    void findStarts() {
        std::vector<float> portals;
        for (auto o : busy) switch (o->id) {
            case 12: case 13: case 47: case 111: case 660: case 745: case 1331: case 1933: portals.push_back(o->x); break;
            default: break;
        }
        float len = in.length();
        starts.push_back({0, &plan.sections[0].colors});
        if (plan.cycleAtPortals && !portals.empty() && plan.sections.size() > 1) {
            float gap = std::max(900.f, len * .1f);
            for (float x : portals) if (x - starts.back().x >= gap && len - x > 300)
                starts.push_back({x, &plan.sections[starts.size() % plan.sections.size()].colors});
            if (starts.size() > 1) return;
        }
        for (size_t i = 1; i < plan.sections.size(); i++) {
            float x = plan.sections[i].at / 100 * len, best = x, d = len * .08f;
            for (float p : portals) if (std::abs(p - x) < d) { d = std::abs(p - x); best = p; }
            if (best > starts.back().x) starts.push_back({best, &plan.sections[i].colors});
        }
    }

    // Structured shapes behind the gameplay, in the two background colours.
    void backdrop() {
        float len = in.length() + BEYOND;
        auto has = [&](Backdrop b) { return std::find(plan.backdrop.begin(), plan.backdrop.end(), b) != plan.backdrop.end(); };
        if (!plan.background) return;
        // Pools of light instead of an even haze.
        for (float x = rng.range(0, 150); x < len; x += rng.range(260, 420)) {
            float s = rng.range(5, 8);
            add({1886, x, horizon(x) + rng.range(60, 190), 0, s, s, Light, Light, -5, 1, ""});
        }
        // The sky turns lighter towards the horizon.
        auto p = pen();
        for (float x = 0; x < len; x += MAX_W) {
            int n = std::abs(horizon(x) - horizon(x + MAX_W)) < 1 ? 1 : 8;
            for (int i = 0; i < n; i++) {
                float w = MAX_W / n, c = x + w * (i + .5f), f = horizon(c);
                float k = calm(c);
                if (k < .1f) continue;
                p.fade(c, f - 2, w, 270 * k, Haze, -5, -3);
                p.fade(c, f, w, 120 * k, Light, -5, 0);
            }
        }
        auto add = p.add;
        p.add = [&](Out o) { if (calm(o.x) > .45f) add(std::move(o)); };
        for (auto scene : plan.backdrop) drawScene(p, plan, scene);
        if (plan.craft != Craft::None) drawCraftScene(p, plan.craft, plan.thrift > 3 ? 2 : plan.thrift > 1);
        if (shadows()) for (int layer : {0, 1}) drawCraftLand(p, plan.craft, layer, plan.thrift);
        if (shadows()) for (float x = 0; x < len; x += MAX_W / 2) {
            // Air between the layers: what is far away sinks into the haze, the upper edge of the picture is dark.
            float c = x + MAX_W / 4, f = horizon(c), t = ceilingLevel(c);
            p.fade(c, f - 4, MAX_W / 2, 100, Haze, -5, 16); p.fade(c, f - 4, MAX_W / 2, 90, Haze, -5, 21); p.fade(c, f - 4, MAX_W / 2, 64, Light, -3, 16); p.fade(c, t - 60, MAX_W / 2, 130, Frame, -3, 17, true);
        }
        if (has(Backdrop::Grid)) for (float x = 0; x < len; x += MAX_W) {
            float f = horizon(x);
            for (int i = 0; i < 6; i++) rect(x + MAX_W / 2, f + 30 + i * 60, MAX_W, 1, Far, -5, 2);
            for (int i = 0; i < 3; i++) rect(x + i * 60, f + 180, 1, 360, Far, -5, 2);
        }
        if (has(Backdrop::Rays)) for (float x = rng.range(60, 200); x < len; x += rng.range(240, 420)) {
            float f = horizon(x), top = ceilingLevel(x) + 170, h = top - f + 20;
            float o = 0;
            for (int i = 0; i < 3; i++) {
                float w = rng.range(.3f, i == 1 ? 1.6f : .8f);
                add({1011, x + o, f + h / 2, 200, w, h / 30, Light, Light, -5, 3, ""});
                o += w * 15 + rng.range(18, 40);
            }
        }
        if (has(Backdrop::Triangles)) for (float x = rng.range(40, 120); x < len; x += rng.range(150, 260)) {
            float f = horizon(x), s = rng.range(1.5f, 2.2f);
            int n = 3 + int(rng.next() * 3), from = int(rng.next() * 3);
            for (int i = 0; i < n; i++) {
                float y = f + 20 + (from + i) * 31 * s;
                float rot = i % 2 ? 90.f : 270.f;
                add({3034, x, y, rot, s, s, Far, Near, -5, 4, ""});
                add({3034, x, y, rot, s * .5f, s * .5f, Far, Near, -5, 5, ""});
            }
        }
        if (has(Backdrop::City)) for (int layer = 0; layer < 2; layer++)
            for (float x = rng.range(0, 40); x < len;) {
                // Towers with a few lit windows, the taller ones further away.
                float f = horizon(x), w = 30 * std::round(rng.range(1.6f, 3.6f)), h = 30 * std::round(layer ? rng.range(1.5f, 5) : rng.range(4, 9));
                int slot = layer ? Near : Far, z = layer ? -3 : -5;
                rect(x + w / 2, f + h / 2, w, h, slot, z, 1 + layer);
                if (rng.next() < .3f) rect(x + w * .3f, f + h + 9, 2.5f, 18, slot, z, 1 + layer);
                else if (rng.next() < .4f) rect(x + w / 2, f + h + 5, w * .5f, 10, slot, z, 1 + layer);
                for (float wy = 18; wy < h - 10; wy += 22) for (float wx = 12; wx < w - 8; wx += 16)
                    if (rng.next() < (layer ? .2f : .13f)) rect(x + wx, f + wy, 6, 8, rng.next() < .25f ? Accent : layer ? Shade : Near, z, 3 + layer);
                x += w + (layer ? rng.range(10, 90) : rng.range(-6, 14));
            }
        if (has(Backdrop::Bricks)) for (float x = 0; x < len; x += 64) {
            float f = horizon(x);
            for (int i = 0; i < 12; i++) if (rng.next() < .42f) rect(x + (i % 2 ? 32 : 0), f + 15 + i * 30, 58, 24, rng.next() < .7f ? Near : Far, -5, 2);
        }
        if (has(Backdrop::Columns)) for (float x = rng.range(20, 100); x < len; x += rng.range(110, 230)) {
            float f = horizon(x), h = ceilingLevel(x) + 170 - f, w = 15 * std::round(rng.range(1.6f, 4));
            rect(x, f + h / 2, w, h, Near, -5, 3);
            rect(x - w / 2 + 2, f + h / 2, 3, h, Far, -5, 4);
            if (w > 40) { rect(x + w * .2f, f + h / 2, 2, h, Far, -5, 4); rect(x + w * .32f, f + h / 2, 1, h, Far, -5, 4); }
            if (rng.next() < .5f) rect(x, f + rng.range(80, 260), w + 14, 10, Far, -5, 5);
        }
        if (has(Backdrop::Shards)) for (float x = rng.range(20, 100); x < len; x += rng.range(90, 170)) {
            // Tall split crystals: one half in the light, one in the shade.
            float f = horizon(x), w = rng.range(28, 62), h = rng.range(110, 320);
            bool front = rng.next() < .45f;
            if (front) { w *= .8f; h *= .55f; }
            int z = front ? -3 : -5;
            add({693, x - w / 2, f + h / 2, 0, w / 30, h / 30, Near, Near, z, 6, ""});
            add({693, x + w / 4, f + h / 2, 90, h / 30, w / 60, Far, Far, z, 6, ""});
        }
        if (has(Backdrop::Hexes)) for (float x = 0; x < len; x += 40) {
            // A honeycomb with holes.
            float f = horizon(x);
            int column = int(x / 40);
            for (int i = 0; i < 9; i++) {
                float r = rng.next(), y = f + 24 + i * 46 + (column % 2 ? 23 : 0);
                if (r < .34f) add({395, x, y, 0, 1.02f, 1.02f, Far, Far, -5, 2, ""});
                else if (r < .44f) add({405, x, y, 0, 1.5f, 1.5f, Near, Near, -5, 2, ""});
            }
        }
        if (has(Backdrop::Blocks)) for (float x = rng.range(20, 100); x < len; x += rng.range(75, 130)) {
            // Big panels with a lit rim, some of them standing on a corner.
            float f = horizon(x), y = f + rng.range(50, 300), w = 30 * std::round(rng.range(2, 4.4f)), h = 30 * std::round(rng.range(2, 4.4f));
            bool turned = rng.next() < .35f;
            if (turned) h = w = 75;
            y = std::max(y, f + (turned ? 54 : h / 2 + 2));
            float rot = turned ? 45.f : 0.f;
            add({916, x, y, rot, w / 15, h / 15, Near, Near, -3, 1, ""});
            float a = rot * 3.14159265f / 180, c = std::cos(a), s = std::sin(a);
            auto put = [&](float lx, float ly, float pw, float ph, int zo) {
                add({916, x + lx * c + ly * s, y - lx * s + ly * c, rot, pw / 15, ph / 15, Far, Far, -3, zo, ""});
            };
            put(0, h / 2 - 1, w, 2, 2); put(-w / 2 + 1, 0, 2, h, 2);
            if (rng.next() < .6f) { float q = std::min(w, h) * .45f; put(0, 0, q, q, 2); add({916, x, y, rot, q * .6f / 15, q * .6f / 15, Near, Near, -3, 3, ""}); }
            else put(0, 0, w * .6f, 1.5f, 2);
        }
    }

    // The level's own ground is made of the same material as the blocks. It lies in front of the default one.
    void ground() {
        if (!plan.background) return;
        float len = in.length() + BEYOND;
        auto p = pen();
        p.add = [this](Out o) { if (o.z == 5) o.z = 9; add(std::move(o)); };
        std::vector<WorkTile> below;
        for (float x = 0; x < len; x += MAX_W) {
            float c = x + MAX_W / 2;
            if (!groundSeen(x + 1) && !groundSeen(x + MAX_W / 2) && !groundSeen(x + MAX_W - 1)) continue;
            rect(c, -46, MAX_W, 92, Fill, 9, 0);
            if (!isReplica(plan.kit) && !plan.depth) p.fade(c, -38, MAX_W, 38, Shade, 9, 1);
            p.fade(c, -92, MAX_W, plan.depth ? 92.f : 80.f, Frame, 9, 2);
            if (capped()) rect(c, -.7f, MAX_W, 1.4f, Edge, 9, 10); else rect(c, -1.2f, MAX_W, 2.4f, Edge, 9, 8);
            drawCap(p, plan, {c, 0, 1, 0, MAX_W, 90});
            if (isReplica(plan.kit)) continue;
            if (plan.kit != Kit::None) {
                for (int i = 0; i < 6; i++) for (int j = 0; j < (len < 15000 && !plan.thrift ? 3 : 1); j++) below.push_back({x + 15 + i * 30.f, -15 - j * 30.f, j ? 0 : 1, 0});
                continue;
            }
            // The pattern of the blocks goes on below, in rows that fade into the dark.
            auto has = [&](std::initializer_list<Pattern> list) { return !capped() && std::any_of(list.begin(), list.end(), [&](Pattern q) { return std::find(plan.patterns.begin(), plan.patterns.end(), q) != plan.patterns.end(); }); };
            if (has({Pattern::Cells})) {
                for (int i = 0; i < 6; i++) rect(x + 30.f * i, -30, 1.4f, 60, i % 2 ? Shade : Edge, 9, 7);
                for (int i = 1; i <= 2; i++) rect(c, -30.f * i, MAX_W, 1.4f, Shade, 9, 7);
            } else if (has({Pattern::Pins})) {
                // The edge connector of the board.
                rect(c, -11, MAX_W, 1.3f, Shade, 9, 7); rect(c, -42, MAX_W, 1.3f, Shade, 9, 7);
                for (int i = 0; i < 12; i++) { float gx = x + 7.5f + i * 15.f; rect(gx, -25, 8, i % 4 == 3 ? 12.f : 19.f, Shade, 9, 7); rect(gx, i % 4 == 3 ? -20.f : -17.f, 8, 2.5f, Accent, 9, 8); }
            } else if (has({Pattern::Holes, Pattern::Crest, Pattern::Circuit, Pattern::Mesh, Pattern::Stripes})) {
                rect(c, -13, MAX_W, 1.3f, Shade, 9, 7);
                for (int i = 0; i < 3; i++) {
                    float gx = x + 30 + i * 60.f;
                    rect(gx, -34, 22, 22, Shade, 9, 7); rect(gx, -34, 19, 19, Fill, 9, 8); rect(gx, -34, 7, 7, Accent, 9, 9);
                    rect(gx + 30, -34, 30, 1.3f, Shade, 9, 7);
                }
            }
        }
        if (!below.empty()) ownBlocks(plan.kit) ? drawReplica(p, plan.kit, below) : drawWorks(p, plan.kit, below);
    }

    // Shapes in front of everything, only where they hide neither the player nor anything that matters.
    void front() {
        if (plan.craft == Craft::None || plan.depth || !plan.background || !cam) return;
        std::unordered_map<int, std::vector<std::pair<float, float>>> at;
        for (auto& o : in.objects) for (int i = int(std::floor((o.x - o.w / 2) / 30)); i <= int(std::floor((o.x + o.w / 2) / 30)); i++) at[i].push_back({o.y - o.h / 2, o.y + o.h / 2});
        auto p = pen();
        p.floor = [this](float x) { return groundSeen(x) ? -90.f : cam->at(cam->low, x); };
        p.ceiling = [this](float x) { return ceilingLevel(x); };
        drawCraftFront(p, plan.craft, [&](float a, float b, bool top) {
            float r = 80, m = (a + b) / 2, edge = top ? p.ceiling(m) : p.floor(m);
            for (float x = a; x <= b + 14; x += 15) {
                float way = cam->at(cam->path, x);
                r = std::min(r, (top ? edge - way : way - edge) - 70);
                if (!top && edge == -90) { r = std::min(r, 86.f); continue; }
                if (auto it = at.find(int(std::floor(x / 30))); it != at.end()) for (auto [lo, hi] : it->second) { if (top ? lo > edge - 4 || hi < edge - 80 : hi < edge + 4 || lo > edge + 80) continue; r = std::min(r, (top ? edge - hi : lo - edge) - 6); }
            }
            return r;
        }, plan.thrift);
    }

    // Dark shapes close to the camera. They close the picture at the top.
    void frame() {
        if (plan.frame == Silhouette::None) return;
        float len = in.length() + BEYOND;
        std::vector<char const*> big, little;
        switch (plan.frame) {
            case Silhouette::Thorns: big = {"spikes_mid", "spikes_wide", "spikes_mid"}; little = {"thorn_c", "spikes_small", "reeds_mid"}; break;
            case Silhouette::Rocks: big = {"hexagon", "mounds_wide", "hexagon"}; little = {"hexagon", "mounds_mid", "diamond"}; break;
            case Silhouette::Leaves: big = {"bush_c", "bush_a", "bush_b"}; little = {"reeds_mid", "grass_big", "bush_a"}; break;
            default: big = {"spikes_wide", "spikes_mid"}; little = {"spikes_small", "triangle"}; break;
        }
        auto stampShape = [&](char const* name, float x, float base, float s, bool down, float tilt) {
            auto e = findObject(name);
            float h = e->h * s;
            add({e->id, x, base + (down ? -1 : 1) * h * .38f, (down ? 180.f : 0.f) + tilt, s * e->k * (rng.next() < .5f ? -1 : 1), s * e->k, Frame, Frame, 9, 2, ""});
        };
        for (float x = 0; x < len; x += MAX_W) {
            float c = x + MAX_W / 2;
            // One wide piece where the ceiling is level, narrow steps where it climbs.
            bool level = std::abs(ceilingLevel(x) - ceilingLevel(x + MAX_W)) < 1 && std::abs(ceilingLevel(c) - ceilingLevel(x)) < 1;
            int n = level ? 1 : 8;
            for (int i = 0; i < n; i++) {
                float w = MAX_W / n, cx = x + w * (i + .5f), top = ceilingLevel(cx);
                rect(cx, top + 90, w, 180, Frame, 9, 1);
                add({1011, cx, top - 12, 180, w / 30, .8f, Frame, Frame, 9, 0, ""});
            }
        }
        for (float x = 0; x < len; x += rng.range(26, 48)) {
            bool large = rng.next() < .45f;
            auto& list = large ? big : little;
            stampShape(list[size_t(rng.next() * list.size()) % list.size()], x, ceilingLevel(x) + 3, large ? rng.range(.8f, 1.3f) : rng.range(.7f, 1.2f), true, rng.range(-16, 16));
        }
    }
    // The upper edge of the screen.
    float ceilingLevel(float x) const {
        if (!cam) return 300;
        float t = 0;
        for (int d = -4; d <= 4; d++) t += cam->at(cam->high, x + d * 40);
        return std::max(t / 9, cam->at(cam->high, x) - 15);
    }

    static std::string num(float v) {
        char b[32];
        std::snprintf(b, sizeof b, "%.3f", v);
        std::string s = b;
        while (s.back() == '0') s.pop_back();
        if (s.back() == '.') s.pop_back();
        return s == "-0" ? "0" : s;
    }

    void triggers() {
        auto color = [&](float x, float y, int channel, RGB c, float opacity, bool blend) {
            add({899, x, y, 0, .5f, .5f, -1, -1, 1, 0,
                "36,1,7," + std::to_string(c.r) + ",8," + std::to_string(c.g) + ",9," + std::to_string(c.b) +
                ",10,0.6,35," + num(opacity) + ",23," + std::to_string(channel) + (blend ? ",17,1" : "")});
        };
        for (size_t i = 1; i < starts.size(); i++) {
            auto& colors = *starts[i].colors;
            float x = starts[i].x;
            color(x, 645, 1000, colors.bg, 1, false);
            color(x, 660, 1001, colors.ground, 1, false);
            color(x, 675, 1009, colors.ground, 1, false);
            for (int k = 0; k < SLOT_COUNT; k++)
                color(x, 690 + k * 15.f, firstChannel + k, colors.slots[k], slotOpacity(plan, k), slotBlending(k));
        }
        // Slow floating: the two groups move against each other and always come back.
        if (plan.motion) every(2.4f, 0, [&](float x, int i) {
            for (int g = 0; g < 2; g++)
                add({901, x, 585.f + g * 15, 0, .5f, .5f, -1, -1, 1, 0,
                    "36,1,28,0,29," + num((i + g) % 2 ? 14 : -14) + ",10,2.35,30,1,85,2,51," + std::to_string(firstGroup + g)});
        });
        if (plan.pulseBpm < 30 || plan.pulseBpm > 400) return;
        size_t section = 0;
        float beat = 60 / plan.pulseBpm;
        every(beat, plan.pulseStart, [&](float x, int) {
            while (section + 1 < starts.size() && starts[section + 1].x <= x) section++;
            RGB g = starts[section].colors->slots[Glow];
            auto up = [](int v) { return std::to_string(std::min(255, v + 90)); };
            for (int k : {int(Glow), int(Edge)})
                add({1006, x, 615 + k * 1.5f, 0, .5f, .5f, -1, -1, 1, 0,
                    "36,1,7," + up(g.r) + ",8," + up(g.g) + ",9," + up(g.b) + ",45,0,46,0.05,47," + num(beat * .7f) +
                    ",51," + std::to_string(firstChannel + k)});
        });
    }

    // Calls f with the place where the player is, every period seconds from start on.
    template <class F>
    void every(float period, float start, F&& f) {
        auto speedOf = [](int id) { switch (id) { case 200: return 251.16f; case 202: return 387.42f; case 203: return 468.f; case 1334: return 576.f; default: return 311.58f; } };
        static constexpr float START[] {311.58f, 251.16f, 387.42f, 468.f, 576.f};
        float speed = START[std::clamp(in.startSpeed, 0, 4)], x = 0, len = in.length();
        size_t next = 0;
        std::vector<LayoutObject const*> portals;
        for (auto o : busy) if (o->kind == Kind::Speed) portals.push_back(o);
        float left = start;     // seconds until the next call
        int count = 0;
        while (x < len) {
            float stop = next < portals.size() ? std::max(x, portals[next]->x) : len;
            float reach = x + left * speed;
            if (reach >= stop) {
                left -= (stop - x) / speed;
                x = stop;
                if (next >= portals.size()) break;
                speed = speedOf(portals[next++]->id);
                continue;
            }
            x = reach;
            left = period;
            f(x, count++);
        }
    }

    // The open sides of the blocks in level coordinates.
    void rims(std::vector<Rim>& list) const {
        auto shown = [&](float x, float y) { return !cam || (y > cam->at(cam->low, x) - 60 && y < cam->at(cam->high, x) + 60); };
        auto put = [&](Point a, Point b, float nx, float ny, float thick, bool ea, bool eb) {
            a = toLevel(a); b = toLevel(b); auto n = turn({nx, ny}, frame_.angle);
            if (std::hypot(b.x - a.x, b.y - a.y) < 6 || !(shown(a.x, a.y) || shown(b.x, b.y) || shown((a.x + b.x) / 2, (a.y + b.y) / 2))) return;
            list.push_back({{a.x, a.y}, {b.x, b.y}, n.x, n.y, thick, ea, eb, frame_.carry});
        };
        for (auto& r : runs) if (!r.ground) {
            float tx = r.ny ? r.len / 2 : 0, ty = r.nx ? r.len / 2 : 0;
            put({r.x - tx, r.y - ty}, {r.x + tx, r.y + ty}, float(r.nx), float(r.ny), r.thick * C, r.a == -1, r.b == -1);
        }
        for (auto& r : ramps) put({r.x1, r.y1}, {r.x2, r.y2}, r.nx, r.ny, 40, false, false);
    }
    void stage(std::vector<Engine> const& others) {
        static Camera const none;
        Stage s(cam ? *cam : none, spare ? *spare : std::vector<int>{}, in.length() + BEYOND);
        std::vector<Rim> list;
        rims(list);
        for (auto& e : others) e.rims(list);
        // A portal stands in a slab that is as deep as the blocks.
        for (auto o : busy) if ((o->kind == Kind::Interactive || o->kind == Kind::Speed) && isPortal(o->id) && o->groups.empty() && seen(o->px, o->py, 60)) {
            float h = (std::clamp(std::max({o->ow, o->oh, o->w, o->h}), 60.f, 90.f) + 8) / 2, w = 17 * o->scale, a = o->rot * 3.14159265f / 180, c = std::cos(a), n = std::sin(a);
            auto q = [&](float u, float v) { return Pen::P{o->px + u * c + v * n, o->py + v * c - u * n}; };
            auto put = [&](Pen::P a, Pen::P b, float u, float v) { list.push_back({a, b, u * c + v * n, v * c - u * n, -1, false, false, ""}); };
            put(q(-w, h), q(w, h), 0, 1); put(q(-w, -h), q(w, -h), 0, -1); put(q(-w, -h), q(-w, h), -1, 0); put(q(w, -h), q(w, h), 1, 0);
        }
        auto p = pen();
        drawDepth(s, p, plan, std::move(list), spots, [this](float x) { return groundSeen(x); });
        for (auto& o : s.finish()) {
            if (out.objects.size() >= maxObjects) { out.truncated = true; return; }
            out.objects.push_back(std::move(o));
        }
    }
    static bool isPortal(int id) {
        switch (id) {
            case 10: case 11: case 12: case 13: case 45: case 46: case 47: case 99: case 101: case 111: case 286: case 287: case 660: case 745: case 747: case 749: case 1331: case 1933: case 2064: case 2902: case 2926: return true;
            default: return false;
        }
    }

    Result run(std::vector<Wall> const& walls) {
        auto groups = group();
        findStarts();
        triggers();
        // First every group finds its shapes, then they are fitted to each other and drawn.
        Shapes all;
        std::vector<Point> open;
        for (auto& g : groups) {
            frame_ = {g.ox, g.oy, g.angle, g.kx, g.ky, 0, {}, {}};
            for (size_t i : g.members) if (in.objects[i].kind == Kind::Slope) {
                auto s = spot(in.objects[i]);
                float l = std::hypot(float(s.w), float(s.h));
                open.push_back(toLevel({(s.l + s.w / 2.f) * C - s.sx * s.h / l * 5, (s.b + s.h / 2.f) * C - s.sy * s.w / l * 5}));
            }
        }
        air = &open;
        frame_ = groups[0];
        scan();
        share(all);
        std::vector<Engine> others;
        others.reserve(groups.size());
        for (size_t g = 1; g < groups.size(); g++) {
            others.push_back(Engine{in, plan, Rng{uint32_t(rng.next() * 1e6f) + uint32_t(g)}, maxObjects, firstChannel, firstGroup, spare});
            auto& e = others.back();
            e.main = false;
            e.index = int(g);
            e.frame_ = std::move(groups[g]);
            e.busy = busy;
            e.air = &open;
            e.scan();
            e.share(all);
            e.busy.clear();
        }
        shapes = &all;
        for (auto& p : all.all()) if (p.group != 0)
            for (int x = int(std::floor(p.l / C)); x <= int(std::floor(p.r / C)); x++) for (int y = int(std::floor(p.b / C)); y <= int(std::floor(p.t / C)); y++)
                if (all.inside({(x + .5f) * C, (y + .5f) * C}, 0, p.carry)) strangers.insert(key(x, y));
        clip();
        blocks();
        corners();
        placeable = runs;
        for (auto& e : others) {
            e.shapes = &all;
            e.maxObjects = maxObjects > out.objects.size() ? maxObjects - out.objects.size() : 0;
            e.carry = e.frame_.carry;
            e.clip();
            e.blocks();
            e.corners();
            out.truncated |= e.out.truncated;
            undrawn.insert(undrawn.end(), e.undrawn.begin(), e.undrawn.end());
            for (auto& o : e.out.objects) { e.putBack(o); if (!unseen(o)) out.objects.push_back(std::move(o)); }
            if (e.frame_.angle != 0) continue;
            if (e.frame_.carry.empty()) for (auto& o : e.bodies) { e.putBack(o); bodies.push_back(o); }
            for (auto& r : e.runs) {
                auto p = e.toLevel({r.x, r.y});
                r.x = p.x; r.y = p.y;
                r.len *= r.ny ? e.frame_.kx : e.frame_.ky;
                r.carry = e.frame_.carry;
                placeable.push_back(std::move(r));
            }
        }
        // A slope that is half inside of a block is still visible, it takes on the colours at least.
        for (size_t i : undrawn) paint(i, Edge, Shade, 5, 1);
        drawWalls(walls);
        // On the last level of saving the background must not be what falls off the end.
        bool scenery = plan.thrift > 3;
        if (scenery) { hazards(); ground(); backdrop(); }
        if (plan.background || !plan.modules.empty()) interactives();
        decorations();
        if (!scenery) { hazards(); backdrop(); }
        echo();
        supports();
        modules();
        if (!scenery) ground();
        frame();
        front();
        if (plan.depth) stage(others);
        std::sort(out.covered.begin(), out.covered.end());
        out.covered.erase(std::unique(out.covered.begin(), out.covered.end()), out.covered.end());
        return std::move(out);
    }
};

} // namespace

Result decorate(Layout const& layout, Plan const& plan, uint32_t seed, size_t maxObjects, int firstChannel, int firstGroup, std::vector<int> const& groups) {
    if (plan.sections.empty() || layout.objects.empty()) return {};
    auto ready = prepare(layout);
    auto& in = ready.layout;
    auto camera = findCamera(layout);
    auto run = [&](Plan const& p) {
        Engine e{in, p, Rng{seed}, maxObjects, firstChannel, firstGroup, &groups};
        e.cam = &camera;
        return e.run(ready.walls);
    };
    auto r = run(plan);
    // Too much for the limit: thin the deco out evenly instead of leaving the end of the level bare.
    Plan lighter = plan;
    for (int i = 0; r.truncated && i < (plan.craft == Craft::None ? 3 : 4); i++) {
        lighter.thrift = i + 1;
        for (auto& m : lighter.modules) m.spacing *= 1.7f;
        if (i == 1) lighter.patterns = {Pattern::Plain};
        if (i == 2) { lighter.texture = 0; lighter.modules.clear(); }
        r = run(lighter);
    }
    // Areas between lines were added for drawing only. The lines themselves are all drawn.
    std::erase_if(r.covered, [&](size_t i) { return i >= layout.objects.size(); });
    std::erase_if(r.painted, [&](Paint const& p) { return p.index >= layout.objects.size(); });
    r.covered.insert(r.covered.end(), ready.lines.begin(), ready.lines.end());
    std::sort(r.covered.begin(), r.covered.end());
    return r;
}

std::string toLevelString(std::vector<Out> const& objs, int firstChannel, int marker, int firstGroup) {
    std::string s;
    s.reserve(objs.size() * 90);
    auto n = [](float v) { return Engine::num(v); };
    for (auto& o : objs) {
        s += "1," + std::to_string(o.id) + ",2," + n(o.x) + ",3," + n(o.y);
        // Mirroring is its own property in GD, not a negative scale.
        if (o.sx < 0) s += ",4,1";
        if (o.rot != 0) s += ",6," + n(std::fmod(o.rot + 720.f, 360.f));
        float sx = std::abs(o.sx), sy = std::abs(o.sy);
        if (sx != 1 || sy != 1) s += ",128," + n(sx) + ",129," + n(sy);
        s += ",24," + std::to_string(o.z) + ",25," + std::to_string(o.zo);
        if (o.slot >= 0) {
            s += ",21," + std::to_string(firstChannel + o.slot) + ",22," + std::to_string(firstChannel + o.detail);
            s += ",121,1,64,1,67,1";    // no hitbox, no fade and enter effects
        }
        if (o.group) s += ",57," + std::to_string(firstGroup + o.group - 1);
        else if (!o.carry.empty()) s += ",57," + o.carry;
        // GD lets some shapes (149, 497, ...) grow and shrink with the music, which tears drawings made of several apart.
        s += ",372,1,61," + std::to_string(marker);
        if (!o.extra.empty()) s += "," + o.extra;
        s += ";";
    }
    return s;
}

} // namespace deco
