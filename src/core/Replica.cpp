// Block designs and backgrounds modelled on single famous levels. Each one changes from part to part like the original.
// Colours: Fill black, Texture dim bricks, Edge outline, Shade light inside of the blocks, Main the loud colour,
// Detail hot, Accent sparks, Far and Near walls in the back, CapTop and CapDark lines, Frame black.
#include "Pen.hpp"
#include <map>
#include <set>

namespace deco {
namespace {

int hash(int a, int b) { unsigned h = unsigned(a) * 374761393u + unsigned(b) * 668265263u; h = (h ^ (h >> 13)) * 1274126177u; return int((h ^ (h >> 16)) & 0x7fffffff); }

// A block and how many blocks of the same shape lie next to it in every direction.
struct Tile { float x, y; int l, r, u, d, col, row, notch = 0; bool cut = false, corner = true; int deep = 0; int seed() const { return hash(int(std::floor(x / 30)), int(std::floor(y / 30))); } int depth() const { return std::min({l, r, u, d}); } };

struct Brush {
    Pen& p;
    int z = 5;
    std::set<std::pair<int, int>> taken {};             // quarters of all blocks that get a design
    mutable std::set<std::pair<int, int>> fields {};    // squares that are drawn already

    static std::pair<int, int> quarter(float x, float y) { return {int(std::floor(x / 15)), int(std::floor(y / 15))}; }
    // From the middle of a block to the outline, where no other block follows.
    void stub(Tile const& t, int dx, int dy, float w, int slot, int zo) const {
        float o = 14;
        auto free = [&](float d) { float x = t.x + dx * d, y = t.y + dy * d; return p.solid(x + dy * w / 2, y + dx * w / 2) && p.solid(x - dy * w / 2, y - dx * w / 2) && (d < 15 || !taken.count(quarter(x, y))); };
        if (!free(o)) return;
        while (o < 60 && free(o + 1)) o++;
        rect(t.x + dx * o / 2, t.y + dy * o / 2, dx ? o : w, dx ? w : o, slot, zo);
    }

    void rect(float x, float y, float w, float h, int slot, int zo, float rot = 0) const { p.rect(x, y, w, h, slot, z, zo, rot); }
    void line(float x1, float y1, float x2, float y2, float w, int slot, int zo) const { rect((x1 + x2) / 2, (y1 + y2) / 2, std::hypot(x2 - x1, y2 - y1), w, slot, zo, -std::atan2(y2 - y1, x2 - x1) * 57.29578f); }
    void box(float x, float y, float w, float h, float t, int slot, int zo) const {
        rect(x, y + h / 2 - t / 2, w, t, slot, zo); rect(x, y - h / 2 + t / 2, w, t, slot, zo);
        rect(x - w / 2 + t / 2, y, t, h - t * 2, slot, zo); rect(x + w / 2 - t / 2, y, t, h - t * 2, slot, zo);
    }
    void glow(float x, float y, float d, int slot, int zo) const { p.put(1886, x, y, 0, d / 42, d / 42, slot, slot, z, zo); }
    // Triangle with its right angle in the corner (cx, cy), each -1 or 1.
    void half(float x, float y, float w, float h, int cx, int cy, int slot, int zo) const {
        float rot = cy < 0 ? (cx > 0 ? 0.f : 90.f) : (cx < 0 ? 180.f : 270.f); bool t = rot == 90 || rot == 270;
        p.put(693, x, y, rot, (t ? h : w) / 30, (t ? w : h) / 30, slot, slot, z, zo);
    }
    void tri(float x, float y, float w, float h, float rot, int slot, int zo) const { p.put(3034, x, y, rot, w / 30, h / 30, slot, slot, z, zo); }
    // Joints of an irregular brick wall.
    void bricks(Tile const& t, int slot, int zo) const {
        float o = t.row & 1 ? 5.f : -5.f;
        rect(t.x, t.y - 14.4f, 30, 1.2f, slot, zo); rect(t.x, t.y + .6f, 30, 1.2f, slot, zo);
        rect(t.x + (t.col & 1 ? 9 : -6) + o * .4f, t.y + 7.5f, 1.2f, 13.5f, slot, zo); rect(t.x + (t.col & 1 ? -4 : 11) - o * .4f, t.y - 7, 1.2f, 13.5f, slot, zo);
    }
    // Links seen from the front and from the side in turn.
    void chain(float x, float from, float to, int slot, int zo) const {
        int i = 0;
        for (float y = std::min(from, to) + 6; y < std::max(from, to); y += 10.5f, i++) if (i % 2) rect(x, y, 2.4f, 12, slot, zo); else for (int s : {-1, 1}) rect(x + s * 3.2f, y, 2, 13, slot, zo);
    }
    // A black cogwheel with a burning rim and a coloured disc.
    void gear(float x, float y, float d, int zo) const {
        glow(x, y, d * 1.75f, Light, zo);
        p.put(676, x, y, 0, d / 51, d / 51, Main, Frame, z, zo + 1);
        p.disc(x, y, d * .7f, Frame, z, zo + 2); p.disc(x, y, d * .6f, Main, z, zo + 3); p.disc(x, y, d * .2f, CapDark, z, zo + 4);
    }
    // Black weeds with red shoots between them, along the floor and hanging from the ceiling.
    void weeds(float x, float base, float up, int i, float amount = 1) const {
        int h = hash(i, up > 0 ? 3 : 8);
        static constexpr int ID[] {128, 123, 124, 128, 125}; static constexpr float H[] {46, 30, 31, 46, 30};
        int k = h % 5; float s = (.72f + h / 7 % 5 * .07f) * amount;
        p.put(ID[k], x, base + up * (H[k] * s / 2 - 3), up > 0 ? 0.f : 180.f, h & 64 ? -s : s, s, Frame, Frame, z, 8);
        if (h / 11 % 2) p.put(126, x + 13, base + up * 7, up > 0 ? 0.f : 180.f, h & 32 ? -.9f : .9f, .9f, Frame, Frame, z, 8);
        for (int j = 0; j < 3; j++) { float g = 7.f + (h >> (j * 2) & 3) * 3; tri(x - 9 + j * 9, base + up * g / 2, 9, g, up > 0 ? 0.f : 180.f, Frame, 7); }
        if (h / 13 % 3 == 0) { float g = 20.f + h / 17 % 3 * 7; tri(x + 5, base + up * g / 2, g * .55f, g, up > 0 ? 0.f : 180.f, Main, 6); }
    }

