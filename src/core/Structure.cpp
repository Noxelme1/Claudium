// Structuring: builds on to the blocks of a layout the way creators do it before they decorate. Thin chains of single
// blocks, columns that leave the screen, steps, ramps and plain outlines, with spikes at their ends. Everything is a normal
// object of the game in its normal colours and stays away from where the player is.
#include "Pen.hpp"
#include <cmath>
#include <map>
#include <set>
#include <unordered_map>

namespace deco {
namespace {

constexpr float C = 30, Q = 7.5f;
constexpr int OPEN = 14;                                            // rows a shape can have, more than a screen

// Full: a whole block. Otherwise a 45 degree slope, named after the corner that is solid.
enum Shape { Full, BR, BL, TL, TR };
enum class Skin { Single, Grid, Brick, Line };          // every block for itself, or joined to one shape
struct Cell { int x, y; bool added; Shape shape; };     // centre in half units
struct Spot { int i, j; Shape shape = Full; };          // column and row, seen from the platform
struct Run { float x, y; int n, dir; };                 // left end and height of an edge, its length in blocks, -1 grows down

bool solidRight(Shape s) { return s == Full || s == BR || s == TR; }
bool solidLeft(Shape s) { return s == Full || s == BL || s == TL; }
bool solidTop(Shape s) { return s == Full || s == TL || s == TR; }
bool solidBottom(Shape s) { return s == Full || s == BL || s == BR; }

struct Mason {
    Layout const& in;
    Plan const& plan;
    Camera cam;
    Rng rng;
    Skin skin = Skin::Single;
    Skin own = Skin::Single;                            // how the blocks of the layout are drawn again, Single: they stay
    int plain = 1;                                      // the single block that looks like those of the layout
    Result out;
    std::vector<Cell> cells;
    std::unordered_map<int64_t, size_t> at;
    struct Leg { float ox, oy, length; };               // outwards, and how long
    std::map<std::pair<int, int>, Leg> legs;            // straight sides of the layout's slopes, by the middle of each block side
    std::vector<uint8_t> taken;                         // 1: a block, 2: too close to something the player uses, +4: a block that is no slope
    int cols = 0, rows = 0;
    float low = 0, right = 0;

    static int64_t key(int x, int y) { return (int64_t(x) << 32) ^ uint32_t(y); }
    Cell const* cell(int x, int y) const { auto p = at.find(key(x, y)); return p == at.end() ? nullptr : &cells[p->second]; }
    void mark(float x0, float y0, float x1, float y1, uint8_t v) {
        // Blocks to the nearest step, so that the place next to one that is off the grid counts as free.
        bool block = (v & 3) == 1; float m = block ? .5f : .01f, M = block ? .5f : .99f;
        int a = std::max(0, int(std::floor(x0 / Q + m))), b = std::min(cols, int(std::floor(x1 / Q + M)));
        int c = std::max(0, int(std::floor((y0 - low) / Q + m))), d = std::min(rows, int(std::floor((y1 - low) / Q + M)));
        for (int x = a; x < b; x++) for (int y = c; y < d; y++) { auto& t = taken[size_t(x) * rows + y]; t = uint8_t(std::max(t & 3, v & 3) | ((t | v) & 4)); }
    }
    int look(float x, float y) const { return raw(x, y) & 3; }
    int raw(float x, float y) const {
        int a = int(std::floor(x / Q)), b = int(std::floor((y - low) / Q));
        return a < 0 || a >= cols || b < 0 || b >= rows ? 0 : taken[size_t(a) * rows + b];
    }
    bool chance(float p) { return rng.next() < p; }
    // Free, and far from the way of the player.
    bool room(float x, float y, float r, float clear) const {
        if (y - r < -1 || std::abs(y - cam.at(cam.path, x)) < clear + r) return false;
        int k = std::max(2, int(std::ceil(2 * r / Q)));
        for (int a = 0; a < k; a++) for (int b = 0; b < k; b++) if (look(x + (a + .5f) * 2 * r / k - r, y + (b + .5f) * 2 * r / k - r)) return false;
        return true;
    }

    // Like placed by hand in the editor: the game's own colours, only without a hitbox.
    Out& emit(int id, float x, float y, float rot = 0, float sx = 1, float sy = 1, bool block = false) {
        Out o; o.id = id; o.x = x; o.y = y; o.rot = rot; o.sx = sx; o.sy = sy;
        o.slot = o.detail = -1; o.z = 1; o.zo = block ? NEW_BLOCK : 2; o.extra = "121,1,64,1,67,1";
        out.objects.push_back(o);
        return out.objects.back();
    }

    // ---- pieces ----
    Run run {};
    float px(float i) const { return run.x + i * C; }
    float py(float j) const { return run.y + run.dir * j * C; }
    bool clear(int i, int j) const { return room(px(i + .5f), py(j + .5f), 15, 27); }

    bool put(int i, int j, Shape f = Full) {
        if (!clear(i, j)) return false;
        if (run.dir > 0 && f != Full) f = f == BR ? TR : f == TR ? BR : f == BL ? TL : BL;
        float x = px(i + .5f), y = py(j + .5f);
        if (skin == Skin::Single) emit(plain, x, y, 0, 1, 1, true);
        else add({int(std::lround(x * 2)), int(std::lround(y * 2)), true, f});
        mark(x - 15, y - 15, x + 15, y + 15, 1);
        return true;
    }
    // All or nothing, half a shape looks broken.
    bool put(std::vector<Spot> const& s) {
        for (auto& c : s) if (!clear(c.i, c.j)) return false;
        for (auto& c : s) put(c.i, c.j, c.shape);
        return !s.empty();
    }
    void add(Cell c) { if (at.emplace(key(c.x, c.y), cells.size()).second) cells.push_back(c); }

