// More backgrounds that belong to one style only: machines and buildings.
#include "Pen.hpp"

namespace deco {
namespace {
constexpr int BACK = -5, MID = -3;
constexpr float RAD = 3.14159265f / 180;

int hash(int a, int b) { uint32_t h = uint32_t(a) * 73856093u ^ uint32_t(b) * 19349663u; h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15; return int(h & 0xffff); }
void line(Pen const& p, float ax, float ay, float bx, float by, float w, int slot, int z, int zo) {
    p.rect((ax + bx) / 2, (ay + by) / 2, std::hypot(bx - ax, by - ay) + w * .5f, w, slot, z, zo, -std::atan2(by - ay, bx - ax) / RAD);
}
void mist(Pen& p, float height, int z, int zo) {
    for (float x = 0; x < p.length; x += MAX_W / 3) p.fade(x + MAX_W / 6, p.floor(x + MAX_W / 6) - 2, MAX_W / 3, height, Haze, z, zo);
}

// ---- Clockwork: clock towers, wheels that reach into each other between them.
void wheel(Pen& p, float x, float y, float d, float rot, int zo) {
    p.put(676, x, y, rot, d / 51, d / 51, Far, Near, BACK, zo);
    p.disc(x, y, d * .62f, Far, BACK, zo + 1); p.disc(x, y, d * .55f, Near, BACK, zo + 2);
    for (int i = 0; i < 3; i++) p.rect(x, y, d * .57f, d * .07f, Far, BACK, zo + 3, rot + i * 60);
    p.disc(x, y, d * .2f, Far, BACK, zo + 4); p.disc(x, y, d * .09f, Near, BACK, zo + 5);
}
void clocktower(Pen& p) {
    auto& r = p.rng;
    for (float x = r.range(90, 170); x < p.length;) {
        float f = p.floor(x), d = r.range(92, 116), w = d + 26, h = r.range(165, 225), y = f + h - w / 2;
        // The tower: beams crossed below, the clock above, a roof with a bell.
        p.put(1886, x, y, 0, d / 24, d / 24, Light, Light, BACK, 1);
        p.rect(x, f + h / 2, w, h, Near, BACK, 8);
        for (int s : {-1, 1}) { p.rect(x + s * (w / 2 - 3), f + h / 2, 6, h, Far, BACK, 10); p.rect(x + s * (w / 2 - 6.5f), f + h / 2, 1, h, Frame, BACK, 11); }
        float low = h - w, half = w / 2 - 6;
        for (float v = 0; v < low - 20; v += 62) { float e = std::min(62.f, low - v); line(p, x - half, f + v, x + half, f + v + e, 4, Far, BACK, 9); line(p, x + half, f + v, x - half, f + v + e, 4, Far, BACK, 9); p.rect(x, f + v + e, w, 6, Far, BACK, 10); }
        p.rect(x, f + h, w + 16, 8, Far, BACK, 11); p.rect(x, f + h - 6, w + 6, 3, Near, BACK, 11);
        p.peak(x, f + h + 4, w + 4, 46, Far, Near, BACK, 8); p.rect(x, f + h + 58, 2.5f, 26, Far, BACK, 8); p.disc(x, f + h + 52, 7, Far, BACK, 9); p.rect(x, f + h + 66, 13, 2.5f, Far, BACK, 9);
        p.disc(x, f + h + 20, 17, Frame, BACK, 9); p.disc(x, f + h + 20, 10, Far, BACK, 10);
        // The face with its strokes and two hands.
        p.disc(x, y, d, Far, BACK, 12); p.disc(x, y, d * .92f, Frame, BACK, 13); p.disc(x, y, d * .86f, Haze, BACK, 14); p.disc(x, y, d * .56f, Far, BACK, 15); p.disc(x, y, d * .53f, Haze, BACK, 16);
        for (int i = 0; i < 12; i++) { float a = i * 30 * RAD; p.rect(x + std::sin(a) * d * .355f, y + std::cos(a) * d * .355f, i % 3 ? 2.2f : 5.5f, d * .1f, Frame, BACK, 17, i * 30.f); }
        float a = r.range(0, 360), b = std::fmod(a * 12, 360.f);
        for (auto [t, l, e] : {std::tuple{a, .25f, 5.f}, {b, .38f, 3.f}}) { float s = std::sin(t * RAD), c = std::cos(t * RAD); p.rect(x + s * d * l * .42f, y + c * d * l * .42f, e, d * l, Frame, BACK, 18, t); p.rect(x + s * d * l, y + c * d * l, e * 1.5f, e * 1.5f, Frame, BACK, 18, t + 45); }
        p.disc(x, y, 9, Frame, BACK, 19); p.disc(x, y, 4, Accent, BACK, 20);
        // A gear train to the next tower, every wheel touches the one before.
        float gap = r.range(230, 330), px = x + w / 2 + 30, D = r.range(66, 92), py = f + r.range(70, 150), end = x + w + gap - 34;
        for (int i = 0; px < end && px < p.length; i++) {
            wheel(p, px, py, D, i % 2 * 18.f, 2);
            float N = i % 2 ? r.range(70, 104) : r.range(38, 58), t = r.range(-52, 52) * RAD;
            if (py < f + 70) t = std::abs(t); else if (py > f + 185) t = -std::abs(t);
            float reach = (D + N) * .47f;
            px += std::cos(t) * reach; py += std::sin(t) * reach; D = N;
        }
        // A pendulum in between.
        float q = x + w / 2 + gap * r.range(.35f, .6f), t = r.range(-16, 16) * RAD, l = r.range(120, 170), top = p.ceiling(q) + 70;
        line(p, q, top, q + std::sin(t) * l, top - std::cos(t) * l, 3, Far, BACK, 9); p.disc(q + std::sin(t) * l, top - std::cos(t) * l, 36, Far, BACK, 10); p.disc(q + std::sin(t) * l, top - std::cos(t) * l, 27, Haze, BACK, 11); p.disc(q + std::sin(t) * l - 3, top - std::cos(t) * l + 3, 10, Far, BACK, 12);
        x += w + gap;
    }
    mist(p, 85, BACK, 21);
    // Beams of the floor in front, held by bolts.
    for (float x = 0; x < p.length; x += 90) {
        float f = p.floor(x + 45);
        p.rect(x + 45, f + 22, 90.5f, 11, Near, MID, 2); p.rect(x + 45, f + 27, 90.5f, 1.8f, Far, MID, 3); p.rect(x + 8, f + 12, 13, 26, Near, MID, 2); p.rect(x + 3, f + 12, 1.8f, 26, Far, MID, 3); p.disc(x + 8.5f, f + 22, 5, Far, MID, 4);
        line(p, x + 13, f + 2, x + 32, f + 18, 4, Near, MID, 1);
    }
}

// ---- Toxic Lab: tanks with something in them, glassware, warning signs.
void flask(Pen& p, float x, float b, int kind, float s, int liquid) {
    if (kind == 0) {        // a cone
        p.peak(x, b, 26 * s, 27 * s, Far, Far, MID, 5); p.rect(x, b + 23 * s, 7 * s, 16 * s, Far, MID, 5); p.rect(x, b + 31 * s, 10 * s, 2.4f * s, Haze, MID, 6);
        p.put(693, x - 5.1f * s, b + 5.2f * s, 0, 3 * s / 30, 7.5f * s / 30, liquid, liquid, MID, 6); p.rect(x, b + 5.2f * s, 14 * s, 7.5f * s, liquid, MID, 6); p.disc(x + 2 * s, b + 13 * s, 3 * s, liquid, MID, 6);
    } else if (kind == 1) { // round
        p.disc(x, b + 12 * s, 24 * s, Far, MID, 5); p.disc(x, b + 11 * s, 17 * s, liquid, MID, 6); p.rect(x, b + 27 * s, 6 * s, 14 * s, Far, MID, 5); p.rect(x, b + 34 * s, 9 * s, 2.4f * s, Haze, MID, 6); p.disc(x - 5 * s, b + 16 * s, 4 * s, Haze, MID, 7);
    } else for (int i = -1; i <= 1; i++) {      // test tubes in their rack
        p.rect(x + i * 9 * s, b + 13 * s, 5.4f * s, 22 * s, Far, MID, 5); p.rect(x + i * 9 * s, b + (7 + i * 2) * s, 3.4f * s, (9 + i * 4) * s, i ? liquid : int(Accent), MID, 6);
        if (!i) { p.rect(x, b + 15 * s, 32 * s, 2.6f * s, Haze, MID, 7); p.rect(x, b + 1.5f * s, 32 * s, 3 * s, Haze, MID, 7); }
    }
}
void lab(Pen& p) {
    auto& r = p.rng;
    // Wall panels, a cable tray above.
    for (float x = 0; x < p.length; x += 90) {
        float f = p.floor(x + 45), t = p.ceiling(x + 45) + 110;
        for (float y = f + 45; y < t; y += 90) { p.rect(x + 45, y, 87, 87, Near, BACK, 1); for (int i : {-1, 1}) for (int j : {-1, 1}) p.disc(x + 45 + i * 38, y + j * 38, 3, Far, BACK, 2); }
    }
    int k = r.pick(2);
    for (float x = r.range(50, 110); x < p.length; k++) {
        float f = p.floor(x);
        if (k % 2) {        // a row of tanks
            int n = 2 + r.pick(2);
            for (int i = 0; i < n; i++) {
                float cx = x + i * 78, g = p.floor(cx), h = 138, level = h * r.range(.6f, .85f);
                p.put(1886, cx, g + 80, 0, 3.6f, 5, Glow, Glow, BACK, 3);
                p.rect(cx, g + h / 2 + 14, 52, h, Frame, BACK, 4); p.rect(cx, g + 14 + level / 2, 47, level, Far, BACK, 5); p.fade(cx, g + 14, 47, level, Light, BACK, 6);
                p.rect(cx, g + 14 + level, 47, 2.6f, Haze, BACK, 7);
                // Whatever that is, it has an eye.
                float cy = g + 62 + r.range(-6, 14);
                if (hash(int(cx), 1) % 3) {
                    p.disc(cx, cy, 25, Frame, BACK, 7); p.disc(cx + 4, cy + 4, 9, Accent, BACK, 8); p.disc(cx + 5, cy + 4, 4, Frame, BACK, 9);
                    for (int j = 0; j < 4; j++) { float u = cx - 9 + j * 6; line(p, u, cy - 8, u + (j % 2 ? 3 : -3), cy - 24, 3.4f, Frame, BACK, 7); line(p, u + (j % 2 ? 3 : -3), cy - 24, u, cy - 33, 2.4f, Frame, BACK, 7); }
                } else for (int j = 0; j < 6; j++) { float v = cy - 28 + j * 12, o = std::sin(j * 1.1f) * 11; line(p, cx - o, v, cx + o, v, 2, Frame, BACK, 7); p.disc(cx - o, v, 7, Frame, BACK, 7); p.disc(cx + o, v, 7, Accent, BACK, 8); }
                for (int j = 0; j < 5; j++) p.disc(cx + r.range(-19, 19), g + 24 + r.range(0, level - 16), r.range(2.5f, 6), Haze, BACK, 7);
                p.rect(cx - 19, g + 16 + h / 2, 3, h - 16, Haze, BACK, 8);
                for (float v : {8.f, h + 19}) { p.rect(cx, g + v, 62, 16, Far, BACK, 9); p.rect(cx, g + v + 6, 62, 2, Haze, BACK, 10); for (int j = -2; j <= 2; j++) p.rect(cx + j * 11.f, g + v - 2, 5, 4, j == 1 ? Accent : Near, BACK, 10); }
                float up = std::max(40.f, p.ceiling(cx) + 150 - g - h - 26); p.rect(cx, g + h + 26 + up / 2, 13, up, Far, BACK, 4); p.rect(cx - 3.5f, g + h + 26 + up / 2, 2, up, Haze, BACK, 5);
            }
            x += n * 78 + r.range(10, 40);
        } else {            // a sign, a screen with a curve, a fan
            p.rect(x + 40, f + 175, 106, 62, Far, BACK, 3); p.rect(x + 40, f + 175, 100, 56, Frame, BACK, 4);
            float py = 0; for (int i = 0; i < 9; i++) { float v = i % 4 == 2 ? 19.f : i % 4 == 3 ? -13.f : r.range(-3, 3); line(p, x - 5 + i * 10, f + 173 + py, x + 5 + i * 10, f + 173 + v, 2, i > 5 ? Accent : Haze, BACK, 5); py = v; }
            float sx = x + 136, sy = f + 160;
            p.peak(sx, sy, 54, 46, Haze, Haze, BACK, 3); p.peak(sx, sy + 4.2f, 41, 34, Frame, Frame, BACK, 4); p.rect(sx, sy + 20, 5, 15, Haze, BACK, 5); p.rect(sx, sy + 9, 5, 4.5f, Haze, BACK, 5);
            p.disc(x + 40, f + 90, 58, Far, BACK, 3); p.disc(x + 40, f + 90, 50, Frame, BACK, 4); for (int i = 0; i < 4; i++) p.put(497, x + 40 + std::cos(i * 90 * RAD + .4f) * 13, f + 90 + std::sin(i * 90 * RAD + .4f) * 13, -i * 90.f - 40, 24.f / 50, 11.f / 50, Far, Far, BACK, 5); p.disc(x + 40, f + 90, 12, Haze, BACK, 6);
            x += r.range(190, 220);
        }
    }
    mist(p, 55, BACK, 11);
    // Benches with glassware, barrels.
    for (float x = r.range(20, 90); x < p.length; x += r.range(170, 260)) {
        float f = p.floor(x + 40);
        p.rect(x + 40, f + 31, 112, 5, Far, MID, 3); p.rect(x + 40, f + 34, 112, 1.4f, Haze, MID, 4); for (int s : {-1, 1}) p.rect(x + 40 + s * 48, f + 14, 5, 29, Near, MID, 2); p.rect(x + 40, f + 12, 96, 3, Near, MID, 2);
        int q = r.pick(3); for (int i = 0; i < 3; i++) flask(p, x + 6 + i * 34, f + 33.5f, (q + i) % 3, r.range(.85f, 1.05f), CapDark);
        float bx = x + 126; p.rect(bx, f + 19, 26, 38, Near, MID, 3); for (float v : {3.f, 14.f, 25.f, 37.f}) p.rect(bx, f + v, 29, 2.6f, Far, MID, 4); p.rect(bx, f + 19.5f, 12, 8, Accent, MID, 5); p.rect(bx, f + 19.5f, 5, 5, Frame, MID, 6, 45);
    }
}

// ---- Reactor: cooling towers, a dome over the core, lines on pylons.
void coolingTower(Pen& p, float x, float f, float h, float R, int z, int zo) {
    constexpr int N = 8;
    auto radius = [&](float t) { float u = (t - .76f) / .52f; return R * .56f * std::sqrt(1 + u * u * 1.02f); };
    for (int i = 0; i < N; i++) {
        float a = radius(float(i) / N), b = radius(float(i + 1) / N), m = std::min(a, b), d = std::abs(a - b), y = f + h * (i + .5f) / N, e = h / N;
        p.rect(x, y, m * 2, e + .5f, Far, z, zo); p.rect(x + m * .68f, y, m * .64f, e + .5f, Near, z, zo + 1); p.rect(x - m * .72f, y, m * .16f, e + .5f, Haze, z, zo + 1);
        if (d < .4f) continue;
        bool down = b < a;      // wider at the bottom
        p.put(693, x - m - d / 2, y, down ? 0.f : 270.f, down ? d / 30 : e / 30, down ? e / 30 : d / 30, Far, Far, z, zo); p.put(693, x + m + d / 2, y, down ? 90.f : 180.f, down ? e / 30 : d / 30, down ? d / 30 : e / 30, Near, Near, z, zo);
    }
    float top = radius(1), low = radius(0);
    p.put(497, x, f + h, 0, top * 2.06f / 50, 11.f / 50, Haze, Haze, z, zo + 2); p.put(497, x, f + h, 0, top * 1.85f / 50, 7.5f / 50, Frame, Frame, z, zo + 3);
    for (float t : {.3f, .62f}) p.rect(x, f + h * t, radius(t) * 2, 2, Near, z, zo + 2);
    for (float u = -low + 5; u < low; u += 13) p.rect(x + u, f + 5, 4, 14, Near, z, zo + 2);
    p.rect(x, f + 13, low * 2 + 4, 3, Haze, z, zo + 3);
}
void nuclear(Pen& p) {
    auto& r = p.rng;
    // Lines hang from pylon to pylon, everything else stands in front.
    float lx = -1, ly = 0;
    for (float x = r.range(-60, 40); x < p.length + 100; x += r.range(210, 250)) {
        float f = p.floor(x), h = 226;
        for (int s : {-1, 1}) { line(p, x + s * 20, f, x + s * 5, f + h * .62f, 2.6f, Far, BACK, 2); line(p, x + s * 5, f + h * .62f, x, f + h, 2.6f, Far, BACK, 2); }
        for (int i = 0; i < 4; i++) { float a = i / 4.f, b = (i + 1) / 4.f; auto w = [](float t) { return 20 - 15 * t; }; line(p, x - w(a), f + h * .62f * a, x + w(b), f + h * .62f * b, 1.5f, Far, BACK, 2); line(p, x + w(a), f + h * .62f * a, x - w(b), f + h * .62f * b, 1.5f, Far, BACK, 2); }
        for (float v : {.66f, .8f}) { p.rect(x, f + h * v, v < .7f ? 74.f : 52.f, 2.6f, Far, BACK, 2); for (int s : {-1, 1}) { float e = v < .7f ? 35.f : 24.f; p.rect(x + s * e, f + h * v - 6, 2, 11, Far, BACK, 2); } }
        if (lx >= 0) for (int s : {-1, 1}) for (float v : {.66f, .8f}) {
            float e = (v < .7f ? 35.f : 24.f) * s, ax = lx + e, bx = x + e, ay = ly + h * v - 12, by = f + h * v - 12;
            for (int i = 0; i < 6; i++) { auto at = [&](float t) { return Pen::P{ax + (bx - ax) * t, ay + (by - ay) * t - 84 * t * (1 - t)}; }; auto a = at(i / 6.f), b = at((i + 1) / 6.f); line(p, a.x, a.y, b.x, b.y, 1, Far, BACK, 1); }
        }
        lx = std::max(0.f, x); if (x < 0) lx = -1; ly = f;
    }
    int k = r.pick(2);
    for (float x = r.range(80, 150); x < p.length; k++) {
        if (k % 2) {    // two towers and their steam
            for (int i = 0; i < 2; i++) {
                float cx = x + i * 112, f = p.floor(cx), h = i ? 128.f : 164.f, R = i ? 54.f : 66.f;
                for (int j = 0; j < 7; j++) p.disc(cx + j * j * 2.3f + r.range(-9, 9), f + h + 9 + j * 14, R * (.62f + j * .13f), Haze, BACK, 3);
                for (int j = 0; j < 4; j++) p.disc(cx + j * j * 2.3f - R * .16f, f + h + 13 + j * 15, R * (.36f + j * .1f), Far, BACK, 4);
                coolingTower(p, cx, f, h, R, BACK, 6 + i * 5);
            }
            x += 112 + r.range(170, 215);
        } else {        // the dome with the glowing core
            float f = p.floor(x), w = 128;
            p.put(1886, x, f + 70, 0, 6, 6, Glow, Glow, BACK, 3);
            p.disc(x, f + 72, w, Far, BACK, 6); p.rect(x, f + 36, w, 72, Far, BACK, 6); p.rect(x + w * .34f, f + 36, w * .32f, 72, Near, BACK, 7);
            for (int i = 1; i <= 3; i++) { float v = 72 + i * 15.f, e = std::sqrt(64.f * 64 - (v - 72) * (v - 72)); p.rect(x, f + v, e * 2, 1.8f, Near, BACK, 8); }
            p.rect(x, f + 72, w + 10, 7, Haze, BACK, 9); p.rect(x, f + 68, w + 4, 2, Near, BACK, 9); p.rect(x, f + 142, 11, 13, Far, BACK, 6); p.rect(x, f + 153, 2.4f, 18, Far, BACK, 6); p.disc(x, f + 163, 6, Accent, BACK, 7);
            // Behind the window: rods in the water.
            p.rect(x, f + 35, 76, 46, Haze, BACK, 9); p.rect(x, f + 35, 70, 40, Frame, BACK, 10); p.fade(x, f + 15, 70, 40, Light, BACK, 11);
            for (int i = -3; i <= 3; i++) { float e = 21.f + hash(i, int(x)) % 3 * 6; p.rect(x + i * 9.f, f + 15 + e / 2, 4.4f, e, i % 2 ? Haze : Edge, BACK, 12); p.rect(x + i * 9.f, f + 15 + e, 6.4f, 3, Accent, BACK, 13); }
            // Pipes to both sides.
            for (int s : {-1, 1}) { p.rect(x + s * (w / 2 + 26), f + 50, 52, 11, Near, BACK, 5); p.rect(x + s * (w / 2 + 26), f + 53, 52, 2, Far, BACK, 6); p.rect(x + s * (w / 2 + 50), f + 27, 11, 56, Near, BACK, 5); p.rect(x + s * (w / 2 + 50) - 3, f + 27, 2, 56, Far, BACK, 6); p.rect(x + s * (w / 2 + 20), f + 50, 5, 16, Far, BACK, 7); }
            x += w / 2 + r.range(160, 200);
        }
    }
    mist(p, 80, BACK, 20);
    // A gangway with a railing.
    for (float x = 0; x < p.length; x += 60) {
        float f = p.floor(x + 30);
        p.rect(x + 30, f + 26, 60.4f, 5, Near, MID, 2); p.rect(x + 30, f + 28, 60.4f, 1.3f, Far, MID, 3); p.rect(x + 30, f + 48, 60.4f, 2, Near, MID, 2); p.rect(x + 30, f + 38, 60.4f, 1.3f, Near, MID, 2);
        p.rect(x + 2, f + 24, 3, 48, Near, MID, 2); line(p, x + 2, f + 2, x + 30, f + 24, 2, Near, MID, 1); line(p, x + 58, f + 2, x + 30, f + 24, 2, Near, MID, 1);
        if (int(x / 60) % 4 == 1) { p.put(1886, x + 2, f + 52, 0, .8f, .8f, Glow, Glow, MID, 1); p.rect(x + 2, f + 51, 6, 5, Accent, MID, 4); }
    }
}

// ---- Ancient Temple: step pyramids in the haze, giant stone heads in front.
void idol(Pen& p, float x, float f, float s, int kind) {
    auto R = [&](float u, float v, float w, float h, int slot, int zo) { p.rect(x + u * s, f + v * s, w * s, h * s, slot, BACK, zo); };
    // Shoulders, head, ears.
    R(0, 13, 132, 26, Far, 9); R(0, 26, 132, 2.5f, Haze, 10); for (int i = -3; i <= 3; i++) R(i * 18.f, 12, 10, 12, Near, 10);
    R(0, 74, 88, 98, Far, 9); R(33, 74, 22, 98, Near, 10); R(-42.5f, 74, 3, 98, Haze, 10);
    for (int e : {-1, 1}) { R(e * 51.f, 70, 15, 44, Far, 9); R(e * 51.f, 58, 9, 15, Near, 10); R(e * 51.f, 58, 4, 9, Accent, 11); }
    // Head-dress in steps.
    R(0, 128, 104, 13, Far, 10); R(0, 134, 104, 2.5f, Haze, 11); for (int i = -4; i <= 4; i++) R(i * 11.f, 127, 6, 6, i % 2 ? Near : Accent, 11);
    if (kind % 2) { for (int i = 0; i < 3; i++) { R(0, 141 + i * 13.f, 76 - i * 22.f, 13, Far, 9); R(0, 146.5f + i * 13, 76 - i * 22.f, 2, Haze, 10); } R(0, 154, 9, 18, Near, 11); }
    else for (int i = -3; i <= 3; i++) { float h = 40 - std::abs(i) * 7.f; p.rect(x + i * 14.f * s, f + (134 + h / 2) * s, 10 * s, h * s, i % 2 ? Near : Far, BACK, 9, i * 5.f); p.disc(x + i * 15.6f * s, f + (133 + h) * s, 10 * s, i % 2 ? Near : Far, BACK, 9); p.disc(x + i * 15.6f * s, f + (133 + h) * s, 4 * s, Accent, BACK, 10); }
    // Brows, eyes that glow, nose, a mouth full of teeth.
    for (int e : {-1, 1}) {
        p.rect(x + e * 20 * s, f + 104 * s, 32 * s, 7 * s, Near, BACK, 12, e * -9.f); R(e * 20.f, 91, 26, 15, Frame, 12);
        p.put(1886, x + e * 20 * s, f + 91 * s, 0, s, s, Glow, Glow, BACK, 13); R(e * 20.f, 91, 13, 8, Accent, 14); R(e * 20.f, 91, 4, 8, Frame, 15);
        R(e * 28.f, 70, 12, 3, Near, 12); R(e * 28.f, 64, 12, 3, Near, 12);
    }
    R(0, 82, 11, 31, Haze, 12); R(5, 82, 4, 31, Near, 13); R(0, 66, 23, 9, Near, 12);
    R(0, 44, 58, 21, Frame, 12); for (int i = -2; i <= 2; i++) { R(i * 11.f, 49.5f, 8, 8, Haze, 13); if (i % 2 == 0) R(i * 11.f, 38.5f, 8, 8, Haze, 13); }
}
void idols(Pen& p) {
    auto& r = p.rng;
    int k = r.pick(2);
    for (float x = r.range(60, 200); x < p.length; x += r.range(360, 480), k++) {
        float f = p.floor(x), w = r.range(280, 350), h = r.range(24, 29); int n = 6;
        p.put(1886, x, f + h * n, 0, 8, 5, Light, Light, BACK, 1);
        for (int i = 0; i < n; i++) { float e = w * (1 - i * .145f); p.rect(x, f + h * (i + .5f), e, h + .4f, Far, BACK, 2); p.rect(x + e * .4f, f + h * (i + .5f), e * .2f, h, Near, BACK, 3); p.rect(x, f + h * (i + 1) - 1.5f, e + 5, 3.5f, Haze, BACK, 4); }
        // The stairs and the shrine on top.
        float t = h * n; p.rect(x, f + t / 2, 40, t, Near, BACK, 5); for (int s : {-1, 1}) p.rect(x + s * 21, f + t / 2, 5, t + 4, Far, BACK, 6);
        for (float v = 5; v < t; v += 9) p.rect(x, f + v, 37, 1.6f, Far, BACK, 6);
        p.rect(x, f + t + 16, 62, 32, Far, BACK, 4); p.rect(x, f + t + 13, 19, 26, Frame, BACK, 5); p.rect(x, f + t + 13, 9, 15, Accent, BACK, 6); p.rect(x, f + t + 34, 74, 7, Far, BACK, 5); p.rect(x, f + t + 37, 74, 2, Haze, BACK, 6);
        for (int i = -1; i <= 1; i++) p.peak(x + i * 24.f, f + t + 38, 15, i ? 13.f : 21.f, Far, Near, BACK, 4);
    }
    mist(p, 135, BACK, 7);
    for (float x = r.range(170, 330); x < p.length; x += r.range(330, 460), k++) idol(p, x, p.floor(x) - 3, r.range(.88f, 1.12f), k);
    mist(p, 40, BACK, 17);
}

// ---- Cathedral: a gothic town at night, spires, rose windows, arches that hold the walls.
void lancet(Pen& p, float x, float b, float w, float h, int slot, int zo) { p.rect(x, b + h / 2, w, h, slot, BACK, zo); p.peak(x, b + h - .2f, w, w * 1.1f, slot, slot, BACK, zo); }
void spire(Pen& p, float x, float f, float w, float h, float roof, int body, int lit, int zo) {
    p.rect(x, f + h / 2, w, h, body, BACK, zo); p.rect(x - w / 2 + 1, f + h / 2, 2, h, lit, BACK, zo + 1);
    p.peak(x, f + h, w + 7, roof, body, body, BACK, zo); line(p, x - w / 2 - 3, f + h, x, f + h + roof, 1.6f, lit, BACK, zo + 1);
    for (float t : {.5f, 1.f}) { p.rect(x, f + h * t, w + 7, 3.4f, body, BACK, zo + 1); p.rect(x, f + h * t + 2, w + 7, 1.2f, lit, BACK, zo + 2); }
    for (int s : {-1, 1}) p.peak(x + s * (w / 2 + 1), f + h, 7, roof * .34f, body, body, BACK, zo);
    p.rect(x, f + h + roof + 5, 1.6f, 16, body, BACK, zo); p.rect(x, f + h + roof + 7, 8, 1.6f, body, BACK, zo);
}
void spires(Pen& p) {
    auto& r = p.rng;
    // Far away: only shapes.
    for (float x = r.range(0, 40); x < p.length; x += r.range(38, 74)) { float w = r.range(20, 34), h = r.range(95, 205); spire(p, x, p.floor(x), w, h, r.range(50, 86), Far, Haze, 1); if (r.next() < .5f) lancet(p, x, p.floor(x) + h - 42, 6, 18, r.next() < .4f ? Edge : Near, 4); }
    mist(p, 165, BACK, 5);
    // The church itself, one every screen or so.
    for (float x = r.range(130, 230); x < p.length; x += r.range(390, 500)) {
        float f = p.floor(x), W = 112, H = r.range(128, 152);
        for (int s : {-1, 1}) {
            // Two flying buttresses on each side.
            for (int j = 0; j < 2; j++) {
                float px = x + s * (W / 2 + 64 + j * 30), h = 92.f - j * 34, tx = x + s * (W / 2 + 30), ty = f + 118 - j * 32;
                p.rect(px, f + h / 2, 11, h, Near, BACK, 8); p.peak(px, f + h, 14, 25, Near, Near, BACK, 8); p.rect(px, f + h, 15, 3, Far, BACK, 9);
                Pen::P a {px, f + h - 14}, b {tx, ty}; for (int i = 0; i < 6; i++) { auto at = [&](float t) { return Pen::P{a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * std::sin(t * 1.5708f)}; }; auto u = at(i / 6.f), v = at((i + 1) / 6.f); line(p, u.x, u.y, v.x, v.y, 6, Near, BACK, 7); line(p, u.x, u.y + 2.6f, v.x, v.y + 2.6f, 1.2f, Far, BACK, 8); }
            }
            float tx = x + s * (W / 2 + 14); spire(p, tx, f, 36, H + 42, 84, Near, Far, 9);
            for (int j = 0; j < 3; j++) for (int e : {-1, 1}) { float v = f + 16 + j * 58; if (v + 40 > f + H + 40) continue; lancet(p, tx + e * 7.f, v, 7, 27, Frame, 12); if (hash(int(tx) + j, e) % 3 == 0) lancet(p, tx + e * 7.f, v + 1, 5, 25, Edge, 13); }
        }
        p.rect(x, f + H / 2, W, H, Near, BACK, 10); p.peak(x, f + H, W, 50, Near, Near, BACK, 10);
        for (int s : {-1, 1}) line(p, x + s * W / 2, f + H, x, f + H + 50, 2, Far, BACK, 11);
        p.rect(x, f + H + 60, 2, 22, Near, BACK, 10); p.rect(x, f + H + 63, 11, 2, Near, BACK, 10);
        // The rose: petals of light around the middle.
        float ry = f + H - 18; p.put(1886, x, ry, 0, 4.2f, 4.2f, Glow, Glow, BACK, 11);
        p.disc(x, ry, 70, Far, BACK, 12); p.disc(x, ry, 64, Frame, BACK, 13);
        for (int i = 0; i < 12; i++) { float a = i * 30 * RAD; p.put(497, x + std::sin(a) * 21, ry + std::cos(a) * 21, i * 30.f, 8.6f / 50, 18.f / 50, i % 2 ? Haze : CapTop, Haze, BACK, 14); }
        p.disc(x, ry, 20, Frame, BACK, 15); for (int i = 0; i < 6; i++) { float a = i * 60 * RAD; p.disc(x + std::sin(a) * 5.4f, ry + std::cos(a) * 5.4f, 5, i % 2 ? Haze : Accent, BACK, 16); }
        // The portal: arches inside each other, light from within.
        for (auto [w, h, slot, zo] : {std::tuple{58.f, 38.f, int(Far), 12}, {52.f, 37.f, int(Near), 13}, {44.f, 34.f, int(Far), 14}, {39.f, 33.f, int(Frame), 15}, {28.f, 27.f, int(Edge), 16}}) lancet(p, x, f, w, h, slot, zo);
        p.rect(x, f + 22, 3, 44, Frame, BACK, 17); p.rect(x, f + 28, 28, 2, Frame, BACK, 17);
        for (int i = -3; i <= 3; i++) lancet(p, x + i * 13.f, f + H - 72, 6, 8, i % 2 ? Frame : Far, 12);
    }
    mist(p, 55, BACK, 18);
    // A cemetery fence.
    for (float x = 0; x < p.length; x += 72) {
        float f = p.floor(x + 36);
        p.rect(x + 4, f + 18, 9, 36, Near, MID, 2); p.rect(x + 4, f + 36, 13, 3, Far, MID, 3); p.peak(x + 4, f + 37, 11, 10, Near, Near, MID, 2);
        for (float v : {8.f, 25.f}) p.rect(x + 40, f + v, 64, 2, Near, MID, 1);
        for (int i = 0; i < 6; i++) { float u = x + 16 + i * 9.6f; p.rect(u, f + 15, 1.8f, 30, Near, MID, 1); p.rect(u, f + 31, 4, 4, Near, MID, 1, 45); }
    }
}
}

bool drawBuildings(Pen& p, Backdrop scene) {
    switch (scene) {
        case Backdrop::Clocktower: clocktower(p); return true;
        case Backdrop::Lab: lab(p); return true;
        case Backdrop::Nuclear: nuclear(p); return true;
        case Backdrop::Idols: idols(p); return true;
        case Backdrop::Spires: spires(p); return true;
        default: return false;
    }
}

} // namespace deco