    // ---- Bloodbath ----
    // Black, light falls in from the outline, a network of joints and bars runs through the inside.
    void network(Tile const& t) const {
        auto wire = [&](int col, int row, bool across) { return hash(col * 2 + across, row) % 100 < 58; };
        int n = 0;
        if (t.r && wire(t.col, t.row, true)) { rect(t.x + 15, t.y, 30, 3.4f, Main, 6); n++; }
        if (t.u && wire(t.col, t.row, false)) { rect(t.x, t.y + 15, 3.4f, 30, Main, 6); n++; }
        if (t.l && wire(t.col - 1, t.row, true)) n++;
        if (t.d && wire(t.col, t.row - 1, false)) n++;
        if (n) { bool big = hash(t.col, t.row * 3 + 1) % 4 == 0; float s = big ? 23.f : 11.5f; rect(t.x, t.y, s, s, Main, 7); }
    }
    void redBrick(Tile const& t, int zo) const {
        rect(t.x, t.y, 30, 30, Main, zo); box(t.x, t.y, 30, 30, 1.6f, Detail, zo + 1);
        rect(t.x, t.y + 5, 27, 1.4f, CapDark, zo + 1); rect(t.x, t.y - 6, 27, 1.4f, CapDark, zo + 1);
        int s = t.col & 1 ? 1 : -1; rect(t.x + s * 5, t.y - .5f, 1.4f, 10, CapDark, zo + 1); rect(t.x - s * 5, t.y - 11, 1.4f, 9, CapDark, zo + 1); rect(t.x - s * 7, t.y + 10, 1.4f, 9, CapDark, zo + 1);
    }
    // Glowing brick ends with four rails between them.
    void rails(Tile const& t) const {
        bool row = !t.u && !t.d, column = !t.l && !t.r;
        if (column && !row) {
            if (!t.u || !t.d || t.u % 4 == 0) return redBrick(t, 4);
            for (float o : {-10.f, -3.5f, 3.5f, 10.f}) rect(t.x + o, t.y, 1.4f, 30, Main, 5);
        } else if (!t.u || !t.d) {
            if (!t.l || !t.r || (t.l % 4 == 0 && t.r > 1)) return redBrick(t, 4);
            for (float o : {-10.f, -3.5f, 3.5f, 10.f}) rect(t.x, t.y + o, 30, 1.4f, Main, 5);
        } else bricks(t, Texture, 4);
    }
    // Framed squares at the corners, a wall that fades inwards and burning facets in the middle.
    void pillar(Tile const& t) const {
        bool flat = !t.u || !t.d, side = !t.l || !t.r;
        if (flat && (side || (t.l % 5 == 0 && t.r > 2))) {
            p.fade(t.x, t.y - 15, 28, 28, CapDark, z, 4); box(t.x, t.y, 30, 30, 1.5f, Main, 7); box(t.x, t.y, 23, 23, 1.6f, Frame, 6);
            return;
        }
        if (flat) { rect(t.x, t.y + (t.u ? 1 : -1) * 13.5f, 30, 1.3f, CapDark, 6); rect(t.x + (t.col & 1 ? 8 : -8), t.y, 15, 11, Texture, 4); bricks(t, CapDark, 5); return; }
        if (side) {
            int s = t.l ? 1 : -1;
            rect(t.x + s * 6, t.y + (t.row & 1 ? 7 : -7), 17, 13, Texture, 4); bricks(t, CapDark, 5);
            p.put(1011, t.x - s * 4, t.y, s > 0 ? 90.f : 270.f, 1, 22 / 30.f, Frame, Frame, z, 6);
            return;
        }
        if (t.cut) { bricks(t, CapDark, 4); return; }
        int w = t.l + t.r - 1, at = t.l - 1, k = (t.u - 1) % 4;       // inside: width and place in it
        bool odd = w & 1, mid = odd && at == w / 2;
        int from = std::min(at, w - 1 - at), pair = odd ? w / 2 : w / 2 * 2;
        if (t.d <= (k == 0 ? 1 : 0) || (odd && !mid && w > 1 && from == 0 && (w / 2) & 1) || !pair + (w != 1) == 2) { bricks(t, Texture, 4); return; }
        if (mid) {      // one gem on its own column
            if (k < 2) for (int s : {-1, 1}) half(t.x + s * 7.5f, t.y, 14, 29, -s, k ? 1 : -1, k ? Main : CapDark, 5);
            else tri(t.x, t.y, 14, 12, k == 2 ? 180.f : 0.f, CapDark, 5);
            return;
        }
        // Two blocks share one gem, mirrored around the middle.
        int q = odd ? (at < w / 2 ? at - ((w / 2) & 1) : w - 1 - at - ((w / 2) & 1)) : at;
        int s = q % 2 ? 1 : -1; if (odd && at > w / 2) s = -s;       // side of the gem this block is
        if (k == 0) { half(t.x, t.y + 7.5f, 29, 14, s, -1, Main, 5); half(t.x, t.y - 7.5f, 29, 14, s, 1, Main, 5); half(t.x, t.y - 7, 29, 15, -s, -1, Detail, 6); }
        else if (k == 1) { half(t.x, t.y + 1, 29, 27, -s, 1, Main, 5); half(t.x + s * 7, t.y - 8, 14, 13, s, -1, CapDark, 5); }
        else { half(t.x + s * 6, t.y + (k == 2 ? 6 : -6), 18, 14, s, k == 2 ? 1 : -1, CapDark, 5); half(t.x + s * 9, t.y - (k == 2 ? 7 : -7), 12, 11, s, k == 2 ? 1 : -1, Texture, 5); }
    }
    // A bright grid that gets lost in the black middle.
    void grid(Tile const& t) const {
        auto tone = [](int d) { return d == 0 ? int(Main) : d == 1 ? int(CapDark) : int(Texture); };
        int a = tone(std::min(t.u, t.d)), b = tone(std::min(t.l, t.r));
        int m = std::min(t.depth() ? 1 : 0, 1);
        if (t.r) rect(t.x + 15, t.y, 1.3f, 30, m ? int(Texture) : a == int(Main) ? int(CapDark) : a, 5);
        if (t.u) rect(t.x, t.y + 15, 30, 1.3f, m ? int(Texture) : b == int(Main) ? int(CapDark) : b, 5);
        if (!t.l) rect(t.x - 5, t.y, 1.3f, 30, CapTop, 6);
        if (!t.r) rect(t.x + 5, t.y, 1.3f, 30, CapTop, 6);
        if (!t.u) rect(t.x, t.y + 5, 30, 1.3f, CapTop, 6);
        if (!t.d) rect(t.x, t.y - 5, 30, 1.3f, CapTop, 6);
    }