    // One spike on the far side of row j - 1. i may be anything between two blocks.
    bool spike(float i, int j, int id) {
        float w = id == 103 ? 20 : id == 392 ? 12.5f : 30, h = id == 8 ? 30 : id == 39 ? 13.5f : id == 103 ? 19 : 12;
        float x = px(i), y = py(float(j)) + run.dir * h / 2;
        for (float u : {-.3f, 0.f, .3f}) if (!room(x + u * w, y, 5.5f, 38 + h / 2)) return false;
        emit(id, x, y, run.dir > 0 ? 0.f : 180.f, 1, 1, true);
        mark(x - w / 2, y - h / 2, x + w / 2, y + h / 2, 1);
        return true;
    }
    // Spikes in different sizes below the blocks i to i + w - 1. How many of the places are used: much.
    void spikes(int i, int j, int w = 1, float much = 1) {
        for (int a = 0; a < w; a++) {
            if (!chance(much)) continue;
            float r = rng.next(), c = i + a + .5f;
            if (r < .45f) spike(c, j, 8);
            else if (r < .75f) spike(c, j, 103);
            else if (r < .9f) spike(c, j, 39);
            else { spike(c - .24f, j, 392); spike(c + .24f, j, 392); }
        }
    }
    bool saw(float i, float j, bool big) {
        int id = big ? 1735 : 1736; float d = big ? 52 : 39, x = px(i), y = py(j);
        if (std::abs(y - cam.at(cam.path, x)) < 50 + d / 2 || y < 5) return false;
        for (int k = 0; k < 8; k++) if (float a = x + std::cos(k * .785f) * d * .45f, b = y + std::sin(k * .785f) * d * .45f; look(a, b) == 2) return false;
        emit(id, x, y, 0, 1, 1, true).zo = NEW_BLOCK;
        mark(x - d * .4f, y - d * .4f, x + d * .4f, y + d * .4f, 1);
        return true;
    }
    // A chain that is fixed to row j - 1 and fades out away from it.
    void chain(float i, int j, int most) {
        float x = px(i); int len = 0; while (len < std::min(3, most) && room(x, py(j + len + .5f), 9, 45)) len++;
        if (!len) return;
        float h = len > 2 ? 69.5f : 34, y = py(float(j)) + run.dir * h / 2;
        emit(len > 2 ? 41 : 110, x, y, run.dir > 0 ? 0.f : 180.f, 1, len == 1 ? .85f : 1.f);
        mark(x - 7, std::min(py(float(j)), y + run.dir * h / 2), x + 7, std::max(py(float(j)), y + run.dir * h / 2), 1);
    }
    void wire(float i, float j0, float j1) { float a = py(j0), b = py(j1); emit(468, px(i), (a + b) / 2, 90, std::abs(a - b) / 30).zo = NEW_BLOCK - 2; }

