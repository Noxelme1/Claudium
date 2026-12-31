// The larger scenes behind the gameplay. Far away things are drawn on layer -5, closer ones on -3,
// with haze in between, that is what makes the picture deep.
#include "Pen.hpp"
#include "Shapes.hpp"

namespace deco {
namespace {
constexpr int BACK = -5, MID = -3;

// Haze that rises from the bottom of the screen. Follows the ground in small steps where it climbs.
void haze(Pen& p, int slot, float height, int z, int zo) {
    for (float x = 0; x < p.length; x += MAX_W) {
        bool level = std::abs(p.floor(x) - p.floor(x + MAX_W)) < 1;
        int n = level ? 1 : 6;
        for (int i = 0; i < n; i++) p.fade(x + MAX_W / n * (i + .5f), p.floor(x + MAX_W / n * (i + .5f)) - 2, MAX_W / n, height, slot, z, zo);
    }
}

void peaks(Pen& p, Plan const& plan) {
    auto& r = p.rng;
    for (int layer = 0; layer < 2; layer++) {
        for (float x = r.range(0, 80); x < p.length; x += layer ? r.range(120, 230) : r.range(90, 160)) {
            float w = layer ? r.range(150, 250) : r.range(190, 330), h = layer ? r.range(60, 125) : r.range(150, 265), f = p.floor(x);
            int z = layer ? MID : BACK, zo = 2 + layer * 3;
            p.peak(x, f, w, h, layer ? Near : Far, layer ? Near : Near, z, zo);
            if (layer) { p.put(693, x + w / 4, f + h / 2, 90, h / 30, w / 60, Frame, Frame, z, zo - 1); continue; }
            // Snow, or just a lit top: a smaller copy of the summit with a ragged lower edge.
            float k = r.range(.24f, .34f), cw = w * k, ch = h * k, y = f + h - ch;
            p.peak(x, y, cw, ch, Haze, Far, z, zo + 1);
            for (int i = 0; i < 3; i++) p.put(149, x - cw * .3f + cw * .3f * i, y - ch * .14f, 180, cw * .3f / 30, ch * .3f / 30, i < 2 ? Haze : Far, Haze, z, zo + 1);
        }
        haze(p, Haze, layer ? 45.f : 130.f, layer ? MID : BACK, layer ? 7 : 4);
    }
    (void)plan;
}

void pines(Pen& p) {
    auto& r = p.rng;
    for (int layer = 0; layer < 3; layer++) {
        int z = layer == 2 ? MID : BACK, slot = layer == 0 ? Far : Near;
        if (layer == 1) { haze(p, Haze, 150, BACK, 3); continue; }
        for (float x = r.range(0, 30); x < p.length; x += layer ? r.range(46, 110) : r.range(26, 58)) {
            float h = layer ? r.range(80, 170) : r.range(150, 270), w = h * r.range(.34f, .42f), f = p.floor(x);
            p.rect(x, f + h * .1f, w * .13f, h * .22f, slot, z, 1);
            for (int i = 0; i < 4; i++) {
                float k = 1 - i * .2f, y = f + h * (.12f + i * .2f), th = h * .3f;
                p.put(149, x, y + th / 2, 0, w * k / 30, th / 30, slot, slot, z, 2);
                // The left half lies in the light.
                if (layer) p.put(693, x - w * k / 4, y + th / 2, 0, w * k / 60, th / 30, Far, Far, z, 3);
            }
        }
    }
    haze(p, Haze, 40, MID, 5);
}

void arches(Pen& p) {
    auto& r = p.rng;
    constexpr float BAY = 126;
    int n = 0;
    for (float x = 0; x < p.length; x += BAY, n++) {
        float f = p.floor(x + BAY / 2), h = 128, pw = 22, R = (BAY - pw) / 2, cx = x + BAY / 2, top = f + h + R;
        // The wall above the opening, cut by the arch: quarter circles would cover the light, so it is built from rings.
        p.put(1886, cx, f + h * .8f, 0, 2.6f, 3.4f, Light, Light, BACK, 0);
        p.rect(x, f + (h + R + 110) / 2, pw, h + R + 110, Near, BACK, 4);
        p.rect(x - pw * .3f, f + (h + R + 110) / 2, 3, h + R + 110, Far, BACK, 5);
        p.rect(x + pw * .36f, f + (h + R + 110) / 2, 2, h + R + 110, Frame, BACK, 5);
        for (float y : {f + 5, f + h - 3}) { p.rect(x, y, pw + 12, 9, Near, BACK, 6); p.rect(x, y + 4, pw + 12, 1.8f, Far, BACK, 7); }
        for (int side : {-1, 1}) {
            p.put(1831, cx + side * R / 2, f + h + R / 2, 0, -side * R / 30, R / 30, Far, Far, BACK, 6);
            p.put(1831, cx + side * (R + 7) / 2, f + h + (R + 7) / 2, 0, -side * (R + 7) / 30, (R + 7) / 30, Near, Near, BACK, 5);
        }
        p.rect(cx, top + 12, BAY - pw, 14, Near, BACK, 4);
        p.rect(cx, top + 19, BAY, 2, Far, BACK, 5);
        for (int i = 0; i < 6; i++) p.rect(x + pw / 2 + (BAY - pw) / 6 * (i + .5f), top + 3, 6, 5, Near, BACK, 4);
        // Upper gallery with narrow windows.
        for (int i = 0; i < 3; i++) {
            float wx = x + pw / 2 + (BAY - pw) / 3 * (i + .5f), wy = top + 48;
            p.rect(wx, wy, 13, 34, Far, BACK, 4); p.disc(wx, wy + 17, 13, Far, BACK, 4);
            p.rect(wx, wy, 8, 32, r.next() < .3f ? Accent : Frame, BACK, 5); p.disc(wx, wy + 16, 8, Frame, BACK, 5);
        }
        p.rect(cx, top + 84, BAY, 5, Near, BACK, 4);
        // Something hangs in every other opening.
        if (n % 2) { p.rect(cx, top - 17, 1.6f, 34, Near, BACK, 5); p.put(1886, cx, top - 40, 0, .9f, .9f, Glow, Glow, BACK, 0); p.put(53, cx, top - 40, 0, .5f, .7f, Accent, Accent, BACK, 6); }
    }
    haze(p, Haze, 95, BACK, 9);
}

void billow(Pen& p, float base, float r0, float r1, int slot, int rim, int z, int zo) {
    auto& r = p.rng;
    for (float x = r.range(-20, 20); x < p.length;) {
        float d = r.range(r0, r1) * 2, f = p.floor(x), y = f + base + r.range(-9, 9);
        p.disc(x - d * .03f, y + d * .055f, d, rim, z, zo);
        p.disc(x, y, d, slot, z, zo + 1);
        p.rect(x, f + (base - 4) / 2, d * .9f, base, slot, z, zo + 1);
        x += d * r.range(.42f, .62f);
    }
}
void clouds(Pen& p) {
    auto& r = p.rng;
    // Loose clouds with a flat underside.
    for (float x = r.range(60, 200); x < p.length; x += r.range(230, 390)) {
        float y = p.floor(x) + r.range(210, 300), s = r.range(.8f, 1.5f);
        int id = 1919 + r.pick(3);
        float side = r.next() < .5f ? -1.f : 1.f;
        p.put(id, x - 2 * s, y + 2.5f * s, 0, 2.6f * s * side, 2.1f * s, Haze, Haze, BACK, 2);
        p.put(id, x, y, 0, 2.6f * s * side, 2.1f * s, Far, Far, BACK, 3);
    }
    billow(p, 62, 30, 58, Far, Haze, BACK, 5);
    billow(p, 22, 20, 40, Near, Far, MID, 1);
}

void islands(Pen& p) {
    auto& r = p.rng;
    for (float x = r.range(40, 160); x < p.length; x += r.range(170, 330)) {
        bool close = r.next() < .4f;
        int z = close ? MID : BACK, body = close ? Near : Far;
        float w = close ? r.range(80, 130) : r.range(60, 160), y = p.floor(x) + r.range(90, 280), h = w * r.range(.45f, .7f);
        p.peak(x, y, w, h, body, Near, z, 2, true);
        p.peak(x - w * .27f, y, w * .42f, h * .6f, body, Near, z, 3, true);
        p.peak(x + w * .28f, y, w * .4f, h * .5f, body, Near, z, 3, true);
        p.rect(x, y + 1.5f, w + 5, 7, close ? CapDark : Haze, z, 4);
        for (int i = 0, n = 2 + r.pick(3); i < n; i++) {
            float tx = x + r.range(-.38f, .38f) * w, k = r.range(.5f, 1.1f) * (close ? 1.f : .85f);
            if (r.next() < .5f) { p.rect(tx, y + 9 * k, 2.5f * k, 14 * k, body, z, 3); p.disc(tx, y + 20 * k, 19 * k, close ? CapDark : Haze, z, 4); p.disc(tx + 6 * k, y + 15 * k, 12 * k, close ? CapDark : Haze, z, 4); }
            else p.put(908, tx, y + 10 * k, 0, k, k, close ? CapDark : Haze, body, z, 3);
        }
        // A waterfall of light.
        if (r.next() < .35f) p.put(1011, x + w * .2f, y - 50, 180, .28f, 3.6f, Light, Light, z, 1);
    }
    haze(p, Haze, 110, BACK, 6);
}

void factory(Pen& p) {
    auto& r = p.rng;
    for (float x = r.range(0, 60); x < p.length;) {
        float f = p.floor(x), w = r.range(70, 130), h = r.range(60, 120);
        p.rect(x + w / 2, f + h / 2, w, h, Far, BACK, 2);
        // Saw-tooth roof
        for (int i = 0, n = int(w / 30); i < n; i++) p.put(693, x + w / n * (i + .5f), f + h + 8, 0, w / n / 30, 16.f / 30, Far, Far, BACK, 2);
        for (float wx = 14; wx < w - 8; wx += 17) for (float wy = 20; wy < h - 10; wy += 24) p.rect(x + wx, f + wy, 9, 5, r.next() < .3f ? Accent : Near, BACK, 3);
        for (int i = 0, n = 1 + r.pick(2); i < n; i++) {
            float cx = x + w * r.range(.15f, .85f), ch = h + r.range(60, 130);
            p.rect(cx, f + ch / 2, 17, ch, Near, BACK, 1); p.rect(cx - 6, f + ch / 2, 2.5f, ch, Far, BACK, 2);
            for (float y : {ch - 5, ch - 26}) p.rect(cx, f + y, 22, 6, Near, BACK, 2);
            for (int k = 0; k < 5; k++) p.disc(cx + k * k * 3.2f + 3, f + ch + 12 + k * 15, 15 + k * 8.f, Haze, BACK, 0);
        }
        x += w + r.range(-4, 50);
    }
    haze(p, Haze, 90, BACK, 5);
    // Pipes in front of it, they run along and turn down now and then.
    float y = 70;
    for (float x = 0; x < p.length; x += 120) {
        float f = p.floor(x + 60);
        p.rect(x + 60, f + y, 121, 13, Near, MID, 2); p.rect(x + 60, f + y + 3.6f, 121, 2.2f, Far, MID, 3); p.rect(x + 60, f + y - 5, 121, 2, Frame, MID, 3);
        p.rect(x + 20, f + y, 7, 19, Near, MID, 4); p.rect(x + 20, f + y + 5, 7, 2.5f, Far, MID, 5);
        if (r.next() < .5f) { p.rect(x + 84, f + y / 2, 13, y, Near, MID, 1); p.rect(x + 80.5f, f + y / 2, 2.2f, y, Far, MID, 2); p.put(182, x + 84, f + y, 0, .9f, .9f, Far, Far, MID, 6); }
    }
}

void aurora(Pen& p) {
    auto& r = p.rng;
    for (int band = 0; band < 2; band++) {
        float phase = r.range(0, 6), amount = band ? 26.f : 44.f;
        for (float x = 0; x < p.length; x += 20) {
            float t = x / (band ? 95.f : 150.f) + phase, y = p.floor(x) + 150 + band * 55 + std::sin(t) * amount + std::sin(t * 2.3f) * 11;
            int slot = band ? Glow : Light;
            p.fade(x + 10, y, 20, 95 + 45 * std::sin(t * 1.7f + 1), slot, BACK, 1);
            p.fade(x + 10, y - 40, 20, 40, slot, BACK, 1, true);    // soft lower edge, otherwise it shows steps
        }
    }
}

void cavern(Pen& p) {
    auto& r = p.rng;
    for (int layer = 0; layer < 2; layer++) {
        int z = layer ? MID : BACK, zo = layer ? 1 : 2, lit = layer ? Near : Far, dark = layer ? Frame : Near;
        for (float x = r.range(0, 40); x < p.length; x += layer ? r.range(60, 150) : r.range(34, 80)) {
            float w = layer ? r.range(26, 52) : r.range(30, 70), f = p.floor(x), c = p.ceiling(x) + 60;
            float up = layer ? r.range(40, 95) : r.range(70, 170), down = layer ? r.range(50, 110) : r.range(90, 200);
            p.peak(x, f, w, up, lit, dark, z, zo);
            p.peak(x + r.range(-20, 20), c, w * .8f, down + 40, lit, dark, z, zo, true);
        }
        if (!layer) haze(p, Haze, 140, BACK, 4);
    }
}

void rings(Pen& p) {
    auto& r = p.rng;
    for (float x = r.range(80, 220); x < p.length; x += r.range(270, 430)) {
        float y = p.floor(x) + r.range(110, 240), s = r.range(.75f, 1.25f);
        p.put(1886, x, y, 0, 4.4f * s, 4.4f * s, Light, Light, BACK, 1);
        // Drawn from outside to inside, two colours in turns.
        static constexpr float D[] {230, 206, 150, 140, 96, 62, 54, 22};
        static constexpr int COLOR[] {Far, -1, Far, -1, Near, Far, Near, Accent};
        p.put(236, x, y, 0, 4.6f * s, 4.6f * s, Far, Far, BACK, 2);
        for (int i = 2; i < 8; i++) if (COLOR[i] >= 0) p.disc(x, y, D[i] * s, i == 2 ? Near : i == 4 ? Far : i == 5 ? Near : COLOR[i], BACK, 3 + i);
        float a = r.range(0, 6.28f);
        for (int i = 0; i < 3; i++) p.disc(x + std::cos(a + i * 2.1f) * 104 * s, y + std::sin(a + i * 2.1f) * 104 * s, (9 + i * 4) * s, i ? Near : Accent, BACK, 12);
        for (int i = 0; i < 12; i++) { float b = i * .5236f; p.rect(x + std::cos(b) * 126 * s, y + std::sin(b) * 126 * s, i % 3 ? 5.f : 12.f, 1.6f, Far, BACK, 2, -b * 57.29578f); }
    }
}

void stripes(Pen& p) {
    auto& r = p.rng;
    for (float x = 0; x < p.length; x += 1) {
        float w = r.range(10, 54), f = p.floor(x);
        p.rect(x, f + 170, w, 470, r.next() < .6f ? Far : Near, BACK, 1, 28);
        if (w > 30) p.rect(x + w * .55f + 8, f + 170, 3, 470, r.next() < .5f ? Far : Near, BACK, 2, 28);
        x += w + r.range(45, 130);
    }
}

void sea(Pen& p) {
    // Three rows of waves, the last one closest.
    for (int row = 0; row < 3; row++) {
        float w = 60 + row * 25.f, h = 10 + row * 5.f, level = 74 - row * 25.f;
        int z = row == 2 ? MID : BACK, fill = row == 0 ? Far : row == 1 ? Haze : Near, line = row == 0 ? Haze : row == 1 ? Far : Edge;
        for (float x = row * 17.f; x < p.length; x += w) {
            float f = p.floor(x + w / 2);
            p.put(3000, x + w / 2, f + level, 0, (w + .6f) / 30, h / 10, line, fill, z, 4 + row * 2);
            p.rect(x + w / 2, f + (level - h / 2) / 2, w + .6f, std::max(1.f, level - h / 2 + 1), fill, z, 4 + row * 2);
        }
    }
}

void dots(Pen& p) {
    for (float x = 0; x < p.length; x += 24) {
        float f = p.floor(x);
        int column = int(x / 24);
        for (int i = 0; i < 9; i++) {
            float d = 21.f - i * 2.3f;
            p.disc(x + (i % 2 ? 12 : 0), f + 8 + i * 20, d, (column / 9 + i / 4) % 2 ? Near : Far, BACK, 2);
        }
    }
}
}

void drawScene(Pen& p, Plan const& plan, Backdrop scene) {
    if (drawVista(p, scene) || drawBuildings(p, scene)) return;
    switch (scene) {
        case Backdrop::Peaks: return peaks(p, plan);
        case Backdrop::Pines: return pines(p);
        case Backdrop::Arches: return arches(p);
        case Backdrop::Clouds: return clouds(p);
        case Backdrop::Islands: return islands(p);
        case Backdrop::Factory: return factory(p);
        case Backdrop::Aurora: return aurora(p);
        case Backdrop::Cavern: return cavern(p);
        case Backdrop::Rings: return rings(p);
        case Backdrop::Stripes: return stripes(p);
        case Backdrop::Sea: return sea(p);
        case Backdrop::Dots: return dots(p);
        case Backdrop::Hall: return isReplica(plan.kit) ? drawReplicaScene(p, plan.kit, plan.thrift) : drawHall(p, plan.kit, plan.thrift);
        default: return drawPattern(p, scene);
    }
}

} // namespace deco