    // ---- Tartarus ----
    // A ruin: dim walls, black splinters from the sides, glowing pipes.
    void ruin(Tile const& t) const {
        if (!t.u && !t.d && !t.l && !t.r) { rect(t.x, t.y - 1, 2.6f, 16, Detail, 6); rect(t.x, t.y + 3, 10, 2.6f, Detail, 6); return; }
        int h = t.seed();
        if (t.depth() && h % 3 == 0) p.fade(t.x, t.y - 15, 30, 30, CapDark, z, 3);
        else if (h % 3 == 1 || !t.depth()) rect(t.x + (h & 8 ? 6 : -6), t.y + (h & 16 ? 7.5f : -7), 16, 13, Texture, 3);
        bricks(t, h % 3 && t.depth() ? Texture : CapDark, 4);
        if (!t.l && !t.r) { rect(t.x, t.y, 2.4f, 30, CapTop, 6); if (t.row % 3 == 0) { rect(t.x, t.y + 4, 14, 2.4f, CapTop, 6); rect(t.x, t.y + 4, 6, 6, Detail, 7); } return; }
        // Splinters point inwards over two blocks.
        for (int s : {-1, 1}) if ((s < 0 ? !t.l : !t.r) && (t.l || t.r) && t.u && t.d) half(t.x + s * 4, t.y, 22, 30, s, t.row & 1 ? 1 : -1, Frame, 6);
        if (!t.u && (t.l || t.r)) for (int s : {-1, 1}) if (s < 0 ? !t.l : !t.r) half(t.x + s * 2, t.y + 1, 25, 25, s, 1, Frame, 6);
        // Pipes: a square of joints in a wide room, otherwise a line that turns.
        if (t.depth() < 1) return;
        bool a = t.col % 2 == 0, b = t.row % 2 == 0;
        int room = hash(int(std::floor(t.col / 2.f)), int(std::floor(t.row / 2.f))) % 5;
        if (room == 0) {
            float dx = a ? 1.f : -1.f, dy = b ? 1.f : -1.f;
            rect(t.x + dx * 4, t.y + dy * 4, 9, 9, Detail, 7); rect(t.x + dx * 9.5f, t.y + dy * 4, 11, 2, CapTop, 6); rect(t.x + dx * 4, t.y + dy * 9.5f, 2, 11, CapTop, 6);
            rect(t.x - dx * 6, t.y + dy * 4, 14, 1.6f, CapTop, 6);
        } else if (room == 1 && a) { rect(t.x + 6, t.y, 2, 30, CapTop, 6); if (b) { rect(t.x + 6, t.y + 4, 20, 2, CapTop, 6); rect(t.x + 6, t.y + 4, 7, 5, Detail, 7); } }
    }
    // Lit boxes on their own, larger shapes are dark towers with a burning chain of joints in every second column.
    void tower(Tile const& t) const {
        if ((!t.u && !t.d) || (!t.l && !t.r)) {
            glow(t.x, t.y, 38, Light, 4);
            for (int s : {-1, 1}) { rect(t.x + s * 9.5f, t.y, 9, 2.4f, Main, 6); rect(t.x, t.y + s * 9.5f, 2.4f, 9, Main, 6); }
            rect(t.x, t.y, 10, 10, Main, 6); rect(t.x, t.y, 6, 6, Detail, 7); box(t.x, t.y, 29, 29, 1.6f, CapDark, 5);
            return;
        }
        int w = t.l + t.r + 1, from = std::min(t.l, t.r);
        bool lit = from % 2 == 1 && !(w % 2 == 0 && from == w / 2 - 1 && false);
        if (!t.u || !t.d) {
            if (lit) { p.fade(t.x, t.y - 11, 26, 20, Detail, z, 4); rect(t.x, t.y + (t.u ? -3 : 3), 26, 10, Main, 5); box(t.x, t.y, 30, 26, 2, Frame, 6); }
            else { bricks(t, CapDark, 4); if (!t.u) rect(t.x, t.y + 9, 26, 7, Shade, 5); }
            return;
        }
        if (!lit) { bricks(t, CapDark, 4); return; }
        p.fade(t.x, t.y - 15, 22, 30, Texture, z, 3);
        for (int s : {-1, 1}) rect(t.x + s * 13, t.y, 1.4f, 30, CapDark, 5);
        rect(t.x, t.y, 2.6f, 30, Main, 6); rect(t.x, t.y, 9, 9, Main, 7); rect(t.x, t.y, 5, 5, Detail, 8);
    }
    // Brick with a thick burning rim, rods with round ends leaning across it.
    void rods(Tile const& t) const {
        bricks(t, Texture, 4);
        auto rim = [&](float x, float y, float w, float h) { rect(x, y, w, h, Main, 7); };
        if (!t.u) rim(t.x, t.y + 11, 30, 7); if (!t.d) rim(t.x, t.y - 12, 30, 5);
        if (!t.l) rim(t.x - 11.5f, t.y, 6, 30); if (!t.r) rim(t.x + 11.5f, t.y, 6, 30);
        if (t.notch) for (int s : {-1, 1}) for (int v : {-1, 1}) if (t.notch >> ((s > 0) + (v > 0) * 2) & 1) rect(t.x + s * 11.5f, t.y + v * (v > 0 ? 11 : 12), 7, v > 0 ? 8.f : 6.f, Main, 7);
        if (t.depth() < 1 || t.cut || ((t.col + t.row * 2) % 5 + 5) % 5) return;
        int s = hash(int(std::floor(t.x / 240)), 3) & 1 ? 1 : -1; float a = t.depth() > 1 ? 24.f : 11.f;
        line(t.x - a, t.y - s * a, t.x + a, t.y + s * a, 3, CapTop, 8);
        for (int e : {-1, 1}) { p.disc(t.x + e * a, t.y + e * s * a, 11, CapTop, z, 9); p.disc(t.x + e * a, t.y + e * s * a, 7, Detail, z, 10); }
    }