    // ---- chains of single blocks ----
    // Winds down from column c, between the columns lo and hi.
    void snake(int c, int s, int lo, int hi, int D, bool stands) {
        bool down = stands && D <= 9 && chance(.6f);
        int want = down ? D : std::min(D - 1, 2 + rng.pick(4)), i = c, j = 0;
        if (want < 1) { spikes(c, 0); return; }
        std::vector<Spot> mine; bool open = true;
        auto go = [&](int a, int b) { if (open && put(a, b)) mine.push_back({a, b}); else open = false; return open; };
        while (open && j < want) {
            for (int h = std::min(want - j, 1 + rng.pick(3)); h > 0 && go(i, j); h--) j++;
            if (!open || j >= want || !chance(.75f)) continue;
            int d = chance(.75f) ? s : -s, w = 1 + rng.pick(2);
            if (i + d * w < lo - 1 || i + d * w > hi) { d = -d; if (i + d * w < lo - 1 || i + d * w > hi) continue; }
            for (int a = 1; a <= w; a++) { if (!go(i + d, j - 1)) break; i += d; }
        }
        if (down && open && chance(.5f)) go(i + (chance(.5f) ? 1 : -1), D - 1);
        int end = 0; for (auto& m : mine) end = std::max(end, m.j);
        for (auto& m : mine) spikes(m.i, m.j + 1, 1, m.j == end ? .9f : .35f);
    }
    void blocks(int n, int D, bool stands) {
        int k = std::max(1, int(std::lround(n / 6.f))); bool left = chance(.5f);
        for (int q = 0; q < k; q++, left = !left) {
            int a = q * n / k, b = (q + 1) * n / k, in_ = rng.pick(std::min(2, b - a));
            snake(left ? a + in_ : b - 1 - in_, left ? 1 : -1, a, b, D, stands);
        }
        spikes(0, 0, n, .12f);
    }
    void column(int c, int s, int D, bool stands) {
        int L = stands ? D : std::min(D - 1, 2 + rng.pick(4)), j = 0;
        if (L < 1) { spikes(c, 0); return; }
        while (j < L && put(c, j)) j++;
        if (!j) return;
        if (L > 3 && chance(.5f) && put(c + s, 0)) spikes(c + s, 1, 1, .7f);
        if (j > 4 && chance(.5f)) { int a = 2 + rng.pick(j - 3), d = chance(.5f) ? 1 : -1; if (put(c + d, a)) spikes(c + d, a + 1, 1, .7f); }
        if (j == L && stands) { if (L > 2 && chance(.35f)) put(c + s, L - 1); return; }
        if (chance(.6f) && put(c + s, j - 1)) spikes(c + s, j);
        spikes(c, j);
    }
    void pillars(int n, int D, bool stands) {
        std::vector<int> c;
        if (n < 3) c = {rng.pick(n)};
        else if (n < 6) { c = {chance(.5f) ? rng.pick(2) : n - 1 - rng.pick(2)}; if (n > 3 && chance(.4f)) c = {0, n - 1}; }
        else for (int k = std::max(2, int(std::lround(n / 6.f)) + 1), q = 0; q < k; q++) c.push_back(std::clamp(int(std::lround(q * (n - 1) / float(k - 1))) + (q ? -1 : 1) * rng.pick(2), 0, n - 1));
        for (size_t q = 0; q < c.size(); q++) column(c[q], q + 1 < c.size() || n < 2 ? 1 : -1, D, stands);
        spikes(0, 0, n, .1f);
    }
    // Whole blocks, slabs and small squares on top of each other.
    void mixed(int n, int D, bool) {
        int depth = 0;
        for (int i = 0; i < n; i++) {
            int want = std::min(D - 1, std::clamp(depth + rng.pick(3) - 1, n > 4 ? 0 : 1, 3)); depth = want;
            int j = 0; while (j < want && stack(i, j, j ? .45f : .7f)) j++;
            spikes(i, j, 1, j ? .55f : .12f);
        }
    }
    bool stack(int i, int j, float whole) {
        if (!clear(i, j)) return false;
        if (chance(whole)) return put(i, j);
        float x = px(i + .5f), y = py(j + .5f); bool slabs = chance(.5f);
        for (int b : {-1, 1}) {
            if (slabs || b == 1) emit(plain == 467 ? 662 : 40, x, y + b * 7.5f, 0, 1, 1, true);
            else for (int a : {-1, 1}) emit(plain == 467 ? 661 : 195, x + a * 7.5f, y + b * 7.5f, 0, 1, 1, true);
        }
        mark(x - 15, y - 15, x + 15, y + 15, 1);
        return true;
    }
    void chains(int n, int D, bool) {
        for (int i = rng.pick(std::min(2, n)); i < n; i += 2 + rng.pick(3)) {
            int j = 0;
            if (D > 3 && chance(.35f)) { if (!put(i, 0)) continue; j = 1; if (i + 1 < n && chance(.4f) && put(i + 1, 0)) spikes(i + 1, 1); }
            if (!j && chance(.25f)) spikes(i, 0); else chain(i + .5f, j, D - j);
        }
    }
    void saws(int n, int D, bool) {
        for (int k = std::max(1, int(std::lround(n / 5.f))), q = 0; q < k; q++) {
            int a = q * n / k, c = a + rng.pick(std::max(1, (q + 1) * n / k - a)), j = 0, want = std::min(D - 2, 1 + rng.pick(3));
            while (j < want && put(c, j)) j++;
            if (want > 1 && j == want && chance(.5f)) put(c + (chance(.5f) ? 1 : -1), 0);
            if (!saw(c + .5f, float(j), D - j > 2 && chance(.6f))) { spikes(c, j); continue; }
            if (int far_ = j + 3 + rng.pick(2); far_ < D - 1 && chance(.6f) && saw(c + .5f, float(far_), false)) wire(c + .5f, float(j), float(far_));
        }
        spikes(0, 0, n, .12f);
    }

