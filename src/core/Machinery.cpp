// Backgrounds that are built instead of grown: few motifs, repeated on a fixed grid, floor and ceiling mirrored.
#include "Pen.hpp"

namespace deco {
namespace {
constexpr int BACK = -5, MID = -3;

// The same number for the same place, so that a pattern has no visible order but never changes.
int hash(int a, int b) { uint32_t h = uint32_t(a) * 73856093u ^ uint32_t(b) * 19349663u; h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15; return int(h & 0xffff); }
// The picture ends a little above the ceiling of the gameplay.
float top(Pen const& p, float x) { return p.ceiling(x) + 150; }
// Calls f(x, base, up) for the floor and mirrored for the ceiling.
template <class F> void both(Pen& p, float from, float step, F&& f) {
    int i = 0;
    for (float x = from; x < p.length; x += step, i++) { f(x, p.floor(x), 1.f, i); f(x, p.ceiling(x) + 45, -1.f, i); }
}

// Closes the picture behind a row of shapes at the ceiling.
void lid(Pen& p, float x, float base, float w, int slot, int zo) { p.rect(x, base + 90, w, 181, slot, MID, zo); }

// A black cogwheel with a bright rim and a coloured wheel inside. rim: slot of its outline.
void gear(Pen& p, float x, float y, float d, int rim, int z, int zo) {
    p.put(1886, x, y, 0, d / 42, d / 42, Light, Light, z, zo);
    p.put(676, x, y, 0, d / 51, d / 51, rim, Fill, z, zo + 1);
    p.disc(x, y, d * .66f, Fill, z, zo + 2);
    p.disc(x, y, d * .58f, Near, z, zo + 3);
    p.put(181, x, y, 0, d * .6f / 36, d * .6f / 36, Far, Far, z, zo + 4);
    p.disc(x, y, d * .16f, Haze, z, zo + 5);
}
void gears(Pen& p) {
    // Two discs on a bar, far away and without any outline.
    int n = 0;
    for (float x = 40; x < p.length; x += 190, n++) {
        float f = p.floor(x), y = f + (n % 2 ? 96.f : 205.f), a = n % 3 * .9f - .8f, dx = std::cos(a) * 46, dy = std::sin(a) * 46;
        p.rect(x + dx / 2, y + dy / 2, 46, 8, Near, BACK, 2, -a * 57.29578f);
        p.disc(x, y, 30, Near, BACK, 3); p.disc(x + dx, y + dy, 22, Near, BACK, 3);
    }
    n = 0;
    for (float x = 110; x < p.length; x += 260, n++) {
        float f = p.floor(x), c = p.ceiling(x) + 40, side = n % 2 ? -1.f : 1.f;
        gear(p, x, f + 6, 80, Edge, MID, 2);
        gear(p, x + 118 + side * 20, f + 168 + side * 14, 62, Edge, MID, 2);
        gear(p, x + 118 - side * 44, f + 206 + side * 14, 40, Edge, MID, 9);
        if (c - f > 330) gear(p, x + side * 60, c, 80, Edge, MID, 2);
    }
}
// The toothed line along the ground.
void teeth(Pen& p) {
    for (float x = 15; x < p.length; x += 30) {
        float f = p.floor(x);
        p.put(667, x, f + 3, 0, 1, .8f, Fill, Fill, MID, 16);
        p.put(719, x, f + 4, 0, 1, .8f, Accent, Accent, MID, 17);
    }
}

// Music notes, chains and flower wheels, floor and ceiling mirrored.
void notes(Pen& p) {
    both(p, 0, 58, [&](float x, float base, float up, int i) {
        float s = i % 3 ? .8f : 1.25f;
        p.put(i % 3 ? 20 : 18, x, base + up * 17 * s, up > 0 ? 0.f : 180.f, s * (i % 2 ? -1 : 1), s * 1.2f, Near, Near, MID, 1);
    });
    int n = 0;
    for (float x = 60; x < p.length; x += 150, n++) {
        float f = p.floor(x), y = f + 150;
        if (n % 2) {
            p.put(223, x, y, 0, 2.1f, 2.1f, Near, Near, BACK, 3); p.disc(x, y, 76, Near, BACK, 3);
            gear(p, x, y, 56, Edge, BACK, 4);
            for (int side : {-1, 1}) for (int i = 0; i < 3; i++) p.put(134, x, y + side * (78 + i * 31.f), side > 0 ? 0.f : 180.f, 1, 1, Far, Far, BACK, 2);
        } else for (int side : {-1, 1}) {
            p.put(60, x + 22, y + side * 62, 0, 1.15f, 1.15f, Far, Far, BACK, 3);
            p.rect(x - 22, y + side * 62, 32, 32, Near, BACK, 2); p.put(282, x - 22, y + side * 62, 0, 1, 1, Far, Far, BACK, 3);
            p.disc(x - 60, y + side * 90, 28, Far, BACK, 2);
        }
    }
}

void diagonals(Pen& p) {
    // Bands of bricks, all leaning the same way.
    constexpr float A = 32, L = 46, W = 38;
    float ux = std::sin(A / 57.29578f), uy = std::cos(A / 57.29578f);
    int n = 0;
    for (float x = -120; x < p.length; x += 132, n++) {
        float f = p.floor(x), h = (top(p, x) - f + 60) / uy;
        int slot = n % 2 ? Near : Far;
        for (int i = 0; i * L < h; i++) {
            float d = (i + .5f) * L - 20;
            p.rect(x + ux * d, f + uy * d, W, L - 4, slot, BACK, 1, A);
            if (n % 2 == 0 && i % 2) p.rect(x + ux * d, f + uy * d, W - 16, L - 20, Near, BACK, 2, A);
        }
    }
}

void pyramids(Pen& p) {
    both(p, 90, 210, [&](float x, float base, float up, int i) {
        if (up < 0) lid(p, x, base, 210.4f, Near, 0);
        if (up < 0) x += 105;
        for (int k = 0; k < 6; k++) {
            float w = 168 - k * 29.f, y = base + up * (k * 15 + 7.5f);
            p.rect(x, y, w, 15.4f, Far, MID, 1);
            p.rect(x, y - up * 1.6f, w - 3.2f, 15.4f, Near, MID, 2);
        }
        for (int side : {-1, 1}) p.rect(x + side * 30.f, base + up * 16, 12, 12, Far, MID, 3);
        p.rect(x, base + up * 44, 20, 20, Far, MID, 3); p.rect(x, base + up * 44, 14, 14, Near, MID, 4); p.rect(x, base + up * 44, 6, 6, i % 2 ? Far : Accent, MID, 5);
    });
}

void battlements(Pen& p) {
    both(p, 0, 90, [&](float x, float base, float up, int i) {
        if (up < 0) lid(p, x + 45, base, 90.4f, Near, 1);
        p.rect(x + 45, base + up * 8, 90.4f, 16.4f, Near, MID, 1);
        p.rect(x + 67.5f, base + up * 27, 45, 24, Near, MID, 1);
        p.rect(x + 22.5f, base + up * 15.2f, 46.6f, 1.6f, Far, MID, 2);
        p.rect(x + 67.5f, base + up * 38.2f, 46.6f, 1.6f, Far, MID, 2);
        for (float at : {45.f, 90.f}) p.rect(x + at, base + up * 26.7f, 1.6f, 24, Far, MID, 2);
        p.rect(x + 67.5f, base + up * 25, 14, 14, Far, MID, 2); p.rect(x + 67.5f, base + up * 25, 11, 11, Near, MID, 3); p.rect(x + 67.5f, base + up * 25, 4, 4, i % 2 ? Far : Accent, MID, 4);
        p.rect(x + 45, base + up * 7, 90.4f, 1, Far, MID, 2);
    });
}

void masonry(Pen& p) {
    constexpr float W = 90, H = 38;
    for (int i = 0; i * W < p.length + W; i++) {
        float f = p.floor(i * W);
        for (int j = int(std::floor(f / H)); j * H < top(p, i * W); j++) {
            float x = i * W + (j & 1 ? W / 2 : 0), y = (j + .5f) * H;
            int h = hash(i, j) % 9;
            p.rect(x, y, W - 4, H - 4, h == 0 ? Far : Near, BACK, 1);
            p.rect(x, y + H / 2 - 3, W - 4, 2, Far, BACK, 2);      // the upper edge catches the light
            if (h == 4) p.rect(x, y, W - 26, H - 20, Far, BACK, 2);
        }
    }
}

void streaks(Pen& p) {
    for (int i = 0; i * 34.f < p.length; i++) {
        int h = hash(i, 3);
        float x = i * 34.f, y = p.floor(x) + 60 + h % 5 * 62, l = 90 + h / 7 % 3 * 55.f;
        p.fade(x, y, h % 4 ? 1.6f : 3.4f, l, h % 4 ? Light : Haze, BACK, 9);
        if (h % 4 == 0) p.rect(x, y, 3.4f, 5, Accent, BACK, 9);
    }
}

// Rolling liquid at the bottom and the top, large flat shapes behind it, bubbles in between.
void waves(Pen& p) {
    for (int i = 0; i * 130.f < p.length; i++) {
        float x = i * 130.f + 40, f = p.floor(x), t = top(p, x);
        int h = hash(i, 9);
        for (int k = 0; k < 3; k++) {
            float w = 90 + (h >> k & 3) * 26.f, y = f + 70 + k * 96.f + (h >> (k + 3) & 1) * 30;
            if (y > t) break;
            p.rect(x, y, w, 58, Near, BACK, 1); p.put(693, x + w / 2 + 14, y, 90, 58.f / 30, 28.f / 30, Near, Near, BACK, 1); p.put(693, x - w / 2 - 14, y, 270, 58.f / 30, 28.f / 30, Near, Near, BACK, 1);
        }
        p.disc(x + 20, f + 120 + h % 7 * 22, 7 + h % 3 * 3.f, Haze, BACK, 5); p.disc(x + 74, f + 90 + h % 5 * 31, 5, Haze, BACK, 5);
    }
    both(p, 0, 34, [&](float x, float base, float up, int i) {
        float d = i % 3 == 1 ? 46.f : 32.f;
        if (up < 0) lid(p, x, base, 34.4f, Far, 2);
        p.disc(x, base + up * 5, d + 3, Haze, MID, 1); p.disc(x, base + up * 5, d, Far, MID, 2);
        p.disc(x + d * .1f, base + up * 9, d * .22f, Haze, MID, 3);
    });
}

void thornrows(Pen& p) {
    static constexpr int ID[] {124, 123, 125, 127, 125, 123};
    both(p, 10, 23, [&](float x, float base, float up, int i) {
        int id = ID[i % 6];
        float h = id == 127 ? 17.f : 30.f, s = i % 6 == 1 ? 1.5f : 1.15f;
        p.put(id, x, base + up * h * s * .44f, up > 0 ? 0.f : 180.f, s * (i % 2 ? -1 : 1), s, i % 3 ? Frame : Near, Frame, MID, i % 3 ? 3 : 2);
    });
    both(p, 60, 120, [&](float x, float base, float up, int) {
        if (up < 0) lid(p, x, base, 120.4f, Frame, 3);
        p.fade(x, up > 0 ? base : base - 74, 120, 74, Light, MID, 0, up < 0);
        p.rect(x, base + up * 1.2f, 120, 2.4f, Far, MID, 4);
    });
}

void diamonds(Pen& p) {
    for (int i = 0; i * 40.f < p.length; i++) {
        float x = i * 40.f, f = p.floor(x);
        for (int j = int(std::floor(f / 80)); j * 80.f < top(p, x); j++) {
            float y = j * 80.f + (i % 2 ? 40 : 0);
            if ((i / 2 + j) & 1) { p.rect(x, y, 38, 38, Far, BACK, 1, 45); p.rect(x, y, 33, 33, Near, BACK, 2, 45); }
            else p.rect(x, y, 38, 38, Near, BACK, 1, 45);
            p.rect(x, y, 9, 9, Far, BACK, 3, 45);
        }
    }
}

void garlands(Pen& p) {
    constexpr float W = 240;
    int n = 0;
    for (float x = 0; x < p.length; x += W, n++) {
        float y0 = p.ceiling(x) + 30, y1 = p.ceiling(x + W) + 30, sag = n % 2 ? 95.f : 60.f;
        constexpr int N = 17;
        auto at = [&](float t) { return std::pair{x + W * t, y0 + (y1 - y0) * t - 4 * sag * t * (1 - t)}; };
        for (int i = 0; i < N; i++) {
            auto [ax, ay] = at(float(i) / N); auto [bx, by] = at(float(i + 1) / N);
            float l = std::hypot(bx - ax, by - ay), rot = -std::atan2(by - ay, bx - ax) * 57.29578f, cx = (ax + bx) / 2, cy = (ay + by) / 2;
            if (i % 2) p.rect(cx, cy, l * 1.25f, 3.4f, Far, MID, 5, rot);
            else { p.rect(cx, cy, l * 1.1f, 10, Far, MID, 6, rot); p.rect(cx, cy, l * .6f, 4, Frame, MID, 7, rot); }
        }
        p.rect(x, y0, 22, 22, Far, MID, 8, 45); p.rect(x, y0, 15, 15, Frame, MID, 9, 45); p.rect(x, y0, 6, 6, Accent, MID, 10, 45);
    }
}

void pillars(Pen& p) {
    int n = 0;
    for (float x = 75; x < p.length; x += 180, n++) {
        float f = p.floor(x), t = top(p, x), h = t - f, w = n % 2 ? 40.f : 62.f;
        p.rect(x, f + h / 2, w, h, Near, BACK, 2);
        for (int side : {-1, 1}) { p.rect(x + side * (w / 2 - .8f), f + h / 2, 1.6f, h, Far, BACK, 3); p.rect(x + side * (w / 2 - 6), f + h / 2, .9f, h, Far, BACK, 3); }
        for (float y = std::floor(f / 64) * 64 + 32; y < t; y += 64) {
            float s = w * .46f;
            if (n % 2) { p.rect(x, y, s, s, Far, BACK, 4); p.rect(x, y, s - 3, s - 3, Frame, BACK, 5); p.rect(x, y, s * .36f, s * .36f, Far, BACK, 6); }
            else { p.put(3034, x, y + 1, 0, s / 24, s / 24, Far, Frame, BACK, 4); p.put(3034, x, y - 2, 0, s / 58, s / 58, Far, Far, BACK, 5); }
            p.rect(x, y + 32, w - 12, 1.2f, Far, BACK, 4);
        }
    }
}
}

void drawPattern(Pen& p, Backdrop scene) {
    // Without cogwheels that are half inside of a block.
    Pen free = p; free.add = [&](Out o) { if (!p.solid(o.x, o.y) && !p.solid(o.x, o.y + 25)) p.add(std::move(o)); };
    switch (scene) {
        case Backdrop::Gears: gears(free); return teeth(free);
        case Backdrop::Notes: return notes(free);
        case Backdrop::Diagonals: return diagonals(p);
        case Backdrop::Pyramids: return pyramids(p);
        case Backdrop::Battlements: return battlements(p);
        case Backdrop::Masonry: return masonry(p);
        case Backdrop::Streaks: return streaks(p);
        case Backdrop::Waves: return waves(p);
        case Backdrop::Thornrows: return thornrows(p);
        case Backdrop::Diamonds: return diamonds(p);
        case Backdrop::Garlands: return garlands(p);
        case Backdrop::Pillars: return pillars(p);
        default: return;
    }
}

} // namespace deco