    // ---- Sonic Wave ----
    // Nested squares behind a bright lattice. Its bars run on to the outline, also into the slopes.
    // Deep inside it gets thin and dark, so that the eye stays at the way through.
    void lattice(Tile const& t) const {
        bool outer = t.deep < 2; float w = outer ? 2.6f : 1.6f; int slot = outer ? Accent : CapDark;
        for (int i = 0; i < 4 && outer; i++) {
            float x = t.x + (i & 1 ? 15 : -15), y = t.y + (i & 2 ? 15 : -15);
            if (t.y > 0) {      // the last field in front of a slope belongs to the tile next to it, none reaches over the outline
                bool whole = true;
                for (int j = 0; j < 9 && whole; j++) whole = p.solid(x + (j % 3 - 1) * 12.f, y + (j / 3 - 1) * 12.f);
                if (!whole || !((i & 1 ? t.r : t.l) || (i & 2 ? t.u : t.d))) continue;
            } else if (i != 3 || !t.r || !t.u || !t.corner) continue;
            if (!fields.insert({int(std::lround(x)), int(std::lround(y))}).second) continue;
            box(x, y, 22, 22, 3.4f, CapDark, 4); rect(x, y, 9.5f, 9.5f, CapTop, 4);
        }
        if (t.r) rect(t.x + 15, t.y, 30, w, slot, outer ? 6 : 5); else stub(t, 1, 0, w, slot, 6);
        if (t.u) rect(t.x, t.y + 15, w, 30, slot, outer ? 6 : 5); else stub(t, 0, 1, w, slot, 6);
        if (!t.l) stub(t, -1, 0, w, slot, 6);
        if (!t.d) stub(t, 0, -1, w, slot, 6);
    }
    // Small shapes: a black column under a box of light, a flat platform gets a chain of diamonds.
    void lantern(Tile const& t) const {
        if (!t.u && !t.d && (t.l || t.r)) {
            rect(t.x, t.y, 30, 1.6f, CapDark, 5); rect(t.x, t.y, 8, 8, Accent, 6, 45); rect(t.x, t.y, 4, 4, Fill, 7, 45);
            return;
        }
        if (!t.u) {
            glow(t.x, t.y, 60, Light, 4); p.rect(t.x, t.y, 24, 24, Main, z, 5); glow(t.x, t.y, 30, CapTop, 6); p.rect(t.x, t.y, 13, 13, Shade, z, 7);
            return;
        }
        if (!t.l) { rect(t.x - 7.5f, t.y, 7, 30, CapDark, 5); rect(t.x - 11, t.y, 1.6f, 30, CapTop, 6); }
        if (!t.r) { rect(t.x + 7.5f, t.y, 7, 30, CapDark, 5); rect(t.x + 11, t.y, 1.6f, 30, CapTop, 6); }
    }