    // ---- joined shapes ----
    void steps(int n, int D, bool) {
        std::vector<int> h(n); int top = std::min(D - 1, 4), v = std::min(top, rng.pick(2)), up = 1;
        for (int i = 0; i < n; i++) {
            h[i] = v;
            if (chance(.7f)) { if (v >= top || (up > 0 && chance(.25f))) up = -1; else if (v <= 0) up = 1; v = std::clamp(v + up, 0, top); }
            v = std::min(v, n - 1 - i + (n < 4));
        }
        for (int i = 0; i < n; i++) { int j = 0; while (j < h[i] && put(i, j)) j++; h[i] = j; }
        for (int i = 0; i < n; i++) spikes(i, h[i], 1, h[i] && (i == 0 || h[i - 1] <= h[i]) && (i == n - 1 || h[i + 1] <= h[i]) ? .6f : .12f);
    }
    // Wedges with one upright and one sloped side.
    void ramps(int n, int D, bool) {
        for (int a = 0; a < n;) {
            int w = n - a < 8 ? n - a : 4 + rng.pick(3), H = std::min({w, D - 1, 2 + rng.pick(3)}); bool flip = chance(.5f);
            std::vector<Spot> s;
            for (int c = 0; c < H; c++) for (int j = 0; j < H - c; j++) s.push_back({a + (flip ? w - 1 - c : c), j, j < H - c - 1 ? Full : flip ? TR : TL});
            if (H > 0 && put(s)) { if (w - H > 0) spikes(flip ? a : a + H, 0, w - H, .4f); }
            else spikes(a, 0, w, .25f);
            a += w + rng.pick(2);
        }
    }
    void outline(int n, int D, bool stands) {
        if (n > 5) {
            for (int a = rng.pick(2); a < n;) { int w = std::min(n - a, 2 + rng.pick(3)); if (w > 1) leg(a, w, D, stands); a += w + 3 + rng.pick(3); }
        } else leg(0, n, D, stands);
        spikes(0, 0, n, .08f);
    }
    void leg(int a, int w, int D, bool stands) {
        int L = stands ? D : std::min(D - 1, 1 + rng.pick(3)); if (L < 1) { spikes(a, 0, w, .4f); return; }
        int l = L > 1 && chance(.65f) ? chance(.6f) && w > 2 ? 1 : -1 : 0, r = L > 1 && chance(.65f) ? chance(.6f) && w - l > 2 ? 1 : -1 : 0;
        if (!stands) l = std::max(l, 0), r = std::max(r, 0);
        int t = std::min(L - 1, rng.pick(3)), u = std::min(L - 1, rng.pick(3));       // the row where a side moves in or out
        for (int round = 0; round < 2; round++, l = r = 0) {
            std::vector<Spot> s;
            for (int j = 0; j < L; j++) {
                int x0 = a + (j > t ? l : 0), x1 = a + w - (j > u ? r : 0);
                if (l < 0 && j == t) s.push_back({a - 1, j, BR});
                if (r < 0 && j == u) s.push_back({a + w, j, BL});
                for (int i = x0; i < x1; i++) s.push_back({i, j, l > 0 && j == t && i == a ? TR : r > 0 && j == u && i == a + w - 1 ? TL : Full});
            }
            if (!put(s)) continue;
            if (!stands) { int x0 = a + (l > 0), x1 = a + w - (r > 0); spikes(x0, L, x1 - x0, .7f); }
            return;
        }
        spikes(a, 0, w, .4f);
    }
    // A wall with openings that stand on the ground.
    void arches(int n, int D, bool stands) {
        if (!stands || D < 3 || n < 3) return outline(n, D, stands);
        std::set<std::pair<int, int>> hole; std::vector<Spot> s;
        int k = std::max(1, int(std::lround((n - 1) / 4.5f)));
        for (int q = 0; q < k; q++) {
            int a = q * (n - 1) / k + 1, b = (q + 1) * (n - 1) / k; if (b <= a) continue;      // openings between the posts
            int w = b - a, H = std::clamp(D - 1 - rng.pick(3), 2, 6), top = D - H;
            if (w > 3 && chance(.5f)) { a++; w--; }
            bool round = w > 1 && H > w / 2 + 1;
            for (int i = 0; i < w; i++) for (int j = top; j < D; j++) {
                if (round && j == top && (i == 0 || i == w - 1)) { s.push_back({a + i, j, i ? TR : TL}); }
                hole.insert({a + i, j});
            }
            if (top > 3 && chance(.6f)) for (int i = 0; i < w; i++) hole.insert({a + i, top - 2});
        }
        for (int i = 0; i < n; i++) for (int j = 0; j < D; j++) if (!hole.count({i, j})) s.push_back({i, j});
        if (!put(s)) outline(n, D, stands);
    }
    void bricks(int n, int D, bool stands) {
        for (int k = std::max(1, int(std::lround(n / 7.f))), q = 0; q < k; q++) {
            int a = q * n / k, b = (q + 1) * n / k, w = std::min(b - a, 1 + rng.pick(3)), c = a + rng.pick(b - a - w + 1);
            if (b - a > w + 1 && D > 2) for (int i = std::max(a, c - 1 - rng.pick(2)); i < std::min(b, c + w + 1 + rng.pick(2)); i++) put(i, 0);
            int L = stands ? D : std::min(D - 1, 2 + rng.pick(3));
            for (int i = c; i < c + w; i++) { int j = 0, e = stands ? D : L - (w > 1 ? rng.pick(2) : 0); while (j < e && (look(px(i + .5f), py(j + .5f)) == 1 || put(i, j))) j++; if (!stands) spikes(i, j, 1, .7f); }
            if (stands && D > 3 && chance(.5f)) for (int i : {c - 1, c + w}) put(i, D - 1);
        }
        spikes(0, 0, n, .12f);
    }

    void grow(int n, int D, bool stands) {
        if (D < 1) return;
        if (D < 2 && !stands) return spikes(0, 0, n, .35f);
        switch (plan.build) {
            case Build::Blocks: return blocks(n, D, stands);
            case Build::Pillars: return pillars(n, D, stands);
            case Build::Steps: return steps(n, D, stands);
            case Build::Slopes: return ramps(n, D, stands);
            case Build::Outline: return outline(n, D, stands);
            case Build::Arches: return arches(n, D, stands);
            case Build::Bricks: return bricks(n, D, stands);
            case Build::Chains: return chains(n, D, stands);
            case Build::Saws: return saws(n, D, stands);
            case Build::Mixed: return mixed(n, D, stands);
            case Build::None: break;
        }
    }

