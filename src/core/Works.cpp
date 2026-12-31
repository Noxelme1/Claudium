// Turns blocks into architecture: girders along the surfaces, posts with lamps, light tubes below them and
// furnished rooms in what is left. Every piece is a finished, symmetric design of its own.
#include "Pen.hpp"
#include <map>
#include <set>

namespace deco {
namespace {

enum Side { North = 1, East = 2, South = 4, West = 8 };
int hash(int a, int b) { unsigned h = unsigned(a) * 374761393u + unsigned(b) * 668265263u; h = (h ^ (h >> 13)) * 1274126177u; return int((h ^ (h >> 16)) & 0x7fffffff); }

struct Works {
    Pen& p;
    Kit kit;
    static constexpr int Z = 5;

    void line(float x1, float y1, float x2, float y2, float w, int slot, int zo) const {
        float dx = x2 - x1, dy = y2 - y1;
        p.rect((x1 + x2) / 2, (y1 + y2) / 2, std::hypot(dx, dy), w, slot, Z, zo, -std::atan2(dy, dx) * 57.29578f);
    }
    void box(float x, float y, float w, float h, float t, int slot, int zo) const {
        p.rect(x, y + h / 2 - t / 2, w, t, slot, Z, zo); p.rect(x, y - h / 2 + t / 2, w, t, slot, Z, zo);
        p.rect(x - w / 2 + t / 2, y, t, h - t * 2, slot, Z, zo); p.rect(x + w / 2 - t / 2, y, t, h - t * 2, slot, Z, zo);
    }
    void glow(float x, float y, float d, int slot, int zo) const { p.put(1886, x, y, 0, d / 42, d / 42, slot, slot, Z, zo); }
    void tri(float x, float y, float w, float h, bool down, int slot, int zo) const { p.put(3034, x, y, down ? 180.f : 0.f, w / 30, h / 30, slot, slot, Z, zo); }
    void plus(float x, float y, float s, int slot, int zo) const { p.rect(x, y, s, s * .24f, slot, Z, zo); p.rect(x, y, s * .24f, s, slot, Z, zo); }
    void diamond(float x, float y, float w, float h, float t, int slot, int zo) const {
        for (int a : {-1, 1}) for (int b : {-1, 1}) line(x + a * w / 2, y, x, y + b * h / 2, t, slot, zo);
    }
    // A cogwheel whose hub glows.
    void gear(float x, float y, float d, int slot, int zo) const {
        if (d > 30) p.put(86, x, y, 0, d / 53, d / 53, slot, slot, Z, zo); else p.put(97, x, y, 0, d / 25, d / 25, slot, slot, Z, zo);
        glow(x, y, d * .75f, Glow, zo + 1);
        p.disc(x, y, d * .24f, Detail, Z, zo + 2); p.disc(x, y, d * .11f, Fill, Z, zo + 3);
    }

    // The sign inside of a lamp: what the place is about.
    void emblem(float x, float y, float s, int zo) const {
        switch (kit) {
            case Kit::Gothic: p.rect(x, y, s * .16f, s, Detail, Z, zo); p.rect(x, y + s * .18f, s * .6f, s * .16f, Detail, Z, zo); break;
            case Kit::Tech: p.rect(x, y, s * .62f, s * .62f, Detail, Z, zo, 45); p.rect(x, y, s * .3f, s * .3f, Fill, Z, zo + 1, 45); break;
            default:
                if (int(std::floor(y / 30)) % 3) p.put(1597, x, y, 0, s / 18, s / 18, Detail, Detail, Z, zo);
                else { tri(x, y, s * .7f, s, false, Detail, zo); tri(x, y - s * .14f, s * .36f, s * .56f, false, Accent, zo + 1); }
        }
    }
    void lamp(float x, float y) const {
        p.rect(x, y, 26, 26, Texture, Z, 5);
        box(x, y, 26, 26, 1.1f, CapTop, 6);
        glow(x, y, 44, Glow, 6);
        p.rect(x, y, 16, 18, Fill, Z, 7);
        box(x, y, 17, 19, 1.1f, Edge, 8);
        p.fade(x, y - 8.5f, 15, 13, CapDark, Z, 8);
        emblem(x, y, 11, 9);
        for (int a : {-1, 1}) for (int b : {-1, 1}) p.rect(x + a * 10.8f, y + b * 10.8f, 2, 2, Edge, Z, 8);
    }
    // One block of a pillar. n counts along it, so that bands and light alternate.
    void pillar(float x, float y, int n) const {
        for (int s : {-1, 1}) { p.rect(x + s * 12, y, 1.1f, 30, CapTop, Z, 6); p.rect(x + s * 9, y, .9f, 30, Main, Z, 6); }
        p.rect(x, y, 15, 30, Texture, Z, 5);
        if (n % 3 == 1) {
            p.rect(x, y, 26, 14, Fill, Z, 7); box(x, y, 26, 14, 1.1f, CapTop, 8);
            plus(x, y, 7, Detail, 9);
            for (int s : {-1, 1}) p.rect(x, y + s * 11, 22, 1, Main, Z, 7);
        } else {
            bool up = n % 3 == 0;
            p.rect(x, y, 13, 30, CapDark, Z, 6);
            p.fade(x, y - 15, 13, 30, Detail, Z, 7, !up);
            glow(x, y + (up ? -9 : 9), 34, Glow, 8);
            p.rect(x, y + (up ? 12 : -12), 18, 1.2f, Main, Z, 8);
        }
    }