    // ---- Basilica ----
    // Small arches along the edges, tall stained glass between slender shafts inside.
    void glass(float x, float y, float w, float h, int seed, int zo) const {
        static constexpr int PANE[] {Main, Detail, CapDark, Accent, Main, CapTop, CapDark, Detail};
        rect(x, y, w, h, CapDark, zo);
        int n = std::max(1, int(h / 11));
        for (int i = 0; i < n; i++) for (int s : {-1, 1}) rect(x + s * w / 4, y - h / 2 + (i + .5f) * h / n, w / 2 - 1.6f, h / n - 1.6f, PANE[hash(seed + i, s) & 7], zo + 1);
        glow(x, y, w * 2.4f, Light, zo + 2);
    }
    void nave(Tile const& t) const {
        int h = t.seed();
        bool flat = !t.u || !t.d, side = !t.l || !t.r;
        if (!t.l && !t.r) {      // a shaft that carries a cross
            if (!t.u) { glow(t.x, t.y, 44, Light, 4); rect(t.x, t.y - 1, 3, 20, Detail, 6); rect(t.x, t.y + 3.5f, 12, 3, Detail, 6); return; }
            for (float o : {-7.f, 0.f, 7.f}) rect(t.x + o, t.y, o ? 1.6f : 4.f, 30, o ? CapDark : CapTop, 5);
            if (t.u % 3 == 1 || !t.d) { rect(t.x, t.y + 10, 24, 4, CapTop, 6); rect(t.x, t.y + 5, 18, 2, CapDark, 6); }
            return;
        }
        if (flat) {
            int up = !t.u ? 1 : -1;
            rect(t.x, t.y + up * 10, 30, 1.6f, CapTop, 6); rect(t.x + 15, t.y, 1.6f, 24, CapDark, 5);
            p.disc(t.x, t.y - 1, 18, CapDark, z, 4); rect(t.x, t.y - 8, 18, 13, CapDark, 4);
            p.disc(t.x, t.y - 1, 14.5f, Fill, z, 5); rect(t.x, t.y - 8, 14.5f, 14, Fill, 5);
            p.fade(t.x, t.y - 14, 14, 18, Main, z, 6); rect(t.x, t.y - 5, 1.6f, 19, Fill, 7);
            return;
        }
        if (side) { int s = t.l ? 1 : -1; rect(t.x + s * 7, t.y, 5, 30, CapDark, 5); rect(t.x + s * 7, t.y, 1.4f, 30, CapTop, 6); rect(t.x - s * 3, t.y, 1.2f, 30, CapDark, 5); if (t.u % 4 == 2) rect(t.x + s * 5, t.y, 16, 4, CapTop, 7); return; }
        int w = t.l + t.r - 1, at = std::min(t.l, t.r) - 1;
        if (t.cut || (at % 2 == 0 && w > 1)) { rect(t.x, t.y, 9, 30, Texture, 4); for (float o : {-4.5f, 4.5f}) rect(t.x + o, t.y, 1.2f, 30, CapDark, 5); if (t.u == 1) rect(t.x, t.y + 10, 20, 5, CapDark, 6); return; }
        if (t.u == 1 && t.d == 1) {      // a rose window
            p.disc(t.x, t.y, 27, CapTop, z, 4); p.disc(t.x, t.y, 23.5f, Main, z, 5); p.disc(t.x, t.y, 13, Detail, z, 6);
            for (int i = 0; i < 4; i++) rect(t.x, t.y, 24, 1.5f, Fill, 7, i * 45.f);
            p.disc(t.x, t.y, 5, Accent, z, 8); glow(t.x, t.y, 60, Light, 9);
            return;
        }
        if (t.u == 1) {
            p.disc(t.x, t.y - 2, 27, CapTop, z, 4); rect(t.x, t.y - 8.5f, 27, 13, CapTop, 4); p.disc(t.x, t.y - 2, 24, CapDark, z, 5); rect(t.x, t.y - 8.5f, 24, 13, CapDark, 5);
            p.disc(t.x, t.y, 12, Detail, z, 6); p.disc(t.x, t.y, 5, Accent, z, 7); glow(t.x, t.y, 50, Light, 8); rect(t.x, t.y - 11, 1.6f, 8, Fill, 8); return;
        }
        for (int s : {-1, 1}) rect(t.x + s * 12.7f, t.y, 1.6f, 30, CapTop, 4);
        if (t.d == 1) { glass(t.x, t.y + 4, 24, 22, h, 5); rect(t.x, t.y - 9, 30, 4, CapTop, 8); rect(t.x, t.y - 13, 24, 2, CapDark, 8); }
        else glass(t.x, t.y, 24, 30, h, 5);
    }