    // ---- standing free, from the edge of the screen towards the player ----
    void tower(int D) {
        int s = chance(.5f) ? 1 : -1, j = 0;
        switch (plan.build) {
            case Build::Chains: {       // hangs in the air, the chains lead away from the player
                int w = 1 + rng.pick(3); spikes(0, D, 0);
                for (int i = 0; i < w; i++) if (!put(i, D - 1)) { w = i; break; }
                if (!w) return;
                spikes(0, D, w, .8f);
                run.y = py(float(D - 1)); run.dir = -run.dir; chain(.5f, 0, 3); if (w > 2) chain(w - .5f, 0, 3); run.dir = -run.dir;
                return;
            }
            case Build::Outline: case Build::Arches: case Build::Bricks: {
                int w = 2 + rng.pick(2), cut = skin == Skin::Line && D > 2 && chance(.6f) ? D - 2 - rng.pick(2) : 99; std::vector<Spot> t;
                for (j = 0; j < D; j++) for (int i = 0; i < w; i++) if (j <= cut || i) t.push_back({i, j, j == cut && !i ? TR : Full});
                if (put(t)) spikes(cut < D - 1, D, w - (cut < D - 1), .85f);
                return;
            }
            case Build::Steps: {
                int w = 2 + rng.pick(2), e = D;
                for (int i = 0; i < w; i++) { j = 0; while (j < e && put(s > 0 ? i : w - 1 - i, j)) j++; spikes(s > 0 ? i : w - 1 - i, j, 1, .6f); e = std::max(1, e - 1 - rng.pick(2)); }
                return;
            }
            case Build::Slopes: {
                int w = std::min(D, 2 + rng.pick(2)); std::vector<Spot> t;
                for (int i = 0; i < w; i++) for (j = 0; j < D - i; j++) t.push_back({s > 0 ? i : w - 1 - i, j, j == D - i - 1 ? s > 0 ? TL : TR : Full});
                put(t); return;
            }
            default: break;
        }
        while (j < D && (plan.build == Build::Mixed ? stack(0, j, .7f) : put(0, j))) j++;
        if (!j) return;
        if (j > 4 && chance(.4f)) if (int a = 1 + rng.pick(j - 3); put(-s, a)) spikes(-s, a + 1, 1, .7f);
        if (plan.build == Build::Saws && saw(.5f, float(j), true)) return;
        if (chance(.7f) && put(s, j - 1)) { spikes(s, j); if (chance(.3f) && put(2 * s, j - 1)) spikes(2 * s, j); }
        spikes(0, j);
    }
    void towers() {
        for (int dir : {-1, 1}) for (float x = 240 + rng.pick(6) * C; x < right;) {
            float mid = x + 30, edge = dir < 0 ? std::ceil(cam.at(cam.high, mid) / C) * C + C : std::max(0.f, std::floor(cam.at(cam.low, mid) / C) * C - C);
            float hi = -1e6f, lo = 1e6f; bool guess = false;
            for (float u = x - 105; u <= x + 165; u += 30) {
                float p = cam.at(cam.path, u); hi = std::max(hi, p); lo = std::min(lo, p);
                guess |= dir < 0 ? cam.at(cam.floor, u) < -1e5f : cam.at(cam.roof, u) > 1e5f;
            }
            float tip = dir < 0 ? hi + 105 : lo - 105;
            // Where the player jumps, everything above a block could be the way.
            if (dir < 0 && !guess && cam.at(cam.roof, mid) > 1e5f) for (float u = x - 75; u <= x + 135; u += 15) for (float y = edge; y > tip - 165; y -= 15) if (look(u, y)) { tip = std::max(tip, y + 165); break; }
            int D = int(std::floor((edge - tip) * -dir / C)) - rng.pick(3);
            bool ok = !guess && D > 1 && D < 17;
            for (float u = x - 52; ok && u < x + 112; u += 15) for (int j = 0; ok && j < D * 2 + 3; j++) ok = !look(u, edge + dir * (j * 15 + 7.f));
            if (!ok) { x += 60; continue; }
            run = {x, edge, 2, dir};
            tower(D);
            x += chance(.35f) ? 90 : 150 + rng.pick(6) * C;
        }
    }

