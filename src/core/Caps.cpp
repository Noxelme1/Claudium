#include "Pen.hpp"

namespace deco {
namespace {
struct Local {
    Pen& pen; Surface const& s;
    float rot = -std::atan2(s.uy, s.ux) * 180 / 3.14159265f;
    // a runs along the surface from its middle, d points into the open air.
    void put(int id, float a, float d, float sx, float sy, int slot, int detail, int z, int zo, float turn = 0) {
        pen.put(id, s.x + s.ux * a - s.uy * d, s.y + s.uy * a + s.ux * d, rot + turn, sx, sy, slot, detail, z, zo);
    }
    void rect(float a, float d, float w, float h, int slot, int z, int zo) {
        int n = std::max(1, int(std::ceil(w / MAX_W)));
        for (int i = 0; i < n; i++) put(916, a - w / 2 + w / n * (i + .5f), d, w / n / 15, h / 15, slot, slot, z, zo);
    }
    void glow(float reach, int slot, int z, int zo) {
        int n = std::max(1, int(std::ceil(s.len / MAX_W)));
        for (int i = 0; i < n; i++) put(1011, -s.len / 2 + s.len / n * (i + .5f), reach / 2, s.len / n / 30, reach / 30, slot, slot, z, zo);
    }
    // Pieces of about the given width that fill the whole length.
    template <class F> void tiles(float width, F&& f) {
        int n = std::max(1, int(s.len / width + .5f));
        for (int i = 0; i < n; i++) f(-s.len / 2 + s.len / n * (i + .5f), s.len / n, i);
    }
    template <class F> void scatter(float from, float to, float margin, F&& f) {
        for (float a = -s.len / 2 + margin + pen.rng.range(0, from); a < s.len / 2 - margin; a += pen.rng.range(from, to)) f(a);
    }
};
}

void drawCap(Pen& pen, Plan const& plan, Surface const& s) {
    Local l {pen, s};
    auto& rng = pen.rng;
    float T = s.thick;
    switch (plan.cap) {
        case Cap::None: return;
        case Cap::Grass: {
            float h = std::min(17.f, T * .72f);
            l.tiles(28, [&](float a, float w, int) { l.put(967, a, -h / 2, (w + .4f) / 30, h / 23, CapDark, CapTop, 5, 6); });
            l.scatter(7, 17, 5, [&](float a) {
                static constexpr struct { int id; float h; } BLADES[] {{406, 14}, {407, 8}, {414, 13}, {941, 16}};
                auto b = BLADES[rng.pick(4)];
                float k = rng.range(.55f, .95f);
                l.put(b.id, a, b.h * k / 2 - 1, k * (rng.next() < .5f ? -1 : 1), k, CapTop, CapTop, 1, 6);
            });
            break;
        }
        case Cap::Snow: {
            float h = std::min(16.f, T * .75f);
            l.tiles(30, [&](float a, float w, int) { l.put(62, a, -h / 2, (w + .4f) / 30, h / 16, CapTop, CapTop, 5, 6); });
            l.scatter(16, 40, 12, [&](float a) { float w = std::min(rng.range(22, 52), (s.len / 2 - std::abs(a)) * 2); l.put(497, a, 0, w / 50, rng.range(.1f, .17f), CapTop, CapTop, 5, 5); });
            break;
        }
        case Cap::Drip: {
            float h = std::min(17.f, T * .7f);
            l.tiles(30, [&](float a, float w, int) { l.put(62, a, -h / 2, (w + .4f) / 30, h / 16, CapTop, CapTop, 5, 6); });
            if (T >= 24) l.scatter(18, 48, 7, [&](float a) {
                float d = rng.range(3, std::min(17.f, T - h - 4)), w = rng.range(4, 7);
                l.put(916, a, -h * .6f - d / 2, w / 15, (d + 2) / 15, CapTop, CapTop, 5, 6);
                l.put(497, a, -h * .6f - d, w * 1.25f / 50, w * 1.25f / 50, CapTop, CapTop, 5, 6);
            });
            l.scatter(26, 60, 12, [&](float a) { l.put(916, a, -3.6f, rng.range(.4f, .9f), .1f, Edge, Edge, 5, 9); l.put(1764, a + 10, -3.6f, .2f, .2f, Edge, Edge, 5, 9); });
            break;
        }
        case Cap::Plate: {
            float h = T < 20 ? 4.5f : 7;
            l.rect(0, -h / 2 + 1, s.len + 3, h, CapTop, 5, 9);
            l.rect(0, -h, s.len + 1, 2.2f, CapDark, 5, 9);
            l.rect(0, .4f, s.len + 3, 1.1f, Edge, 5, 10);
            if (s.len >= 45) l.tiles(60, [&](float a, float w, int i) {
                if (i) l.put(916, a - w / 2, -h / 2 + .4f, 1.3f / 15, (h - 1) / 15, Frame, Frame, 5, 10);
                for (int k : {-1, 1}) l.put(1764, a + k * (w / 2 - 6), -h / 2 + .6f, .3f, .3f, CapDark, CapDark, 5, 10);
            });
            break;
        }
        case Cap::Planks: {
            float h = std::min(10.f, T * .62f);
            l.tiles(31, [&](float a, float w, int) { l.put(1843, a, -h / 2 + 1, (w + .8f) / 30 * (rng.next() < .5f ? -1 : 1), h / 10, CapTop, CapTop, 5, 9); });
            break;
        }
        case Cap::Bricks: {
            float h = std::min(12.f, T * .7f);
            bool half = rng.next() < .5f;
            for (float a = -s.len / 2; a < s.len / 2 - .5f;) {
                float left = s.len / 2 - a, w = std::min(half || left < 25 ? 15.f : 30.f, left);
                l.put(w < 20 ? 874 : 873, a + w / 2, -h / 2 + .5f, w / (w < 20 ? 15 : 30), h / 15, CapTop, CapTop, 5, 9);
                a += w; half = rng.next() < .3f;
            }
            l.rect(0, -h - .6f, s.len, 2, Frame, 5, 7);
            break;
        }
        case Cap::Neon:
            l.rect(0, -1.7f, s.len, 3.4f, Edge, 5, 9);
            if (plan.glow > 0) l.glow(38, Glow, -1, 2);
            if (T >= 14) l.tiles(24, [&](float a, float w, int i) { l.put(916, a, -7, w * (i % 3 ? .3f : .62f) / 15, 1.7f / 15, CapTop, CapTop, 5, 9); });
            break;
        case Cap::Leaves: {
            float h = std::min(24.f, T * .95f);
            static constexpr int IDS[] {2987, 2988, 2989, 2990};
            l.tiles(25, [&](float a, float w, int) { l.put(IDS[rng.pick(4)], a, -h / 2 + 1, (w + 1) / 30, h / 30, CapTop, CapTop, 5, 9); });
            l.scatter(12, 26, 9, [&](float a) { float k = rng.range(.4f, .72f); l.put(1919 + rng.pick(3), a, 9 * k, k * (rng.next() < .5f ? -1 : 1), k, CapTop, CapDark, 1, 6); });
            break;
        }
        case Cap::Blocky: {
            float h = T < 20 ? 3.5f : 5;
            l.rect(0, -h / 2, s.len, h, CapTop, 5, 9);
            for (float a = -s.len / 2; a < s.len / 2 - 2;) {
                float w = std::min(rng.range(5, 19), s.len / 2 - a), d = rng.next() < .3f ? 0 : 2.5f * std::round(rng.range(1, std::min(5.f, (T - h) / 4)));
                if (d > 0) { l.put(916, a + w / 2, -h - d / 2 + .3f, w / 15, d / 15, CapTop, CapTop, 5, 9); l.put(916, a + w / 2, -h - d - 1, w / 15, 2.f / 15, CapDark, CapDark, 5, 8); }
                a += w;
            }
            break;
        }
    }
}

void drawTrim(Pen& pen, Plan const& plan, Surface const& s) {
    Local l {pen, s};
    auto& rng = pen.rng;
    switch (plan.cap) {
        case Cap::Grass:
            l.scatter(11, 30, 5, [&](float a) { float k = rng.range(.45f, .95f); l.put(rng.next() < .6f ? 941 : 942, a, 7 * k, k * .8f, k, CapDark, CapDark, 1, 4); });
            break;
        case Cap::Snow:
            l.scatter(7, 24, 5, [&](float a) { float h = rng.range(5, 17), w = rng.range(4, 7); l.put(149, a, h / 2 - .5f, w / 30, h / 30, CapTop, CapTop, 1, 4); });
            break;
        case Cap::Plate:
            l.rect(0, -1.6f, s.len, 3.2f, CapDark, 5, 9);
            if (s.len >= 45) l.tiles(48, [&](float a, float, int) { l.put(916, a, 1.8f, .85f, .24f, CapDark, CapDark, 1, 5); l.put(916, a, 3.2f, .5f, .07f, Accent, Accent, 1, 6); });
            break;
        case Cap::Planks:
            l.rect(0, -1.4f, s.len, 2.8f, CapDark, 5, 9);
            if (s.len >= 28) l.tiles(42, [&](float a, float, int) { l.put(916, a, 2.5f, .42f, .4f, CapDark, CapDark, 1, 5); });
            break;
        case Cap::Bricks:
            l.tiles(14, [&](float a, float w, int) { l.put(916, a, 1.7f, w * .55f / 15, .28f, CapDark, CapDark, 1, 5); });
            break;
        case Cap::Neon:
            if (plan.glow > 0 && plan.craft == Craft::None) l.glow(24, Light, -1, 2);
            l.tiles(24, [&](float a, float w, int i) { if (i % 2) l.put(916, a, 1.4f, w * .7f / 15, .12f, CapTop, CapTop, 1, 5); });
            break;
        case Cap::Leaves:
            l.scatter(16, 44, 6, [&](float a) {
                float h = rng.range(7, 30);
                l.put(916, a, h / 2, .07f, h / 15, CapDark, CapDark, 1, 4);
                for (float y = 5; y < h; y += 6) l.put(1764, a + (int(y) % 2 ? 1.8f : -1.8f), y, .42f, .3f, CapTop, CapTop, 1, 5);
                l.put(1764, a, h, .5f, .5f, Accent, Accent, 1, 5);
            });
            break;
        case Cap::Blocky:
            l.scatter(12, 34, 6, [&](float a) { float w = rng.range(5, 12), h = 2.5f * std::round(rng.range(1, 4)); l.put(916, a, h / 2 - .3f, w / 15, h / 15, Frame, Frame, 1, 5); });
            break;
        default: break;
    }
}

} // namespace deco
