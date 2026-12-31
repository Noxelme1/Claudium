// Backgrounds and block faces that belong to one style only.
#include "Pen.hpp"

namespace deco {
namespace {
constexpr int BACK = -5, MID = -3;
constexpr float RAD = 3.14159265f / 180;

int hash(int a, int b) { uint32_t h = uint32_t(a) * 73856093u ^ uint32_t(b) * 19349663u; h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15; return int(h & 0xffff); }
void line(Pen const& p, float ax, float ay, float bx, float by, float w, int slot, int z, int zo) {
    p.rect((ax + bx) / 2, (ay + by) / 2, std::hypot(bx - ax, by - ay) + w * .6f, w, slot, z, zo, -std::atan2(by - ay, bx - ax) / RAD);
}
void mist(Pen& p, float height, int z, int zo) {
    for (float x = 0; x < p.length; x += MAX_W / 3) p.fade(x + MAX_W / 6, p.floor(x + MAX_W / 6) - 2, MAX_W / 3, height, Haze, z, zo);
}

// ---- Orbit: ringed planets, moons on their paths, a cratered surface in front.
void crater(Pen& p, float x, float y, float d, int z, int zo, int dark, int lit) { p.put(497, x - d * .04f, y + d * .06f, 0, d / 50, d * .72f / 50, lit, lit, z, zo); p.put(497, x, y, 0, d * .9f / 50, d * .62f / 50, dark, dark, z, zo + 1); }
void orrery(Pen& p) {
    auto& r = p.rng;
    for (int i = 0, n = int(p.length / 46); i < n; i++) {
        float x = r.range(0, p.length), y = p.floor(x) + r.range(90, 330), s = r.range(1.2f, 3);
        p.rect(x, y, s * 3, s * .6f, Haze, BACK, 1); p.rect(x, y, s * .6f, s * 3, Haze, BACK, 1);
    }
    int k = r.pick(2);
    for (float x = r.range(130, 230); x < p.length; x += r.range(330, 450), k++) {
        float y = p.floor(x) + r.range(150, 215), d = k % 2 ? r.range(82, 104) : r.range(120, 150), tilt = r.range(12, 26) * (r.next() < .5f ? -1 : 1);
        float c = std::cos(tilt * RAD), s = std::sin(tilt * RAD);
        auto at = [&](float a, float rx, float ry) { float u = std::cos(a) * rx, v = std::sin(a) * ry; return Pen::P{x + u * c + v * s, y - u * s + v * c}; };
        p.put(1886, x, y, 0, d / 24, d / 24, Light, Light, BACK, 1);
        // The path of its moons.
        float R = d * 1.32f + 40, Q = R * .3f;
        constexpr int N = 30;
        for (int i = 0; i < N; i++) if (i % 5 != 4) {
            auto a = at(i * 2 * 3.14159f / N, R, Q), b = at((i + 1) * 2 * 3.14159f / N, R, Q);
            line(p, a.x, a.y, b.x, b.y, 1.3f, Far, BACK, i < N / 2 ? 2 : 14);
        }
        // Night side first, the day lies on it, then bands of cloud.
        p.disc(x, y, d, Near, BACK, 4);
        p.disc(x - d * .06f, y + d * .06f, d * .86f, Far, BACK, 5);
        if (k % 2) for (auto [u, v, w] : {std::array{-.2f, .16f, .24f}, {.14f, -.12f, .3f}, {-.16f, -.24f, .13f}, {.17f, .24f, .12f}}) crater(p, x + u * d, y + v * d, w * d, BACK, 6, Near, Haze);
        else {
            for (auto [v, h] : {std::pair{.25f, .07f}, {.08f, .035f}, {-.14f, .09f}, {-.31f, .04f}}) {
                float w = 2 * std::sqrt(std::max(.001f, .425f * .425f - (std::abs(v) + h / 2) * (std::abs(v) + h / 2))) * d;
                p.rect(x - d * .06f + v * d * s, y + d * .06f + v * d * c, w, h * d, h > .06f ? Near : Haze, BACK, 6, tilt);
            }
            // The ring: behind the planet at the top, in front of it at the bottom.
            for (auto [rx, w, slot] : {std::tuple{.98f, 5.f, int(Haze)}, {.85f, 2.6f, int(Near)}, {.76f, 3.f, int(Haze)}}) for (int i = 0; i < 28; i++) {
                auto a = at(i * 2 * 3.14159f / 28, rx * d, rx * d * .24f), b = at((i + 1) * 2 * 3.14159f / 28, rx * d, rx * d * .24f);
                line(p, a.x, a.y, b.x, b.y, w, slot, BACK, i < 14 ? 3 : 10);
            }
        }
        float a0 = r.range(0, 6.28f);
        for (int i = 0; i < 3; i++) {
            float a = a0 + i * 2.2f, m = i == 0 ? 24.f : i == 1 ? 15.f : 9.f; auto q = at(a, R, Q);
            p.disc(q.x, q.y, m, i == 1 ? Accent : Near, BACK, 15); p.disc(q.x - m * .1f, q.y + m * .1f, m * .74f, i == 1 ? Light : Haze, BACK, 16);
        }
    }
    // The ground of a moon.
    for (float x = r.range(-20, 30); x < p.length; x += r.range(90, 150)) {
        float w = r.range(150, 230), h = r.range(38, 72), f = p.floor(x);
        p.put(497, x, f + 1.5f, 0, w / 50, h * 2 / 50, Far, Far, MID, 1); p.put(497, x, f, 0, w / 50, h * 2 / 50, Near, Near, MID, 2);
        for (int i = 0; i < 2; i++) crater(p, x + (i ? .2f : -.17f) * w + r.range(-8, 8), f + h * r.range(.35f, .62f), r.range(12, 26), MID, 3, Frame, Far);
    }
}

// ---- Glass: a palace of glass, halls with a gable and with a dome in turns.
void greenhouse(Pen& p) {
    auto& r = p.rng;
    int k = r.pick(2);
    for (float x = r.range(20, 70); x < p.length; k++) {
        bool dome = k % 2;
        int n = dome ? 6 : 5;
        float pane = dome ? 30.f : 34.f, w = n * pane, wall = r.range(84, 128), m = x + w / 2, f = p.floor(m), roof = dome ? w / 2 : r.range(56, 78);
        if (m > p.length) break;
        auto height = [&](float u) { u = std::min(1.f, std::abs(u)); return wall + (dome ? std::sqrt(1 - u * u) : 1 - u) * roof; };
        p.put(1886, m, f + wall, 0, w / 38, w / 38, Light, Light, BACK, 1);
        p.rect(m, f + wall / 2, w, wall, Far, BACK, 2);
        if (dome) p.disc(m, f + wall, w, Far, BACK, 2); else p.peak(m, f + wall, w, roof, Far, Far, BACK, 2);
        // Plants behind the panes.
        for (int i = 0; i < 4; i++) {
            float px = x + w * (i + .5f) / 4 + r.range(-8, 8), h = r.range(30, 74);
            p.rect(px, f + h / 2, 2.4f, h, Near, BACK, 3);
            for (int j = 0; j < 5; j++) p.put(497, px + (j - 2) * 6.5f, f + h - std::abs(j - 2) * 4, (j - 2) * 34.f, 7.f / 50, 25.f / 50, Near, Near, BACK, 3);
        }
        // Panes that catch the light, each with a bright streak.
        int rows = std::max(2, int(wall / 36));
        float ph = wall / rows;
        for (int i = 0; i < n; i++) for (int j = 0; j < rows; j++) {
            int h = hash(i + int(x), j);
            float cx = x + (i + .5f) * pane, cy = f + (j + .5f) * ph;
            if (h % 5 < 2) p.rect(cx, cy, pane, ph, h % 5 ? Haze : Near, BACK, 4);
            if (h % 7 < 3) { p.rect(cx - 3, cy, 4.5f, ph * .66f, Haze, BACK, 5, 32); p.rect(cx + 5, cy - 1, 1.6f, ph * .5f, Haze, BACK, 5, 32); }
        }
        for (int i = 0; i <= n; i++) { float u = i * 2.f / n - 1, h = height(u); p.rect(x + i * pane, f + h / 2, i % n ? 1.8f : 4.f, h, Haze, BACK, 6); }
        for (int j = 1; j <= rows; j++) p.rect(m, f + j * ph, w + (j == rows ? 10 : 0), j == rows ? 5.f : 1.8f, Haze, BACK, 7);
        int S = dome ? 16 : 2;
        for (int i = 0; i < S; i++) {
            auto at = [&](int q) { return dome ? Pen::P{m - std::cos(q * 3.14159f / S) * w / 2, f + wall + std::sin(q * 3.14159f / S) * w / 2} : Pen::P{x + q * w / 2, f + height(q - 1.f)}; };
            auto a = at(i), b = at(i + 1); line(p, a.x, a.y, b.x, b.y, 4, Haze, BACK, 7);
        }
        if (dome) p.rect(m, f + wall + roof * .5f, w * .866f, 1.8f, Haze, BACK, 6); else p.rect(m, f + wall + roof * .45f, w * .55f, 1.8f, Haze, BACK, 6);
        p.rect(m, f + wall + roof + 11, 2.4f, 22, Haze, BACK, 7); p.disc(m, f + wall + roof + 24, 8, Accent, BACK, 8);
        x += w + r.range(16, 60);
    }
    mist(p, 60, BACK, 9);
    // Hedges cut into balls in front of it.
    for (float x = r.range(0, 40); x < p.length; x += r.range(70, 150)) {
        float f = p.floor(x), d = r.range(26, 42);
        p.rect(x, f + 9, 3, 18, Near, MID, 1); p.disc(x, f + 14 + d / 2, d, Near, MID, 2); p.disc(x - d * .1f, f + 14 + d * .6f, d * .7f, Far, MID, 3); p.rect(x, f + 5, 20, 10, Near, MID, 2); p.rect(x, f + 10, 24, 2.4f, Haze, MID, 3);
    }
}

// ---- Monochrome: columns seen at an angle, every side in its own grey.
void column(Pen& p, float x, float bottom, float y, float a, int top, int left, int right, int z, int zo) {
    float b = a / 2, h = y - b - bottom;
    p.peak(x, y, a * 2, b, top, top, z, zo + 1); p.peak(x, y + .4f, a * 2, b + .4f, top, top, z, zo + 1, true);
    if (h > 0) { p.rect(x - a / 2, bottom + h / 2 + .3f, a + .3f, h + .6f, left, z, zo); p.rect(x + a / 2, bottom + h / 2 + .3f, a + .3f, h + .6f, right, z, zo); }
    p.put(693, x - a / 2, y - b / 2, 90, b / 30, a / 30, left, left, z, zo); p.put(693, x + a / 2, y - b / 2, 0, a / 30, b / 30, right, right, z, zo);
}
void cubes(Pen& p) {
    constexpr float A = 37;
    for (int row = 0; row < 3; row++) {
        int z = row == 2 ? MID : BACK, zo = 2 + row * 3;
        for (int i = 0; i * A * 2 < p.length + A; i++) {
            float x = i * A * 2 + (row % 2 ? A : 0), f = p.floor(x);
            int h = hash(i / 2 * 2 + row * 7, row) % 4 + hash(i, row + 9) % 3;
            if (row == 2 && h > 3) continue;
            column(p, x, f - 2, f + (row == 0 ? 105 : row == 1 ? 48 : 16) + h * A * (row == 2 ? .35f : .75f), A, Haze, Far, Near, z, zo);
        }
        if (row < 2) mist(p, row ? 60.f : 120.f, BACK, zo + 2);
    }
    // Single cubes in the air, one of them in colour.
    auto& r = p.rng;
    for (float x = r.range(60, 180); x < p.length; x += r.range(190, 330)) {
        float y = p.floor(x) + r.range(255, 330), a = r.range(13, 24);
        column(p, x, y - a * 1.5f, y, a, Haze, Far, Near, BACK, 14);
        p.put(693, x - a / 2, y - a * 1.75f, 270, a / 60, a / 30, Far, Far, BACK, 14); p.put(693, x + a / 2, y - a * 1.75f, 180, a / 30, a / 60, Near, Near, BACK, 14);
        if (r.next() < .5f) { float c = a * .4f, u = x + a * 2, v = y - a; column(p, u, v - c * 1.5f, v, c, Accent, Far, Near, BACK, 14); p.put(693, u - c / 2, v - c * 1.75f, 270, c / 60, c / 30, Far, Far, BACK, 14); p.put(693, u + c / 2, v - c * 1.75f, 180, c / 30, c / 60, Near, Near, BACK, 14); }
    }
}

// ---- Circuit: a board with chips, bundles of traces run from one to the next.
void board(Pen& p) {
    auto& r = p.rng;
    float px = -120, py = p.floor(0) + 150; int k = 0;
    for (float x = r.range(70, 130); x < p.length - 60; k++) {
        float w = 30 * (3 + r.pick(3)), h = 30 * (2 + r.pick(3)), y = p.floor(x) + r.range(80, 260), l = x - w / 2, right = px;
        // Seven lines leave the last chip, bend by 45 degrees and arrive here.
        float room = l - 9 - right, dy = y - py, bend = std::min(std::abs(dy), std::max(0.f, room - 40)), start = right + 20 + (room - 40 - bend) * .5f, end = py + (dy < 0 ? -bend : bend);
        for (int i = -3; i <= 3; i++) {
            float o = i * 7.f, turn = (dy < 0 ? 1 : -1) * o * .414f;
            int slot = i == 0 ? Light : Far;
            if (std::abs(end - y) > 25) end = y;
            line(p, right, py + o, start + turn, py + o, 1.5f, slot, BACK, 2);
            line(p, start + turn, py + o, start + turn + std::max(1.f, bend), end + o, 1.5f, slot, BACK, 2);
            line(p, start + turn + std::max(1.f, bend), end + o, l - 9, end + o, 1.5f, slot, BACK, 2);
        }
        // Some end on the way, in a hole.
        for (int i = 0; i < 3; i++) {
            float vx = x + r.range(-w * .4f, w * .4f), side = i % 2 ? 1.f : -1.f, len = r.range(26, 90), sx = r.range(-1, 1) > 0 ? 14.f : -14.f, y0 = y + side * (h / 2 + 8);
            line(p, vx, y0, vx, y0 + side * len, 1.5f, Far, BACK, 2); line(p, vx, y0 + side * len, vx + sx, y0 + side * (len + 14), 1.5f, Far, BACK, 2);
            p.disc(vx + sx, y0 + side * (len + 14), 11, Far, BACK, 3); p.disc(vx + sx, y0 + side * (len + 14), 5.5f, i ? Near : Accent, BACK, 4);
        }
        // The chip with its legs.
        for (int i = -3; i <= 3; i++) if (std::abs(i * 7.f) < h / 2 - 4) for (int s : {-1, 1}) p.rect(x + s * (w / 2 + 4), y + i * 7.f, 9, 3.6f, Far, BACK, 4);
        for (float u = -w / 2 + 11; u < w / 2 - 6; u += 11) for (int s : {-1, 1}) p.rect(x + u, y + s * (h / 2 + 4), 4, 8, Far, BACK, 4);
        p.rect(x, y, w, h, Far, BACK, 5); p.rect(x, y, w - 3.5f, h - 3.5f, Near, BACK, 6);
        p.disc(l + 9, y + h / 2 - 9, 5, Far, BACK, 7);
        if (k % 2) { p.put(1886, x, y, 0, h / 44, h / 44, Light, Light, BACK, 7); p.rect(x, y, h * .5f, h * .5f, Far, BACK, 8); p.rect(x, y, h * .5f - 3, h * .5f - 3, Near, BACK, 9); for (int i = -1; i <= 1; i++) for (int j = -1; j <= 1; j++) p.rect(x + i * h * .13f, y + j * h * .13f, h * .08f, h * .08f, (i + j) % 2 ? Far : Accent, BACK, 10); }
        else for (int i = 0; i < 3; i++) p.rect(x - w * .06f * i, y + (i - 1) * -9.f, w * (.55f - .12f * i), 3, Far, BACK, 7);
        // Parts that stand on the lower edge of the picture.
        for (int i = 0; i < 2; i++) {
            float cx = x + r.range(-60, 100), f = p.floor(cx), ch = r.range(24, 46);
            if (i) { p.rect(cx, f + ch / 2, 22, ch, Far, MID, 1); p.rect(cx, f + ch / 2, 19, ch - 3, Near, MID, 2); p.rect(cx - 5, f + ch / 2, 3, ch - 8, Far, MID, 3); p.rect(cx, f + ch - 7, 22, 1.6f, Far, MID, 3); }
            else { p.rect(cx, f + 10, 40, 13, Far, MID, 1); p.rect(cx, f + 10, 26, 10, Near, MID, 2); p.rect(cx - 15, f + 2, 3, 6, Far, MID, 1); p.rect(cx + 15, f + 2, 3, 6, Far, MID, 1); }
        }
        px = x + w / 2 + 9; py = y; x += w / 2 + r.range(130, 210) + 60;
    }
}

// ---- Relic: what is left of a temple, a stone wheel half in the ground behind it.
void ruins(Pen& p) {
    auto& r = p.rng;
    for (float x = r.range(150, 300); x < p.length; x += r.range(560, 760)) {
        float d = r.range(290, 350), y = p.floor(x) + d * .2f;
        p.put(1886, x, y + 20, 0, d / 28, d / 28, Light, Light, BACK, 1); p.put(1886, x, y + 20, 0, d / 50, d / 50, Light, Light, BACK, 1);
        p.disc(x, y, d, Near, BACK, 2); p.disc(x, y, d * .93f, Far, BACK, 3); p.disc(x, y, d * .72f, Near, BACK, 4); p.disc(x, y, d * .69f, Far, BACK, 5); p.disc(x, y, d * .34f, Near, BACK, 6);
        for (int i = 0; i < 20; i++) {
            float a = (i + .5f) * 18 * RAD, c = std::cos(a), s = std::sin(a);
            if (s < -.45f) continue;
            float u = x + c * d * .413f, v = y + s * d * .413f, rot = 90 - (i + .5f) * 18;
            p.rect(x + c * d * .505f, y + s * d * .505f, 15, 11, Near, BACK, 2, rot);
            // One sign per field, a few of them still glow.
            int slot = i % 6 == 2 ? Accent : Near;
            p.rect(u, v, 14, 3, slot, BACK, 6, rot); p.rect(u + c * 7, v + s * 7, i % 2 ? 4.f : 14.f, 3, slot, BACK, 6, rot); p.rect(u - c * 7, v - s * 7, i % 3 ? 14.f : 4.f, 3, slot, BACK, 6, rot);
        }
        for (int i = 0; i < 8; i++) { float a = i * 45 * RAD; if (std::sin(a) > -.5f) p.put(693, x + std::cos(a) * d * .25f, y + std::sin(a) * d * .25f, 45 - i * 45.f, .9f, .9f, Near, Near, BACK, 6); }
        p.disc(x, y + d * .02f, d * .13f, Haze, BACK, 7); p.put(497, x, y + d * .02f, 0, d * .035f / 50, d * .13f / 50, Frame, Frame, BACK, 8);
    }
    mist(p, 120, BACK, 9);
    // Columns, some still carry their beam, others are broken off.
    for (float x = r.range(0, 60); x < p.length;) {
        int n = 1 + r.pick(4); bool whole = n > 1 && r.next() < .7f;
        constexpr float GAP = 62, W = 21;
        float H = r.range(120, 185);
        for (int i = 0; i < n; i++) {
            float cx = x + i * GAP, f = p.floor(cx), h = whole ? H + p.floor(x) - f : H * r.range(.3f, .95f);
            if (h < 20) continue;
            p.rect(cx, f + h / 2, W, h, Near, BACK, 11);
            for (int j = -1; j <= 1; j++) p.rect(cx + j * 6.f, f + h / 2 - 2, 1.5f, h - 14, Far, BACK, 12);
            p.rect(cx, f + 4, W + 12, 8, Near, BACK, 12); p.rect(cx, f + 11, W + 5, 5, Near, BACK, 12);
            if (whole) { p.rect(cx, f + h - 4, W + 14, 8, Near, BACK, 12); p.rect(cx, f + h - 11, W + 6, 5, Near, BACK, 12); }
            else { p.put(693, cx, f + h + 5, i % 2 ? 90.f : 0.f, i % 2 ? 11.f / 30 : W / 30, i % 2 ? W / 30 : 11.f / 30, Near, Near, BACK, 11); p.rect(cx + 24, f + 7, 24, 14, Near, BACK, 12, 14); p.rect(cx + 24, f + 7, 1.5f, 14, Far, BACK, 13, 14); }
        }
        if (whole) {
            float f = p.floor(x), mid = x + (n - 1) * GAP / 2, len = (n - 1) * GAP + 46;
            p.rect(mid, f + H + 9, len, 18, Near, BACK, 12); p.rect(mid, f + H + 20, len + 12, 5, Near, BACK, 12); p.rect(mid, f + H + 17, len + 6, 1.4f, Far, BACK, 13);
            for (float u = -len / 2 + 14; u < len / 2 - 8; u += 21) { p.rect(mid + u, f + H + 8, 9, 9, Far, BACK, 13); p.rect(mid + u, f + H + 8, 4, 4, hash(int(mid + u), 3) % 5 ? Near : Accent, BACK, 14); }
            for (int i = 0; i < 2; i++) { float u = r.range(-len * .4f, len * .4f), h = r.range(18, 54); p.rect(mid + u, f + H - h / 2, 1.6f, h, Near, BACK, 13); for (float v = 6; v < h; v += 9) p.put(497, mid + u + 3, f + H - v, 40, .16f, .08f, Near, Near, BACK, 13); }
        }
        x += (n - 1) * GAP + r.range(80, 170);
    }
    // A leaning obelisk with an inscription now and then.
    for (float x = r.range(120, 320); x < p.length; x += r.range(330, 560)) {
        float f = p.floor(x), h = r.range(78, 118), t = r.range(-7, 7), c = std::cos(t * RAD), s = std::sin(t * RAD);
        auto put = [&](float u, float v, float w, float e, int slot, int zo) { p.rect(x + u * c + v * s, f - 4 - u * s + v * c, w, e, slot, MID, zo, t); };
        put(0, h / 2, 27, h, Far, 1); put(1.3f, h / 2, 24, h, Near, 2);
        for (int side : {-1, 1}) p.put(693, x + side * 6.75f * c + (h + 8) * s, f - 4 - side * 6.75f * s + (h + 8) * c, (side < 0 ? 0.f : 90.f) + t, side < 0 ? 13.5f / 30 : 16.f / 30, side < 0 ? 16.f / 30 : 13.5f / 30, side < 0 ? Far : Near, Near, MID, 2);
        for (int i = 0; i < 4; i++) { float v = h - 14 - i * 16; int q = hash(int(x), i) % 3; put(0, v, 11, 2.2f, Accent, 4); put(q == 0 ? -4.4f : q == 1 ? 4.4f : 0, v - 4, 2.2f, 8, Accent, 4); if (q == 2) put(0, v - 8, 6, 2.2f, Accent, 4); }
        p.put(1886, x + h * .55f * s, f + h * .55f, 0, 1.6f, 1.9f, Glow, Glow, MID, 3);
    }
}

// ---- Block faces. s: size of the tile, 1 is a whole block.
struct Face {
    Pen& p; WorkTile const& t; float s;
    int h = hash(int(std::floor(t.x / 15)), int(std::floor(t.y / 15)));
    void rect(float x, float y, float w, float e, int slot, int zo, float rot = 0) const { p.rect(t.x + x * s, t.y + y * s, w * s, e * s, slot, 5, zo, rot); }
    void disc(float x, float y, float d, int slot, int zo) const { p.disc(t.x + x * s, t.y + y * s, d * s, slot, 5, zo); }