    // ---- the layout ----
    // Nobody has played the level yet and the guess lies where there is nothing to do, but on top of the blocks above there is:
    // that is where the player walks.
    void rethink() {
        int n = int(cam.path.size()); if (cam.roof.empty() || cam.shift) return;
        std::vector<std::vector<float>> things(n), tops(n);
        for (auto& o : in.objects) {
            if (o.kind == Kind::Hazard || o.kind == Kind::Interactive) { if (int c = int(o.x / C); c >= 0 && c < n) things[c].push_back(o.y); }
            else if (o.kind == Kind::Solid) for (int c = std::max(0, int((o.x - o.w / 2 + 4) / C)); c <= std::min(n - 1, int((o.x + o.w / 2 - 4) / C)); c++) tops[c].push_back(o.y + o.h / 2);
        }
        auto play = [&](int c, float a, float b) { for (int i = std::max(0, c - 7); i <= std::min(n - 1, c + 7); i++) for (float y : things[i]) if (y > a && y < b) return true; return false; };
        std::vector<float> path = cam.path; int last = -99;
        for (int c = 0; c < n; c++) {
            if (cam.roof[c] < 1e5f || play(c, cam.path[c] - 30, cam.path[c] + 75)) { last = -99; continue; }
            float best = 1e6f; for (float t : tops[c]) if (t > cam.path[c] + 15 && t < best && !look(c * C + 15, t + 4) && play(c, t - 2, t + 75)) best = t;
            if (best > 1e5f) continue;
            path[c] = best + 15;
            if (c - last < 12) for (int i = last + 1; i < c; i++) path[i] = path[last] + (path[c] - path[last]) * (i - last) / float(c - last);
            last = c;
        }
        cam.path = path;
    }
    // Which block the layout is made of.
    void material() {
        int count[4] {};
        for (auto& o : in.objects) if (o.kind == Kind::Solid) {
            int i = o.id;
            if (i == 1) count[0]++; else if ((i > 1 && i < 8) || i == 83) count[1]++; else if (i > 115 && i < 123) count[2]++; else if (i > 466 && i < 476) count[3]++;
        }
        static constexpr int ID[] {1, 83, 116, 467};
        plain = ID[std::max_element(count, count + 4) - count];
        own = skin == Skin::Single && plain == 467 ? Skin::Line : skin;     // open outlines get closed, or the new blocks would float
    }
    void read() {
        float top = 300; low = 0;
        for (auto& o : in.objects) { right = std::max(right, o.x + o.w / 2); top = std::max(top, o.y + o.h / 2); low = std::min(low, o.y - o.h / 2); }
        low = std::max(low, -3000.f) - 30; top = std::min(top, 30000.f) + C * (OPEN + 8); right = std::min(right, 400000.f);
        cols = int(right / Q) + 24; rows = int((top - low) / Q) + 8; taken.assign(size_t(cols) * rows, 0);
        for (size_t i = 0; i < in.objects.size(); i++) {
            auto& o = in.objects[i];
            float x0 = o.x - o.w / 2, x1 = o.x + o.w / 2, y0 = o.y - o.h / 2, y1 = o.y + o.h / 2;
            bool block = o.kind == Kind::Solid || (o.kind == Kind::Filler && !o.ramp), ramp = o.kind == Kind::Slope || o.ramp;
            if (!block && !ramp) {
                if (o.kind == Kind::Hazard) mark(x0 - 8, y0 - 15, x1 + 8, y1 + 15, 2);
                if (o.kind == Kind::Interactive || o.kind == Kind::Speed) mark(x0 - 30, y0 - 30, x1 + 30, y1 + 30, 2);
                continue;
            }
            mark(x0, y0, x1, y1, block ? 5 : 1);
        }
        for (size_t i = 0; i < in.objects.size(); i++) {
            auto& o = in.objects[i];
            float x0 = o.x - o.w / 2, x1 = o.x + o.w / 2, y0 = o.y - o.h / 2, y1 = o.y + o.h / 2;
            bool block = o.kind == Kind::Solid || (o.kind == Kind::Filler && !o.ramp), ramp = o.kind == Kind::Slope || o.ramp;
            if (!block && !ramp) continue;
            bool straight = std::abs(std::remainder(o.rot, 90.f)) < .1f && !o.warped, still = o.groups.empty();
            if (ramp && straight && o.w > 4 && o.h > 4) {
                int cx = o.flipX ? -1 : 1, cy = o.flipY ? 1 : -1;
                for (int q = (int(std::lround(o.rot / 90)) % 4 + 4) % 4; q > 0; q--) { int t = cx; cx = cy; cy = -t; }
                auto is = [](float v, float w) { return std::abs(v - w) < 1; };
                bool steep = is(o.w, 30) && is(o.h, 60), flat = is(o.w, 60) && is(o.h, 30), fits = steep || flat || (is(o.w, 30) && is(o.h, 30));
                // One of an odd size that touches no block is only a line in the layout and stays that.
                bool part = fits;
                for (float y = y0 + 4; y < y1; y += 8) part |= (raw((cx > 0 ? x1 : x0) + cx * 4, y) & 4) != 0;
                for (float x = x0 + 4; x < x1; x += 8) part |= (raw(x, (cy > 0 ? y1 : y0) + cy * 4) & 4) != 0;
                still = still && part;
                for (float y = y0; y < y1 - 1; y += 30) { float l = std::min(30.f, y1 - y); legs[{int(std::lround((cx > 0 ? x1 : x0) * 2)), int(std::lround((y + l / 2) * 2))}] = {float(cx), 0, still ? l : 0}; }
                for (float x = x0; x < x1 - 1; x += 30) { float l = std::min(30.f, x1 - x); legs[{int(std::lround((x + l / 2) * 2)), int(std::lround((cy > 0 ? y1 : y0) * 2))}] = {0, float(cy), still ? l : 0}; }
                // The same material as the blocks next to it.
                if (own != Skin::Single && still && fits) {
                    int q = cx > 0 ? cy < 0 ? 0 : 3 : cy < 0 ? 1 : 2, half = steep || flat;       // the solid corner: lower right, lower left, upper left, upper right
                    bool mirror = half && (q % 2 == 1) != steep;
                    float rot = !half ? q * 90.f : flat ? q / 2 * 180.f : q == 0 || q == 3 ? 270.f : 90.f;
                    static constexpr int RAMP[][2] {{289, 291}, {315, 317}, {1338, 1339}};
                    emit(RAMP[own == Skin::Grid ? 0 : own == Skin::Brick ? 1 : 2][half], o.x, o.y, rot, mirror ? -1.f : 1.f).zo = NEW_BLOCK - 1;
                    out.covered.push_back(i);
                }
            }
            auto whole = [](float v) { float n = v / C; return n > .97f && n < 40 && std::abs(n - std::round(n)) < .03f; };
            if (own == Skin::Single || !block || !straight || !still || !whole(o.w) || !whole(o.h)) continue;
            out.covered.push_back(i);
            int w = int(std::lround(o.w / C)), h = int(std::lround(o.h / C));
            for (int a = 0; a < w; a++) for (int b = 0; b < h; b++) add({int(std::lround((x0 + a * C + 15) * 2)), int(std::lround((y0 + b * C + 15) * 2)), false, Full});
        }
    }