    // Along a surface, one block deep. up: which side the air is on. x is the middle.
    void girder(float x, float y, float w, int up, int kind) const {
        float in = y - up * 13.4f, l = x - w / 2, r = x + w / 2;
        p.rect(x, in, w, 1.1f, CapTop, Z, 6); p.rect(x, in + up * 3, w - 4, .8f, Main, Z, 6);
        for (int s : {-1, 1}) p.rect(x + s * (w / 2 - .6f), y, 1.2f, 28, CapTop, Z, 7);
        if (w < 45) { lamp(x, y); return; }
        // The braces at both ends, a fan of beams that catches the light.
        float a = std::min(w * .3f, 34.f);
        for (int s : {-1, 1}) {
            float e = s < 0 ? l + 1 : r - 1, out = y + up * 12.5f;
            line(e, in + up * 3, e - s * a, out, 1.6f, Edge, 7);
            line(e, in + up * 10, e - s * a * .72f, out, 1, CapTop, 7);
            line(e, in + up * 17, e - s * a * .42f, out, .9f, Main, 7);
        }
        float m = w - a * 2;      // free in the middle
        if (m < 24) { diamond(x, y, 15, 13, 1.1f, Edge, 7); p.rect(x, y, 4, 4, Detail, Z, 8, 45); return; }
        switch (kind % 4) {
            case 0:
                diamond(x, y, std::min(m, 48.f), 19, 1.3f, Edge, 7); diamond(x, y, std::min(m, 48.f) * .62f, 11.5f, 1, CapTop, 7);
                glow(x, y, 24, Glow, 7); p.rect(x, y, 5, 5, Detail, Z, 8, 45);
                break;
            case 1: {
                float b = std::min(m, 62.f); int n = int(b / 9);
                p.rect(x, y, b, 17, Fill, Z, 7); box(x, y, b, 17, 1.1f, CapTop, 9);
                for (int i = 0; i < n; i++) line(x + (i - (n - 1) / 2.f) * 8 - 3, y - 6.5f, x + (i - (n - 1) / 2.f) * 8 + 3, y + 6.5f, 3, i % 2 ? Main : Detail, 8);
                break;
            }
            case 2: {
                int n = std::max(1, int(m / 15)) | 1;
                if (n * 15 > m + 8) n -= 2;
                for (int i = 0; i < n; i++) {
                    float tx = x + (i - (n - 1) / 2.f) * 14; bool down = i % 2;
                    tri(tx, y, 13.5f, 12.5f, down, down ? CapTop : Edge, 7); tri(tx, y + (down ? .9f : -.9f), 8.6f, 7.8f, down, down ? Fill : CapDark, 8);
                }
                break;
            }
            default:
                for (int s : {-1, 1}) { p.put(499, x + s * m * .26f, y - 3, 0, .85f, .85f, CapTop, CapTop, Z, 7); p.rect(x + s * 3, y, 1, 24, Main, Z, 7); }
                p.rect(x, y - 9, m, 1, CapTop, Z, 7);
        }
    }