    // ---- Mainframe ----
    // A circuit board: contacts along the edges, traces that bend at 45 degrees, chips with a screen.
    void board(Tile const& t) const {
        int h = t.seed();
        for (int s : {-1, 1}) {
            if (s > 0 ? !t.u : !t.d) for (float o : {-10.f, 0.f, 10.f}) rect(t.x + o, t.y + s * 9, 5, 8, o || h % 3 ? CapTop : Detail, 6);
            if (s > 0 ? !t.r : !t.l) for (float o : {-10.f, 0.f, 10.f}) rect(t.x + s * 9, t.y + o, 8, 5, o || h % 3 ? CapTop : Detail, 6);
        }
        if (!t.depth()) return;
        auto via = [&](float x, float y) { p.disc(x, y, 7, CapTop, z, 6); p.disc(x, y, 3.4f, Fill, z, 7); };
        int c = ((t.col % 7) + 7) % 7, r = ((t.row % 5) + 5) % 5;
        if (c == 3 && r == 2 && t.l > 1 && t.r > 1 && t.u > 1 && t.d > 1 && !t.cut) {
            glow(t.x, t.y, 130, Light, 7);
            for (int s : {-1, 1}) for (int i = -3; i <= 3; i++) { rect(t.x + i * 10.f, t.y + s * 29, 4, 8, CapTop, 8); if (std::abs(i) < 3) rect(t.x + s * 41, t.y + i * 9.f, 8, 4, CapTop, 8); }
            rect(t.x, t.y, 76, 52, Fill, 9); box(t.x, t.y, 76, 52, 1.8f, Edge, 10); rect(t.x, t.y + 3, 60, 32, Texture, 10); box(t.x, t.y + 3, 60, 32, 1.2f, CapDark, 11);
            for (int i = 0; i < 8; i++) { float b = 5.f + hash(h, i) % 20; rect(t.x - 24.5f + i * 7, t.y - 11 + b / 2, 4.4f, b, i % 3 == 1 ? Detail : Main, 11); }
            for (int i = 0; i < 4; i++) rect(t.x - 12 + i * 8.f, t.y - 19, 4, 3, i == h % 4 ? Accent : CapDark, 11);
            return;
        }
        int tone = h % 7 == 0 ? int(Detail) : int(CapDark);
        switch (h % 5) {
            case 0: case 1: { int s = h % 5 ? 1 : -1; for (int v : {-1, 1}) line(t.x, t.y + v * 15, t.x + v * s * 15, t.y, 1.8f, v > 0 ? tone : int(CapDark), 5); break; }
            case 2: rect(t.x, t.y, 30, 1.8f, tone, 5); rect(t.x, t.y + 9, 1.8f, 12, CapDark, 5); rect(t.x, t.y - 9, 1.8f, 12, CapDark, 5); via(t.x, t.y); break;
            case 3: rect(t.x, t.y, 1.8f, 30, tone, 5); rect(t.x - 10, t.y, 10, 1.8f, CapDark, 5); rect(t.x + 10, t.y, 10, 1.8f, CapDark, 5); break;
            default: for (int s : {-1, 1}) { rect(t.x + s * 11, t.y, 8, 1.8f, CapDark, 5); rect(t.x, t.y + s * 11, 1.8f, 8, CapDark, 5); } box(t.x, t.y, 15, 15, 1.4f, CapTop, 6); rect(t.x, t.y, 6, 6, tone, 6);
        }
    }
};

float top(Pen const& p, float x) { return std::max(p.ceiling(x) + 45, p.floor(x) + 300); }

// Large plates in the wall, only their joints can be seen.
void plates(Pen& p, float x) {
    int i = int(x / 60);
    if (i % 4 == 0) for (int j = 0; j < 4; j++) {
        float f = p.floor(x), y = f + 55 + j * 125.f, o = j & 1 ? 120.f : 0.f;
        p.rect(x + 120, y, 240.4f, 15, Near, -5, 1); p.rect(x + 120, y - 8.5f, 240.4f, 1.6f, Far, -5, 2);
        p.rect(x + o + 40, y + 62.5f, 15, 110, Near, -5, 1); p.rect(x + o + 48.5f, y + 62.5f, 1.6f, 110, Far, -5, 2);
    }
}
void wall(Pen& p, float x, float w, float h) {
    int i = int(std::lround(x / w)); float f = p.floor(x), c = top(p, x) + 60;
    for (int j = 0; f + (j + .5f) * h < c; j++) if (hash(i, j) % 4) p.rect(x + (j & 1 ? w / 2 : 0), f + (j + .5f) * h, w - 4, h - 4, hash(i, j) % 7 == 1 ? Far : Near, -5, 1);
}

} // namespace

void drawReplica(Pen& pen, Kit kit, std::vector<WorkTile> const& tiles) {
    Brush b {pen};
    std::map<size_t, std::pair<float, float>> span, rise;
    for (auto& t : tiles) {
        for (int i = 0; i < 4; i++) b.taken.insert(Brush::quarter(t.x + (i & 1 ? 7 : -7), t.y + (i & 2 ? 7 : -7)));
        auto& s = span.try_emplace(t.structure, t.x, t.x).first->second; s = {std::min(s.first, t.x), std::max(s.second, t.x)};
        auto& v = rise.try_emplace(t.structure, t.y, t.y).first->second; v = {std::min(v.first, t.y), std::max(v.second, t.y)};
    }
    // A shape keeps one design. Only very long ones change it, with a line where the next one starts.
    auto design = [&](WorkTile const& t) { auto s = span[t.structure]; return pen.part(s.second - s.first < 1800 ? (s.first + s.second) / 2 : t.x); };
    std::map<std::pair<size_t, int>, std::pair<float, float>> origin;
    std::map<size_t, std::map<std::pair<int, int>, WorkTile const*>> shapes;
    for (auto& t : tiles) {
        int phase = (int(std::lround(t.x / 15)) & 1) | (int(std::lround(t.y / 15)) & 1) << 1;
        auto [it, fresh] = origin.try_emplace({t.structure, phase}, t.x, t.y);
        shapes[t.structure * 4 + size_t(phase)][{int(std::lround((t.y - it->second.second) / 30)), int(std::lround((t.x - it->second.first) / 30))}] = &t;
    }
    for (auto& [id, cells] : shapes) for (auto& [at, t] : cells) {
        auto [r, c] = at;
        // North 1, east 2, south 4, west 8: a side can touch a block of another raster, then it is not open.
        bool cut = false;
        int deep = 99;       // steps to the air, a slope counts too
        auto count = [&, r = r, c = c](int dr, int dc, int side) {
            int n = 0; auto q = t;
            for (int i = 1;; i++) { if (q->open & side) { deep = std::min(deep, n); return n; } auto it = cells.find({r + dr * i, c + dc * i}); if (it == cells.end()) { cut = true; if (!pen.solid(q->x + dc * 40.f, q->y + dr * 40.f)) deep = std::min(deep, n); return std::max(n, 1); } n++; q = it->second; }
        };
        Tile k {t->x, t->y, count(0, -1, 8), count(0, 1, 2), count(1, 0, 1), count(-1, 0, 4), c, r};
        k.deep = deep; k.cut = cut; k.corner = cells.count({r + 1, c + 1});
        for (int i = 0; i < 4; i++) { int dc = i & 1 ? 1 : -1, dr = i & 2 ? 1 : -1; if ((dc > 0 ? k.r : k.l) && (dr > 0 ? k.u : k.d) && !cut && !cells.count({r + dr, c + dc})) k.notch |= 1 << i; }
        int part = design(*t);
        if (kit != Kit::SonicWave && isReplica(kit) && k.l) if (auto it = cells.find({r, c - 1}); it != cells.end() && design(*it->second) != part) {
            b.rect(t->x - 15, t->y, 2, 30, Main, 9);
            for (int s : {-1, 1}) if (!(s > 0 ? k.u : k.d) || !cells.count({r + s, c - 1})) {
                float o = 15; while (o < 60 && pen.solid(t->x - 15, t->y + s * (o + 1)) && !b.taken.count(Brush::quarter(t->x - 14, t->y + s * (o + 1)))) o++;
                if (o > 16) b.rect(t->x - 15, t->y + s * (o + 15) / 2, 2, o - 15, Main, 9);
            }
        }
        if (kit == Kit::Bloodbath) switch (part % 4) { case 0: b.network(k); break; case 1: b.rails(k); break; case 2: b.pillar(k); break; default: b.grid(k); }
        else if (kit == Kit::SonicWave) { auto s = span[t->structure], v = rise[t->structure]; if (t->y > 0 && (s.second - s.first < 50 || v.second - v.first < 20)) { if (v.second - v.first < 20) k.u = k.d = 0; b.lantern(k); } else b.lattice(k); }
        else if (kit == Kit::Gothic) b.nave(k);
        else if (kit == Kit::Tech) b.board(k);
        else switch (part % 3) { case 0: b.ruin(k); break; case 1: b.tower(k); break; default: b.rods(k); }
    }
}

void drawReplicaScene(Pen& p, Kit kit, int thrift) {
    if (thrift > 2) return;
    Brush b {p, -3};
    if (kit == Kit::SonicWave) {
        // Cogwheels only in the parts they belong to.
        Pen q = p; q.add = [&](Out o) { if (p.part(o.x) % 2 == 0) p.add(std::move(o)); };
        drawPattern(q, Backdrop::Gears);
        int n = 0;
        for (float x = 45; x < p.length; x += 45, n++) {
            float f = p.floor(x), c = top(p, x); int k = hash(n, 5);
            if (p.part(x) % 2 == 0) {      // stepped blocks far behind
                if (k % 3) continue;
                float w = 38.f + k / 3 % 4 * 9; bool up = k & 64;
                for (int i = 0; i < 1 + k / 12 % 3; i++) p.rect(x, up ? f + 12 + i * 17.f : c - 30 - i * 17.f, w - i * 13, 15, k & 32 ? Far : Haze, -5, 2);
                continue;
            }
            float y = f + 60 + k % 7 * 34;
            if (n % 7 == 3) {              // a large cross of light
                float s = 58.f + k / 7 % 3 * 14, a = float(k % 60 + 15), cy = y + 30;
                if (!p.room(x, cy, s * .55f)) continue;
                y = cy - 30;
                p.put(1886, x, y + 30, 0, s / 17, s / 17, Light, Light, -5, 7);
                for (int j = 0; j < 4; j++) { float r = (a + j * 90) / 57.29578f; b.tri(x + std::sin(r) * s * .26f, y + 30 + std::cos(r) * s * .26f, s * .2f, s * .56f, a + j * 90, Edge, 2); }
            } else if (float cy = f + (k & 2 ? 14.f : 120.f + k % 5 * 20); n % 5 == 1) { if ((k & 2) ? !p.solid(x, cy + 10) : p.room(x, cy, 34)) p.put(k & 1 ? 129 : 130, x, cy, 0, 1.1f, 1.1f, k & 2 ? CapDark : Far, Far, -5, 6); }
            else { p.rect(x, y, 9, 2, CapTop, -5, 5); p.rect(x, y, 2, 9, CapTop, -5, 5); p.put(1886, x, y, 0, .5f, .5f, Light, Light, -5, 4); }
        }
        return;
    }
    int n = 0;
    for (float x = 0; x < p.length; x += 30, n++) {
        float f = p.floor(x), c = top(p, x), h = c - f;
        int k = hash(n, 5), part = p.part(x);
        auto lid = [&] { p.rect(x, c + 90, 30.4f, 181, Frame, -3, 5); };
        if (kit == Kit::Bloodbath) switch (part % 4) {
            case 0:
                if (n % 14 == 6) {      // a spiked ring held by chains
                    float y = f + 150 + k % 4 * 26, d = 92;
                    if (!p.room(x, y, d * .5f)) break;
                    for (int s : {-1, 1}) for (int j = 0; j < 9; j++) if (float cx = x + s * (d / 2 + 6 + j * 10.5f); j % 2) b.rect(cx, y, 12, 2.4f, CapDark, 1); else for (int o : {-1, 1}) b.rect(cx, y + o * 3.2f, 13, 2, CapDark, 1);
                    b.chain(x, y + d / 2, c + 30, CapDark, 1); b.chain(x, f, y - d / 2, CapDark, 1);
                    p.disc(x, y, d, CapDark, -3, 2); p.disc(x, y, d * .7f, Frame, -3, 3);
                    for (int j = 0; j < 12; j++) { float a = j * .5236f; b.tri(x + std::sin(a) * d * .33f, y + std::cos(a) * d * .33f, 13, 17, j * 30.f + 180, CapDark, 4); }
                    p.disc(x, y, 30, CapDark, -3, 5); p.disc(x, y, 26, Frame, -3, 6);
                }
                if (n % 5 == 0) { float s = 18.f + k % 3 * 8; b.tri(x, f + s / 2, s, s, 0, CapDark, 1); b.tri(x, f + s / 2 - 1.2f, s - 5, s - 5, 0, Frame, 2); }
                break;
            case 1:
                plates(p, x); lid(); b.weeds(x, f, 1, n); b.weeds(x, c, -1, n);
                if (n % 7 == 2) { float y = f + 80 + k % 5 * 38; if (!p.room(x, y, 50)) break; p.put(395, x, y, 90, 2.3f, 2.3f, CapDark, CapDark, -5, 5); p.put(1886, x, y, 0, 5, 5, Light, Light, -5, 6); }
                if (n % 5 == 0) {      // spikes on chains, from above and from below
                    bool up = n % 15 == 10; float l = 50.f + k % 4 * 17, y = up ? f + l : c - l;
                    b.chain(x, up ? f : y, up ? y : c, Main, 2); b.tri(x, y, 21, 24, up ? 0.f : 180.f, Main, 3); b.tri(x, y + (up ? -1 : 1), 14, 16, up ? 0.f : 180.f, Frame, 4);
                }
                break;
            case 2:
                b.weeds(x, f, 1, n);
                if (n % 4 == 1) {
                    int q = n / 4; float y = f + 74 + hash(q, 2) % 4 * 62, d = 44.f + hash(q, 7) % 3 * 21;
                    if (y > c - 20 || !p.room(x, y, d * .5f)) break;
                    if (q % 4 == 3) { p.put(hash(q, 9) % 2 ? 129 : 130, x, y + 20, 0, 1.15f, 1.15f, CapDark, CapDark, -5, 6); break; }
                    if (hash(q, 4) % 2) b.chain(x, y + d * .5f, c + 30, CapDark, 1); else if (hash(q, 4) % 5 == 0) b.chain(x, f, y - d * .5f, CapDark, 1);
                    b.gear(x, y, d, 10);
                }
                if (n % 11 == 5) { float y = f + 118; p.put(181, x, y, 0, 1.2f, 1.2f, CapDark, CapDark, -5, 6); p.rect(x, f + 48, 3, 96, CapDark, -5, 5); }
                if (k % 3 == 0) p.fade(x + 9, f, 3, 60.f + k % 4 * 26, Light, -3, 9);
                break;
            default:
                plates(p, x); lid(); b.weeds(x, f, 1, n); b.weeds(x, c, -1, n);
                if (n % 13 == 7) { float y = n % 2 ? c - 28 : f + 130 + k % 3 * 40, d = 84.f + k % 2 * 22; p.put(89, x, y, 0, d / 60, d / 60, Frame, Frame, -3, 10); p.disc(x, y, d * .7f, Frame, -3, 11); }
                if (n % 6 == 3) b.tri(x, f + 96 + k % 5 * 34, 26, 26, 90, Main, 3);
        } else switch (part % 3) {
            case 0:
                if (n % 3 == 0) wall(p, x, 90, 34);
                b.weeds(x, f, 1, n); if (h < 420) { lid(); b.weeds(x, c, -1, n); }
                if (n % 2 == 0) { float y = f + 150 + std::sin(n * .55f) * 42; if (n % 14 && n % 14 != 2) { p.put(1886, x, y, 0, 1.25f, 1.25f, Light, Light, -5, 7); p.put(3034, x, y, float(k % 4 * 23 - 34), .72f, .72f, Main, Main, -5, 8); } }
                if (n % 14 == 1) { float y = f + 190 + k % 3 * 25, d = 50.f + k % 2 * 16; p.put(1886, x, y, 0, d / 22, d / 22, Light, Light, -3, 1); p.put(676, x, y, 0, d / 51, d / 51, Main, Frame, -3, 2); p.disc(x, y, d * .56f, Main, -3, 3); p.disc(x, y, d * .34f, Detail, -3, 4); }
                if (n % 9 == 4) p.put(n % 2 ? 155 : 182, x, f + 96 + k % 6 * 32, float(k % 90), 1.05f, 1.05f, CapTop, CapTop, -5, 6);
                if (n % 17 == 9) { b.chain(x, c - 64, c, CapTop, 2); b.tri(x, c - 74, 25, 26, 180, CapTop, 3); b.tri(x, c - 73, 18, 19, 180, Frame, 4); }
                if (k % 3 == 0) p.fade(x + 11, f - 4, 2.4f, 70.f + k % 5 * 22, Accent, -3, 9);
                break;
            case 1:
                plates(p, x); b.weeds(x, f, 1, n);
                if (n % 5 == 0) b.p.put(20, x, f + 8, 0, 2, 1.3f, Frame, Frame, -3, 6);
                if (n % 12 == 3) {       // joints and bars, like a plan of a machine
                    float o = f + 110 + k % 3 * 30; int s = k & 1 ? 1 : -1;
                    if (float y = o + 45; !p.room(x, y, 95)) break; else o = y - 45;
                    static constexpr float X[] {-105, -45, -45, 15, 15, 75}, Y[] {0, 0, 90, 90, 30, 30};
                    for (int j = 0; j < 6; j++) {
                        float ax = x + s * X[j], ay = o + Y[j];
                        p.disc(ax, ay, 19, Main, -5, 7); p.disc(ax, ay, 12, Detail, -5, 8);
                        if (j == 5) break;
                        float bx = x + s * X[j + 1], by = o + Y[j + 1]; int m = int(std::hypot(bx - ax, by - ay) / 28);
                        p.rect((ax + bx) / 2, (ay + by) / 2, std::abs(bx - ax) + 4, std::abs(by - ay) + 4, Main, -5, 5);
                        for (int q = 1; q <= m; q++) p.rect(ax + (bx - ax) * q / (m + 1), ay + (by - ay) * q / (m + 1), 11, 11, Main, -5, 6);
                    }
                }
                if (n % 6 == 1) {        // spiked wheels in front of a burning disc, chained to the ground
                    float d = 48.f + k % 3 * 16, y = f + 62 + k / 5 % 4 * 28;
                    if (!p.room(x, y, d * .5f)) break;
                    b.chain(x, f, y - d * .4f, Main, 1);
                    p.put(1886, x, y, 0, d / 24, d / 24, Light, Light, -3, 2); p.disc(x, y, d, Main, -3, 3);
                    for (int j = 0; j < 8; j++) { float a = j * .7854f; b.tri(x + std::sin(a) * d * .4f, y + std::cos(a) * d * .4f, d * .2f, d * .32f, j * 45.f, Frame, 5); }
                    p.disc(x, y, d * .58f, Frame, -3, 5); p.disc(x, y, d * .29f, Detail, -3, 6);
                }
                break;
            default:
                if (n % 3 == 0) wall(p, x, 90, 34);
                b.weeds(x, f, 1, n);
                if (n % 8 == 2) { float l = h / .87f + 60; int s = n % 16 == 2 ? 1 : -1; p.rect(x, f + h / 2, l, 13, CapDark, -5, 4, s * 60.f); p.rect(x + 17, f + h / 2, l, 4, CapDark, -5, 4, s * 60.f); }
                if (n % 11 == 6) { float d = 62.f + k % 3 * 16, y = f + 86 + k / 3 % 4 * 44; if (p.room(x, y, d * .5f)) { p.put(1886, x, y, 0, d / 24, d / 24, Light, Light, -3, 1); p.put(89, x, y, 0, d / 60, d / 60, Frame, Frame, -3, 2); p.disc(x, y, d * .68f, Frame, -3, 3); p.disc(x, y, d * .22f, Main, -3, 4); } }
                if (n % 15 == 12) { float y = f + 190; p.put(405, x, y, 90, 2.3f, 2.3f, Main, Main, -5, 6); p.put(405, x, y, 90, 1.7f, 1.7f, CapDark, CapDark, -5, 7); }
        }
    }
}

} // namespace deco