    // Lower and upper edges that face away from the player.
    void edges() {
        struct Side { float a, b, y; int dir; };
        std::vector<Side> s;
        for (auto& o : in.objects) {
            if (o.kind != Kind::Solid && (o.kind != Kind::Filler || o.ramp)) continue;
            if (!o.groups.empty() || o.w < 14 || std::abs(std::remainder(o.rot, 90.f)) > .1f) continue;
            for (int dir : {-1, 1}) {
                float y = o.y + dir * o.h / 2;
                for (float x = o.x - o.w / 2; x < o.x + o.w / 2 - 1; x += 15) if (!look(x + 4, y + dir * 4) && !look(x + 11, y + dir * 4) && y > 20) s.push_back({x, x + 15, y, dir});
            }
        }
        std::sort(s.begin(), s.end(), [](Side const& p, Side const& q) { return std::tie(p.dir, p.y, p.a) < std::tie(q.dir, q.y, q.a); });
        std::vector<Side> runs;
        for (auto& e : s) {
            if (!runs.empty() && runs.back().dir == e.dir && std::abs(runs.back().y - e.y) < .5f && e.a < runs.back().b + 1) runs.back().b = std::max(runs.back().b, e.b);
            else runs.push_back(e);
        }
        std::sort(runs.begin(), runs.end(), [](Side const& p, Side const& q) { return std::tie(p.a, p.y, p.dir) < std::tie(q.a, q.y, q.dir); });
        for (auto& r : runs) {
            int n = int((r.b - r.a + 1) / C); if (n < 1) continue;
            float x0 = n * C > r.b - r.a - 1 ? r.a : r.a + (r.b - r.a - n * C) / 2;
            int want = plan.build == Build::Outline || plan.build == Build::Arches ? 24 : 12;
            int k = std::max(1, int(std::lround(n / float(want))));
            for (int q = 0, i = 0; q < k; q++) {
                int e = q == k - 1 ? n : std::clamp(int(std::lround((q + 1) * n / float(k))) + rng.pick(3) - 1, i + 1, n);
                run = {x0 + i * C, r.y, e - i, r.dir}; i = e;
                bool away = true; int known = 0;
                for (float f : {.02f, .25f, .5f, .75f, .98f}) {
                    float x = px(run.n * f), path = cam.at(cam.path, x);
                    away = away && (r.dir > 0 ? r.y > cam.at(cam.roof, x) : r.y < cam.at(cam.floor, x));
                    if (look(x, path) == 1) continue;     // in a block the way is only a guess
                    known++; away = away && (r.dir > 0 ? path < r.y - 10 : path > r.y + 10);
                }
                if (!away || known < 2) continue;
                // At its ends the player may still be on the way down.
                auto deep = [&](int c) { int d = 0; while (d < OPEN && room(px(c + .5f), py(d + .5f), 15, 27)) d++; return d; };
                while (run.n > 2 && deep(0) < 2) { run.x += C; run.n--; }
                while (run.n > 2 && deep(run.n - 1) < 2) run.n--;
                int D = OPEN; bool stands = false;
                for (int c = 0; c < run.n; c++) if (int d = deep(c); d < D) {
                    float x = px(c + .5f), y = py(d + .5f);
                    D = d; stands = d && look(x, y) != 2 && (y < 14 || look(x, y) == 1);
                }
                // Not further than the screen.
                float mid = px(run.n / 2.f), end = r.dir > 0 ? cam.at(cam.high, mid) + 60 : cam.at(cam.low, mid) - 60;
                int seen = std::max(0, int(std::ceil((end - r.y) * r.dir / C)));
                if (seen < D) { D = seen; stands = true; }      // its end is never on screen
                grow(run.n, D, stands);
            }
        }
    }