    // A furnished room, w and h in blocks.
    void room(float x, float y, int cw, int ch, int kind) const {
        float w = cw * 30.f, h = ch * 30.f, iw = w - 14, ih = h - 14;
        if (cw == 1 && ch == 1) { box(x, y, 24, 24, 1, Main, 6); box(x, y, 14, 14, 1, CapTop, 6); p.rect(x, y, 4, 4, Detail, Z, 7); return; }
        if (cw == 1) { for (int i = 0; i < ch; i++) pillar(x, y + (ch - 1) * 15 - i * 30.f, i + kind % 2); return; }
        box(x, y, w - 3, h - 3, 1.1f, CapTop, 6);
        p.rect(x, y, iw, ih, Texture, Z, 5);
        box(x, y, iw, ih, .9f, Main, 7);
        if (ch == 1) {      // a grating with light behind it
            p.fade(x, y - ih / 2, iw, ih, CapDark, Z, 6);
            int n = int(iw / 9);
            for (int i = 0; i < n; i++) p.rect(x + (i - (n - 1) / 2.f) * 9, y, 2.4f, ih, i % 4 == 2 ? CapTop : Main, Z, 7);
            return;
        }
        // Cut corners with a rivet.
        for (int a : {-1, 1}) for (int b : {-1, 1}) {
            line(x + a * (iw / 2 - 9), y + b * ih / 2, x + a * iw / 2, y + b * (ih / 2 - 9), 1, Main, 7);
            p.rect(x + a * (iw / 2 - 2.8f), y + b * (ih / 2 - 2.8f), 2, 2, CapTop, Z, 7);
        }
        float s = std::min(iw, ih), bottom = y - ih / 2;
        glow(x, y - ih * .15f, s * 1.7f, Glow, 6);
        // What stands beside the main thing when the room is wide.
        bool wide = iw > ih * 1.55f;
        auto flanks = [&](float at) {
            for (int a : {-1, 1}) {
                float fx = x + a * at;
                p.rect(fx, y, 11, ih - 8, Fill, Z, 7); box(fx, y, 11, ih - 8, .9f, Main, 8);
                p.fade(fx, bottom + 5, 6, (ih - 14) * .7f, Detail, Z, 8); glow(fx, bottom + 10, 26, Glow, 9);
                p.rect(fx, y + ih * .22f, 11, 1.1f, CapTop, Z, 9);
            }
        };
        int n = kind % 5;
        if (kit == Kit::Gothic && n < 3) n = n == 1 ? 1 : 5;
        if (kit == Kit::Tech && (n == 0 || n == 3)) n = 6;
        switch (n) {
            case 0: {       // furnace: fire behind bars under an arch
                float a = std::min(s * .72f, 40.f), top = bottom + a * .62f;
                p.disc(x, top, a + 7, CapTop, Z, 7); p.rect(x, bottom + a * .31f, a + 7, a * .62f, CapTop, Z, 7);
                p.disc(x, top, a + 4.5f, Fill, Z, 8); p.rect(x, bottom + a * .31f, a + 4.5f, a * .62f, Fill, Z, 8);
                p.disc(x, top, a, CapDark, Z, 9); p.rect(x, bottom + a * .31f, a, a * .62f, CapDark, Z, 9);
                p.fade(x, bottom, a, a * .8f, Detail, Z, 10);
                for (int i = -2; i <= 2; i++) tri(x + i * a * .18f, bottom + a * (.3f - .06f * std::abs(i)), a * .3f, a * (i % 2 ? .42f : .62f - .06f * std::abs(i)), false, i % 2 ? Detail : Accent, 10 + (i % 2 != 0));
                glow(x, bottom + a * .35f, a * 2.1f, Glow, 12);
                for (int i = -1; i <= 1; i++) p.rect(x + i * a * .27f, bottom + a * .5f, 1.7f, a * (i ? 1.02f : 1.12f), Fill, Z, 12);
                for (float o : {.25f, .62f}) p.rect(x, bottom + a * o, a, 1.7f, Fill, Z, 12);
                if (ih > a + 26) { float hy = y + ih / 2 - 9; p.rect(x, hy, a * .8f, 7, Fill, Z, 8); box(x, hy, a * .8f, 7, 1, CapTop, 9); }
                if (wide) flanks(iw / 2 - 13);
                break;
            }
            case 1: {       // a train of gears
                float d = s * .78f;
                gear(x, y, d, Main, 7);
                if (wide) for (int a : {-1, 1}) { float e = std::min(s * .5f, iw / 2 - d * .42f); if (e > 14) gear(x + a * (d * .44f + e * .42f), y + a * s * .17f, e, CapTop, 11); }
                break;
            }
            case 2: {       // a lit triangle between two lamps
                float t = s * .72f;
                glow(x, y, t * 2, Glow, 7);
                tri(x, y, t * 1.1f, t, false, Edge, 8); tri(x, y - t * .035f, t * .92f, t * .82f, false, Detail, 9); tri(x, y - t * .1f, t * .42f, t * .38f, false, Fill, 10);
                if (wide) for (int a : {-1, 1}) { float fx = x + a * (iw / 2 - 14); p.rect(fx, bottom + 9, 14, 3, CapTop, Z, 8); tri(fx, bottom + 16, 8, 12, false, Detail, 9); tri(fx, bottom + 14, 4, 7, false, Accent, 10); glow(fx, bottom + 17, 34, Glow, 9); }
                break;
            }
            case 3: {       // a cage on a chain
                float a = s * .55f, cy = y - ih * .1f;
                p.rect(x, (cy + a / 2 + y + ih / 2) / 2, 1.4f, y + ih / 2 - cy - a / 2, CapTop, Z, 7);
                p.fade(x, cy - a / 2, a, a, CapDark, Z, 7);
                p.put(1597, x, cy - a * .16f, 0, a / 30, a / 30, Detail, Detail, Z, 8);
                for (int i = -2; i <= 2; i++) p.rect(x + i * a * .245f, cy, 1.5f, a, i % 2 ? Main : Edge, Z, 9);
                for (int b : {-1, 1}) p.rect(x, cy + b * a / 2, a + 5, 2.4f, Edge, Z, 9);
                if (wide) flanks(iw / 2 - 13);
                break;
            }
            case 5: {       // a window with tracery
                float a = std::min(s * .56f, 40.f), hh = ih * .56f;
                for (int k = wide && iw > a * 2.6f ? -1 : 0; k <= (wide && iw > a * 2.6f ? 1 : 0); k++) {
                    float wx = x + k * iw * .31f, aw = k ? a * .7f : a, ht = k ? hh * .82f : hh;
                    p.disc(wx, bottom + 4 + ht, aw + 4, CapTop, Z, 7); p.rect(wx, bottom + 4 + ht / 2, aw + 4, ht, CapTop, Z, 7);
                    p.disc(wx, bottom + 4 + ht, aw, CapDark, Z, 8); p.rect(wx, bottom + 5 + ht / 2, aw, ht, CapDark, Z, 8);
                    p.fade(wx, bottom + 5, aw, ht, Detail, Z, 9); glow(wx, bottom + ht * .7f, aw * 2.2f, Glow, 10);
                    p.rect(wx, bottom + 4 + ht * .5f + aw * .25f, 1.6f, ht + aw * .5f, Fill, Z, 11);
                    for (float o : {.33f, .68f, 1.f}) p.rect(wx, bottom + 4 + ht * o, aw, 1.6f, Fill, Z, 11);
                }
                break;
            }
            case 6: {       // a screen with a graph and a row of lights
                float sw = iw * .8f, sh = ih * .56f, sy = y + ih * .1f;
                p.rect(x, sy, sw, sh, Fill, Z, 7); box(x, sy, sw, sh, 1.3f, Edge, 9); p.fade(x, sy - sh / 2, sw, sh * .8f, CapDark, Z, 8); glow(x, sy, s * 1.5f, Glow, 8);
                int k = int(sw / 7);
                for (int i = 1; i < k; i++) { float b = sh * (.2f + .55f * (hash(i, kind) % 100) / 100.f); p.rect(x + (i - k / 2.f) * 7, sy - sh / 2 + 2 + b / 2, 4, b, i % 3 ? CapTop : Detail, Z, 9); }
                for (int i = -2; i <= 2; i++) p.rect(x + i * 9.f, bottom + ih * .1f, 5, 3, i % 2 ? Main : Detail, Z, 8);
                break;
            }
            default: {      // pipes of an organ, the hot ones in the middle
                int k = std::max(3, int(iw / 11)) | 1;
                if (k * 11 > iw) k -= 2;
                for (int i = 0; i < k; i++) {
                    float o = i - (k - 1) / 2.f, ph = ih * (.86f - .5f * std::abs(o) / k * 1.6f), px = x + o * 11;
                    p.rect(px, bottom + ph / 2, 8, ph, CapTop, Z, 7); p.rect(px, bottom + ph / 2 - .6f, 6, ph - 1.2f, Fill, Z, 8);
                    p.fade(px, bottom, 6, ph * .8f, std::abs(o) < k * .3f ? Detail : CapDark, Z, 9); p.rect(px, bottom + ph * .82f, 8, 1.6f, Edge, Z, 10);
                }
                glow(x, bottom + 8, s * 1.4f, Glow, 11);
            }
        }
    }
};

} // namespace

void drawWorks(Pen& pen, Kit kit, std::vector<WorkTile> const& tiles) {
    Works w {pen, kit};
    struct Cell { float x, y; int open; bool done = false; };
    // One raster per shape: the blocks of a shape can lie half a block beside those of another one.
    std::map<size_t, std::map<std::pair<int, int>, Cell>> shapes;
    std::map<std::pair<size_t, int>, std::pair<float, float>> origin;
    for (auto& t : tiles) {
        int phase = (int(std::lround(t.x / 15)) & 1) | (int(std::lround(t.y / 15)) & 1) << 1;
        auto [it, fresh] = origin.try_emplace({t.structure, phase}, t.x, t.y);
        shapes[t.structure * 4 + size_t(phase)][{int(std::lround((t.y - it->second.second) / 30)), int(std::lround((t.x - it->second.first) / 30))}] = {t.x, t.y, t.open};
    }
    for (auto& [id, cells] : shapes) {
        auto find = [&](int r, int c) -> Cell* { auto it = cells.find({r, c}); return it == cells.end() ? nullptr : &it->second; };
        auto seed = [&](Cell const& c) { return hash(int(c.x / 30), int(c.y / 30)); };
        auto column = [](Cell const& c) { return (c.open & East) && (c.open & West); };
        std::vector<std::array<int, 3>> posts;       // row, column, direction into the shape
        for (int up : {1, -1}) {
            int side = up > 0 ? North : South;
            for (auto& [at, cell] : cells) {
                auto [r, c] = at;
                auto fits = [&](Cell* q) { return q && !q->done && (q->open & side) && !column(*q); };
                if (!fits(&cell) || fits(find(r, c - 1))) continue;
                int n = 1;
                while (fits(find(r, c + n))) n++;
                // Posts at both ends and between the girders, those are three to five blocks long.
                std::vector<int> parts;
                if (n <= 5) parts = {n};
                else {
                    int k = std::max(1, int(std::lround((n - 1) / 5.f))), rest = n - k - 1;
                    parts.push_back(1);
                    for (int i = 0; i < k; i++) { int from = rest * i / k, to = rest * (i + 1) / k; parts.push_back(to - from); parts.push_back(1); }
                }
                int o = 0;
                bool odd = seed(cell) & 1;
                for (size_t i = 0; i < parts.size(); i++) {
                    int l = parts[i];
                    // Mirrored around the middle of the whole run.
                    int k = int(std::min(i, parts.size() - 1 - i)) / 2 + (odd ? 2 : 0) + seed(cell) % 3;
                    w.girder(cell.x + (o + (l - 1) / 2.f) * 30, cell.y, l * 30.f, up, k);
                    for (int j = 0; j < l; j++) find(r, c + o + j)->done = true;
                    if (l == 1 && n > 1) posts.push_back({r, c + o, -up});
                    o += l;
                }
            }
        }
        // Free-standing columns: a lamp at the open ends, light between them.
        for (auto& [at, cell] : cells) if (!cell.done && column(cell)) {
            auto [r, c] = at;
            int n = 0;
            while (auto q = find(r + n + 1, c)) { if (!column(*q) || q->done) break; n++; }
            cell.done = true;
            if (cell.open & (North | South)) w.lamp(cell.x, cell.y); else w.pillar(cell.x, cell.y, n + 2);
        }
        for (auto [r, c, dir] : posts) for (int i = 1;; i++) {
            auto q = find(r + dir * i, c);
            if (!q || q->done) break;
            q->done = true;
            w.pillar(q->x, q->y, i + 1);
        }
        // Rooms, from the top down.
        for (auto it = cells.rbegin(); it != cells.rend(); ++it) {
            auto [r, c] = it->first;
            auto free = [&](int rr, int cc) { auto q = find(rr, cc); return q && !q->done; };
            if (!free(r, c)) continue;
            int cw = 1, ch = 1;
            while (free(r, c - cw)) cw++;
            if (cw > 5) cw = cw < 8 ? (cw + 1) / 2 : 4;
            auto row = [&](int rr) { for (int i = 0; i < cw; i++) if (!free(rr, c - i)) return false; return true; };
            while (row(r - ch)) ch++;
            if (cw > 1 && ch > 3) ch = ch == 4 ? 2 : 3;
            for (int i = 0; i < cw; i++) for (int j = 0; j < ch; j++) find(r - j, c - i)->done = true;
            auto& a = it->second;
            w.room(a.x - (cw - 1) * 15, a.y - (ch - 1) * 15, cw, ch, hash(int(a.x / 90), int(a.y / 60)));
        }
    }
}

// A hall behind the gameplay: tall windows between dark columns, machines and chains in front of them.
void drawHall(Pen& p, Kit kit, int thrift) {
    if (thrift > 2) return;
    constexpr int BACK = -5, MID = -3;
    int n = 0;
    for (float x = 0; x < p.length; x += thrift ? 300 : 150, n += thrift ? 2 : 1) {
        float f = p.floor(x), c = std::max(p.ceiling(x) + 60, f + 300), h = c - f;
        int k = hash(n, 5);
        // The column with its ring
        p.rect(x, f + h / 2, 30, h, Near, BACK, 5); for (int s : {-1, 1}) p.rect(x + s * 11, f + h / 2, 1.2f, h, Far, BACK, 6);
        p.rect(x, f + 8, 42, 16, Near, BACK, 6); p.rect(x, f + 150, 40, 9, Near, BACK, 6); p.rect(x, f + 150, 40, 1.4f, Far, BACK, 7);
        // One storey above the other, up to the ceiling. The upper ones leave every second bay empty.
        for (int i = 0; i < (thrift ? 1 : 4) && f + 48 + i * 190.f < c - 60; i++) {
            if (i && (n + i) % 2) continue;
            float wx = x + 75, wy = f + 48 + i * 190.f;
            if (kit == Kit::Tech) {
                // Cabinets full of small lights
                p.rect(wx, wy + 48, 84, 108, Near, BACK, 2); p.rect(wx, wy + 48, 76, 100, Far, BACK, 3); p.rect(wx, wy + 48, 73, 97, Near, BACK, 4);
                for (int j = 0; j < 5; j++) {
                    p.rect(wx, wy + 10 + j * 19.f, 66, 13, Far, BACK, 5); p.rect(wx, wy + 10 + j * 19.f, 63.5f, 10.5f, Near, BACK, 6);
                    int lit = hash(n * 7 + i, j);
                    for (int q = 0; q < 5; q++) if (lit >> q & 1) p.rect(wx - 24 + q * 12.f, wy + 10 + j * 19.f, 7, 3, (lit >> (q + 6) & 3) ? Haze : Accent, BACK, 7);
                }
                p.put(1886, wx, wy + 48, 0, 3.6f, 3.6f, Light, Light, BACK, 8);
                continue;
            }
            bool gothic = kit == Kit::Gothic;
            float w = gothic ? 54 : 46, wh = gothic ? 104 : 74, top = wy + wh;
            p.disc(wx, top, w + 9, Near, BACK, 2); p.rect(wx, wy + wh / 2 - 3, w + 9, wh + 6, Near, BACK, 2);
            p.disc(wx, top, w, Far, BACK, 3); p.rect(wx, wy + wh / 2, w, wh, Far, BACK, 3);
            p.fade(wx, wy, w, wh, Haze, BACK, 4);
            if (gothic) {
                // Two lancets below a rose
                p.rect(wx, wy + wh / 2 - 6, 5, wh - 12, Near, BACK, 5); p.rect(wx, wy + wh * .3f, w, 3, Near, BACK, 5); p.rect(wx, wy + wh * .62f, w, 3, Near, BACK, 5);
                p.disc(wx, top, w * .74f, Near, BACK, 5); p.disc(wx, top, w * .62f, Haze, BACK, 6);
                for (int j = 0; j < 4; j++) p.rect(wx, top, w * .66f, 2, Near, BACK, 7, j * 45.f);
                p.disc(wx, top, w * .2f, Near, BACK, 8); p.disc(wx, top, w * .11f, Accent, BACK, 9);
            } else {
                for (int j = -1; j <= 1; j++) p.rect(wx + j * w * .26f, wy + wh / 2 + (j ? 9 : 11), 2, wh + (j ? 20 : 24), Near, BACK, 5);
                for (int j = 0; j < 5; j++) p.rect(wx, wy + 8 + j * 19.f, j == 4 ? w * .96f : w, 2, Near, BACK, 5);
            }
            p.put(1886, wx, wy + wh * .7f, 0, 3.2f, 4.2f, Light, Light, BACK, 10);
        }
        // Something different in front of every bay
        float mx = x + 75 + (k % 2 ? 44 : -44);
        if (kit == Kit::Tech) {
            for (int j = 0; j < 3; j++) p.rect(mx + j * 12.f - 12, f + h / 2, 5, h, Near, BACK, 1);
        } else switch (kit == Kit::Gothic ? 2 + (n % 2 ? 0 : k / 7 % 3) : k / 7 % 4) {
            case 0: case 1: {
                float d = 92.f + k % 3 * 26, y = f + 92 + k % 5 * 24;
                p.put(86, mx, y, 0, d / 53, d / 53, Near, Near, MID, 2);
                p.put(1886, mx, y, 0, d / 60, d / 60, Light, Light, MID, 3); p.disc(mx, y, d * .17f, Haze, MID, 4); p.disc(mx, y, d * .08f, Near, MID, 5);
                p.put(138, mx + d * .55f, y + d * .5f, 40.f * (k % 9), .9f, .9f, Near, Near, MID, 1); p.disc(mx + d * .55f, y + d * .5f, 9, Haze, MID, 2);
                break;
            }
            case 2: {
                float y = f + 178;
                for (float cy = y + 45; cy < c; cy += 62) p.put(106, mx, cy, 180, 1, 1, Near, Near, MID, 1);
                p.rect(mx, y, 34, 4, Near, MID, 2); p.rect(mx, y - 34, 34, 4, Near, MID, 2);
                for (int j = -2; j <= 2; j++) p.rect(mx + j * 7.5f, y - 17, 2, 34, Near, MID, 2);
                p.put(1597, mx, y - 25, 0, .8f, .8f, Near, Near, MID, 3);
                break;
            }
            case 4:       // a chandelier
                for (float cy = f + 262; cy < c; cy += 62) p.put(106, x + 75, cy, 180, 1, 1, Near, Near, MID, 1);
                p.rect(x + 75, f + 226, 62, 4, Near, MID, 2);
                for (int j = -2; j <= 2; j++) { p.rect(x + 75 + j * 14.f, f + 232, 4, 9, Near, MID, 2); p.rect(x + 75 + j * 14.f, f + 239, 2.6f, 6, Accent, MID, 3); p.put(1886, x + 75 + j * 14.f, f + 239, 0, .7f, .7f, Light, Light, MID, 4); }
                break;
            default:
                for (int s : {-1, 1}) p.rect(mx + s * 9, f + 85, 2.4f, 170, Near, MID, 1);
                for (int j = 0; j < 8; j++) p.rect(mx, f + 12 + j * 21.f, 18, 2, Near, MID, 1);
                for (float cy = c - 30; cy > f + 230; cy -= 62) p.put(106, mx + 34, cy, 180, 1, 1, Near, Near, MID, 1);
        }
        for (int j = 0; j < 2; j++) {
            float sx = x + hash(n, j + 11) % 150, sy = f + 40 + hash(n, j + 21) % 230, s = 5.f + hash(n, j + 31) % 4;
            p.rect(sx, sy, s, 1.1f, Accent, MID, 9); p.rect(sx, sy, 1.1f, s, Accent, MID, 9);
        }
    }
}

} // namespace deco