    // The moon from new to full, one step further with every tile.
    void moon() const {
        int phase = ((int(std::floor(t.x / (30 * s))) + int(std::floor(t.y / (30 * s)))) % 6 + 6) % 6, lit = t.open ? Edge : Texture;
        float o = std::array{0.f, 3.6f, 7.f, 30.f, -7.f, -3.6f}[phase];
        disc(0, 0, 15, lit, 3);
        if (phase == 0) disc(0, 0, 12.6f, Fill, 4);
        else if (phase == 3) { disc(-3, 2, 5, Shade, 4); disc(3.6f, -2.5f, 4, Shade, 4); disc(2.5f, 4.5f, 2.5f, Shade, 4); }
        else disc(o, 0, 14.4f, Fill, 4);
        if (s == 1) { if (!(t.open & 2)) rect(15, 0, 3, 3, Shade, 3, 45); if (!(t.open & 1)) rect(0, 15, 3, 3, Shade, 3, 45); }     // towards the next ones only
    }
    // A thick glass brick: bright rim at the top left, a lens in the middle.
    void brick() const {
        rect(0, 0, 28, 28, Texture, 2); rect(1, -1, 25, 25, Shade, 3); rect(.4f, -.4f, 23, 23, Texture, 4); rect(0, 0, 17, 17, h % 3 ? Fill : Texture, 5);
        p.put(693, t.x + 2.4f * s, t.y - 2.4f * s, 0, 12.f * s / 30, 12.f * s / 30, h % 3 ? Texture : Shade, Texture, 5, 6);
        rect(-11.5f, 2, 1.8f, 17, Edge, 7); rect(-3, 11.5f, 17, 1.8f, Edge, 7); rect(8, 11.5f, 2, 1.8f, Edge, 7);
        if (h % 4 == 0) { rect(-3, 2, 2.6f, 11, Edge, 7, 45); rect(1, -1, 1, 9, Edge, 7, 45); }
    }
    // Bands over and under each other.
    void weave() const {
        bool across = (int(std::floor(t.x / (30 * s))) + int(std::floor(t.y / (30 * s)))) & 1;
        for (int i = -1; i <= 1; i++) {
            float o = i * 10.f;
            if (across) { rect(0, o, 30, 8, Texture, 3); rect(0, o + 2.6f, 30, 1.2f, Shade, 4); for (int e : {-1, 1}) rect(e * 13.4f, o, 3.4f, 8, CapDark, 5); }
            else { rect(o, 0, 8, 30, CapDark, 3); rect(o - 2.6f, 0, 1.2f, 30, Texture, 4); for (int e : {-1, 1}) rect(o, e * 13.4f, 8, 3.4f, Fill, 5); }
        }
    }
    // Contacts along the border, traces and parts inside.
    void pins() const {
        for (int i = 0; i < 4; i++) if (t.open >> i & 1) for (int j = -1; j <= 1; j++) {
            float dx = std::array{0, 1, 0, -1}[i], dy = std::array{1, 0, -1, 0}[i], o = j * 9.f;
            rect(dx * 10.5f + dy * o, dy * 10.5f + dx * o, dx ? 7.f : 4.6f, dx ? 4.6f : 7.f, j ? CapDark : CapTop, 4);
            rect(dx * 5 + dy * o, dy * 5 + dx * o, dx ? 5.f : 1.3f, dx ? 1.3f : 5.f, CapDark, 3);
        }
        if (t.open) { if (h % 3 == 0) { disc(0, 0, 7, CapTop, 5); disc(0, 0, 3.6f, Fill, 6); } else rect(0, 0, t.open & 5 ? 22.f : 1.3f, t.open & 5 ? 1.3f : 22.f, CapDark, 3); return; }
        switch (h % 4) {
            case 0: for (int j = -1; j <= 1; j++) for (int e : {-1, 1}) { rect(e * 11.f, j * 6.f, 5, 2, CapDark, 4); } rect(0, 0, 18, 20, CapDark, 4); rect(0, 0, 15.5f, 17.5f, Fill, 5); disc(-4, 5, 3, CapTop, 6); break;
            case 1: for (int j = -1; j <= 1; j++) rect(0, j * 7.f, 30, 1.3f, CapDark, 3); break;
            case 2: rect(0, 0, 42, 1.3f, CapDark, 3, 45); disc(0, 0, 9, CapDark, 4); disc(0, 0, 4.5f, Fill, 5); break;
            default: for (int j = -1; j <= 1; j++) rect(j * 7.f, 0, 1.3f, 30, CapDark, 3); rect(0, 0, 22, 7, Shade, 4); rect(0, 0, 14, 4.6f, Fill, 5); break;
        }
    }
    // Stone slabs with a sign cut into each, some are lit from inside.
    void glyph() const {
        bool lit = h % 4 == 0;
        int c = lit ? Accent : Shade;
        rect(0, 0, 27, 27, Texture, 2); rect(.9f, -.9f, 25, 25, Main, 3); rect(0, 0, 23, 23, Fill, 4);
        if (lit) p.put(1886, t.x, t.y, 0, .75f * s, .75f * s, Glow, Glow, 5, 5);
        switch (h / 4 % 7) {
            case 0: rect(0, 0, 15, 15, c, 6, 45); rect(0, 0, 11, 11, Fill, 7, 45); rect(0, 0, 4.5f, 4.5f, c, 8, 45); break;                              // eye
            case 1: rect(0, 6.5f, 15, 2.2f, c, 6); rect(6.4f, 0, 2.2f, 15, c, 6); rect(1, -6.5f, 13, 2.2f, c, 6); rect(-4.4f, -2.6f, 2.2f, 9, c, 6); rect(-1.6f, 1.6f, 7, 2.2f, c, 6); break;   // spiral
            case 2: for (int i = 0; i < 4; i++) rect(0, -6.5f + i * 4.2f, 16 - i * 4.f, 2.4f, c, 6); break;                                              // steps
            case 3: rect(0, -1, 2.4f, 16, c, 6); rect(0, 3, 13, 2.4f, c, 6); for (int e : {-1, 1}) rect(e * 5.4f, 5.5f, 2.4f, 5, c, 6); break;             // tree
            case 4: disc(0, 0, 8, c, 6); for (int i = 0; i < 4; i++) rect((i % 2 ? 0 : i - 1) * 8.f, (i % 2 ? i - 2 : 0) * 8.f, 3, 3, c, 6); break;       // sun
            case 5: for (int i : {-1, 0, 1}) { rect(-3.4f, i * 5.5f, 9, 2.2f, c, 6, 32); rect(3.4f, i * 5.5f, 9, 2.2f, c, 6, -32); } break;               // water
            default: for (int e : {-1, 1}) { rect(e * 6.f, 0, 2.4f, 15, c, 6); rect(0, e * 6.3f, 5, 2.4f, c, 6); } rect(0, 0, 4.4f, 4.4f, c, 6); break;    // gate
        }
    }
};
}

bool drawFace(Pen& p, Pattern pattern, WorkTile const& t, float s) {
    Face f {p, t, s};
    switch (pattern) {
        case Pattern::Moons: f.moon(); return true;
        case Pattern::GlassBrick: f.brick(); return true;
        case Pattern::Weave: f.weave(); return true;
        case Pattern::Pins: f.pins(); return true;
        case Pattern::Glyphs: f.glyph(); return true;
        default: return false;
    }
}

bool drawVista(Pen& p, Backdrop scene) {
    switch (scene) {
        case Backdrop::Orrery: orrery(p); return true;
        case Backdrop::Greenhouse: greenhouse(p); return true;
        case Backdrop::Cubes: cubes(p); return true;
        case Backdrop::Board: board(p); return true;
        case Backdrop::Ruins: ruins(p); return true;
        default: return false;
    }
}

} // namespace deco