    // ---- drawing ----
    void draw() {
        if (own == Skin::Single) return;
        std::map<std::pair<int, int>, std::vector<size_t>> buckets;
        for (size_t i = 0; i < cells.size(); i++) if (!cells[i].added) for (int a : {-29, 29}) for (int b : {-29, 29}) buckets[{(cells[i].x + a) / 60, (cells[i].y + b) / 60}].push_back(i);
        auto joined = [&](Cell const& c, int dx, int dy) {      // does the shape go on there?
            auto n = cell(c.x + dx * 60, c.y + dy * 60);
            return n && (dx > 0 ? solidLeft(n->shape) : dx < 0 ? solidRight(n->shape) : dy > 0 ? solidBottom(n->shape) : solidTop(n->shape));
        };
        auto needs = [&](Cell const& c, int dx, int dy) {
            if (!(dx > 0 ? solidRight(c.shape) : dx < 0 ? solidLeft(c.shape) : dy > 0 ? solidTop(c.shape) : solidBottom(c.shape)) || joined(c, dx, dy)) return false;
            return !(dy < 0 && c.y < 31) && !legs.count({c.x + dx * 30, c.y + dy * 30});       // the ground, a slope
        };
        // Sides of slopes that lie open.
        for (auto& [p, l] : legs) {
            float x = p.first / 2.f, y = p.second / 2.f;
            if (l.length && !(l.oy < 0 && y < 2) && look(x + l.ox * 4, y + l.oy * 4) != 1) emit(468, x - l.ox * .75f, y - l.oy * .75f, l.ox ? 90.f : 0.f, l.length / 30);
        }
        static constexpr int DX[] {0, 1, 0, -1}, DY[] {1, 0, -1, 0}, CX[] {-1, 1, 1, -1}, CY[] {1, 1, -1, -1};
        for (auto& c : cells) {
            float x = c.x / 2.f, y = c.y / 2.f;
            auto line = [&](int k) { emit(468, x + DX[k] * 14.25f, y + DY[k] * 14.25f, k % 2 * 90.f); };
            bool e[4] {needs(c, 0, 1), needs(c, 1, 0), needs(c, 0, -1), needs(c, -1, 0)};      // clockwise from the top
            if (c.shape != Full) {
                emit(own == Skin::Grid ? 289 : own == Skin::Brick ? 315 : 1338, x, y, (c.shape - 1) * 90.f, 1, 1, own != Skin::Line);
                for (int k = 0; k < 4; k++) if (e[k]) line(k);
                continue;
            }
            // Blocks that overlap each other off the grid are one body, a side may end halfway.
            if (!c.added) for (int q = 0; q < 4; q++) if (e[q]) {
                int dx = DX[q], dy = DY[q]; bool in_[2];
                for (int half : {0, 1}) { int ex = c.x + dx * 30 + dy * (half ? 15 : -15), ey = c.y + dy * 30 + dx * (half ? 15 : -15); in_[half] = false;
                    if (auto b = buckets.find({ex / 60, ey / 60}); b != buckets.end()) for (size_t p : b->second) in_[half] |= std::abs(cells[p].x - ex) < 28 && std::abs(cells[p].y - ey) < 28; }
                if (!in_[0] && !in_[1]) continue;
                e[q] = false;
                if (in_[0] != in_[1]) { float o = in_[0] ? 7.5f : -7.5f; emit(468, x + dx * 14.25f + dy * o, y + dy * 14.25f + dx * o, q % 2 * 90.f, .5f); }
            }
            // The texture is never turned, so it goes on from block to block. The lines lie on top of it.
            if (own != Skin::Line) emit(own == Skin::Grid ? 5 : 120, x, y, 0, 1, 1, c.added).zo = c.added ? NEW_BLOCK : NEW_BLOCK - 1;
            int n = e[0] + e[1] + e[2] + e[3];
            auto find = [&](auto f) { for (int q = 0; q < 4; q++) if (f(q)) return q; return 0; };
            if (n == 4) emit(467, x, y);
            else if (n == 3) emit(470, x, y, (find([&](int q) { return !e[q]; }) + 2) % 4 * 90.f);      // open at the bottom
            else if (n == 2 && e[0] != e[2]) emit(469, x, y, find([&](int q) { return e[q] && e[(q + 3) % 4]; }) * 90.f);       // top and left
            else for (int k = 0; k < 4; k++) if (e[k]) line(k);
            // Where an inner corner of the shape is, the lines of the neighbours need to meet.
            for (int k = 0; k < 4; k++) if (!e[k] && !e[(k + 3) % 4] && joined(c, CX[k], 0) && joined(c, 0, CY[k]) && !cell(c.x + CX[k] * 60, c.y + CY[k] * 60) && look(x + CX[k] * 19, y + CY[k] * 19) != 1) emit(472, x, y, k * 90.f);
        }
        if (skin == Skin::Line) fills();
    }
    // The outlines are open. So that deco knows what is block there, invisible ones fill them, as few as possible.
    void fills() {
        auto hidden = [&](int id, float x, float y, float rot, float sx, float sy) { emit(id, x, y, rot, sx, sy, true).extra += ",135,1"; };
        for (auto& c : cells) if (c.added && c.shape != Full) hidden(1747, c.x / 2.f, c.y / 2.f, (c.shape - 1) * 90.f, 1, 1);
        std::vector<std::pair<int, int>> full;
        for (auto& c : cells) if (c.added && c.shape == Full) full.push_back({c.y, c.x});
        std::sort(full.begin(), full.end());
        struct Box { int a, b, y0, y1; };
        std::vector<Box> boxes; std::map<std::tuple<int, int, int>, size_t> above;
        for (size_t i = 0; i < full.size();) {
            size_t e = i + 1; while (e < full.size() && full[e].first == full[i].first && full[e].second == full[e - 1].second + 60 && e - i < 12) e++;
            int a = full[i].second, b = full[e - 1].second, y = full[i].first;
            if (auto f = above.find({a, b, y - 60}); f != above.end() && boxes[f->second].y1 - boxes[f->second].y0 < 600) { size_t k = f->second; boxes[k].y1 = y; above.erase(f); above[{a, b, y}] = k; }
            else { above[{a, b, y}] = boxes.size(); boxes.push_back({a, b, y, y}); }
            i = e;
        }
        for (auto& b : boxes) hidden(211, (b.a + b.b) / 4.f, (b.y0 + b.y1) / 4.f, 0, (b.b - b.a) / 60.f + 1, (b.y1 - b.y0) / 60.f + 1);
    }
};

Skin skinOf(Build b) {
    switch (b) {
        case Build::Steps: case Build::Slopes: return Skin::Grid;
        case Build::Bricks: return Skin::Brick;
        case Build::Outline: case Build::Arches: return Skin::Line;
        default: return Skin::Single;
    }
}

} // namespace

Result buildStructure(Layout const& layout, Plan const& plan, uint32_t seed, size_t maxObjects) {
    auto camera = findCamera(layout);
    Mason m {layout, plan, camera, Rng{seed}, skinOf(plan.build)};
    m.material();
    m.read();
    m.rethink();
    m.edges();
    m.towers();
    m.draw();
    auto r = std::move(m.out);
    std::sort(r.covered.begin(), r.covered.end());
    if (r.objects.size() > maxObjects) { r.objects.resize(maxObjects); r.truncated = true; }
    return r;
}

} // namespace deco
