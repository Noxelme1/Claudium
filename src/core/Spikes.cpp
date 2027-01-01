// Every style has a spike of its own, built from plain shapes. All of them are full in the middle and as high as the
// spike they replace, that is where the hitbox is.
#include "Pen.hpp"
#include <algorithm>
#include <cmath>

namespace deco {
namespace {

constexpr float DEG = 3.14159265f / 180;
constexpr int LINE = 1, BODY = 2, SOFT = 3, MARK = 4, TOP = 5;     // order of the layers

// Draws in the coordinates of a spike: u to the right, v up from the middle of its foot.
struct Drawer {
    Pen& pen; float x, y, rot, s, c, W, H, t; int line, body, soft, mark; bool flip, rich; int column = 0, section = 0;
    float m(float u) const { return flip ? -u : u; }
    void put(int id, float u, float v, float r, float sx, float sy, int slot, int zo) const {
        if (sx < .012f || sy < .012f) return;
        u = m(u);
        pen.put(id, x + u * c + v * s, y + v * c - u * s, rot + (flip ? -r : r), sx, sy, slot, slot, 5, zo);
    }
    void rect(float u, float v, float w, float h, int slot, int zo, float r = 0) const { put(916, u, v, r, w / 15, h / 15, slot, zo); }
    void bar(float u0, float v0, float u1, float v1, float w, int slot, int zo) const { rect((u0 + u1) / 2, (v0 + v1) / 2, w, std::hypot(u1 - u0, v1 - v0), slot, zo, std::atan2(u1 - u0, v1 - v0) / DEG); }
    void disc(float u, float v, float dx, float dy, int slot, int zo) const { put(497, u, v, 0, dx / 50, dy / 50, slot, zo); }
    void gem(float u, float v, float w, float h, int slot, int zo, float r = 0) const { put(53, u, v, r, w / 30, h / 30, slot, zo); }
    // Points into the direction r, (u,v) is the middle of its foot.
    void tri(float u, float v, float w, float h, float r, int slot, int zo) const { put(149, u + std::sin(r * DEG) * h / 2, v + std::cos(r * DEG) * h / 2, r, w / 30, h / 30, slot, zo); }
    // The same with a line around it. open: the line leaves out the foot.
    void lined(float u, float v, float w, float h, float r, int fill, bool open = false, int zo = 0) const {
        tri(u, v, w, h, r, line, zo + LINE);
        float in = w * h / (w + 2 * std::hypot(w / 2, h)), k = open ? 1 - t * 2 * std::hypot(w / 2, h) / h / w : (in - t) / in, up = open ? 0 : t;
        if (k > 0) tri(u + std::sin(r * DEG) * up, v + std::cos(r * DEG) * up, w * k, h * k, r, fill, zo + BODY);
    }
    // A triangle whose tip is not in the middle: from l over the tip at a to r.
    void ridge(float l, float a, float r, float v, float h, int lit, int dark, int zo) const {
        half(l, a, v, h, lit, zo); half(r, a, v, h, dark, zo);
    }
    // Right-angled: straight side at a, runs out at the end e.
    void half(float e, float a, float v, float h, int slot, int zo) const {
        float w = std::abs(a - e); if (w < .35f || h < .35f) return;
        bool left = (e < a) != flip;
        float mid = (a + e) / 2;
        if (left) pen.put(693, x + m(mid) * c + (v + h / 2) * s, y + (v + h / 2) * c - m(mid) * s, rot, w / 30, h / 30, slot, slot, 5, zo);
        else pen.put(693, x + m(mid) * c + (v + h / 2) * s, y + (v + h / 2) * c - m(mid) * s, rot + 90, h / 30, w / 30, slot, slot, 5, zo);
    }
    // Curved and pointed, one side bulges and the other one is hollow. lean: how far the tip hangs over. in: moves the
    // outline inwards, all but the foot.
    void horn(float u, float v, float w, float h, float lean, float r, int slot, int zo, float in = 0) const {
        using P = Pen::P;
        float mid = h * .46f, a = lean * .2f, side = lean < 0 ? -1.f : 1.f;
        P back[3] {{-side * w / 2, 0}, {a - side * w * .32f, mid}, {lean, h}}, front[3] {{side * w / 2, 0}, {a + side * w * .24f, mid}, {lean, h}};
        if (in > 0) {
            // Every side moves by the same distance, the corners are where they meet again.
            auto shift = [&](P p, P q, float d) { float l = std::hypot(q.x - p.x, q.y - p.y); return std::pair{P{p.x + (q.y - p.y) / l * d, p.y - (q.x - p.x) / l * d}, P{q.x + (q.y - p.y) / l * d, q.y - (q.x - p.x) / l * d}}; };
            auto cross = [](std::pair<P, P> m, std::pair<P, P> n) {
                float ax = m.second.x - m.first.x, ay = m.second.y - m.first.y, bx = n.second.x - n.first.x, by = n.second.y - n.first.y, d = ax * by - ay * bx;
                if (std::abs(d) < 1e-4f) return m.second;
                float t = ((n.first.x - m.first.x) * by - (n.first.y - m.first.y) * bx) / d; return P{m.first.x + ax * t, m.first.y + ay * t};
            };
            auto b1 = shift(back[0], back[1], in * side), b2 = shift(back[1], back[2], in * side), f1 = shift(front[0], front[1], -in * side), f2 = shift(front[1], front[2], -in * side);
            std::pair<P, P> foot {{-1, 0}, {1, 0}};
            back[0] = cross(b1, foot); front[0] = cross(f1, foot); back[1] = cross(b1, b2); front[1] = cross(f1, f2); back[2] = front[2] = cross(b2, f2);
            if ((front[0].x - back[0].x) * side < .5f || (front[1].x - back[1].x) * side < .3f || back[2].y < back[1].y) return;
        }
        float rs = std::sin(r * DEG), rc = std::cos(r * DEG);
        auto at = [&](P p) { float a = m(u + p.x * rc + p.y * rs), b = v + p.y * rc - p.x * rs; return P{x + a * c + b * s, y + b * c - a * s}; };
        auto put3 = [&](P a, P b, P q) { pen.triangle(at(a), at(b), at(q), slot, 5, zo); };
        put3(back[0], front[0], front[1]); put3(back[0], front[1], back[1]); put3(back[1], front[1], back[2]);
        // Closes the seams between them.
        if (slot != Shade) for (P p : {back[0], back[1]}) {
            P a = at(p), b = at(front[1]); float dx = b.x - a.x, dy = b.y - a.y, l = std::hypot(dx, dy) - 1.6f;
            if (l > .5f) pen.rect((a.x + b.x) / 2, (a.y + b.y) / 2, l, .6f, slot, 5, zo, -std::atan2(dy, dx) / DEG);
        }
    }
    void hornLined(float u, float v, float w, float h, float lean, float r, int fill) const { horn(u, v, w, h, lean, r, line, LINE); horn(u, v, w, h, lean, r, fill, BODY, t); }
    void face(Pen::P p, Pen::P q, Pen::P r, int slot, int zo) const {
        auto at = [&](Pen::P p) { float a = m(p.x); return Pen::P{x + a * c + p.y * s, y + p.y * c - a * s}; };
        pen.triangle(at(p), at(q), at(r), slot, 5, zo);
    }
    // Any outline whose corners can all be seen from the hub.
    void shape(std::initializer_list<Pen::P> pts, Pen::P hub, int fill, int zo, float w = 0) const {
        auto at = [&](Pen::P p) { float a = m(p.x); return Pen::P{x + a * c + p.y * s, y + p.y * c - a * s}; };
        for (auto p = pts.begin(); p != pts.end(); ++p) {
            auto q = p + 1 == pts.end() ? pts.begin() : p + 1;
            pen.triangle(at(hub), at(*p), at(*q), fill, 5, zo);
            if (w > 0) { bar(p->x, p->y, q->x, q->y, w, line, zo + 1); disc(p->x, p->y, w, w, line, zo + 1); }
        }
    }
    // A crystal: a column with a tip, one side in the light.
    void shard(float u, float v, float w, float h, float r, int zo) const {
        float rs = std::sin(r * DEG), rc = std::cos(r * DEG), tip = std::min(w * 1.15f, h * .55f), body = h - tip;
        auto p = [&](float a, float b) { return Layout::Spot{u + a * rc + b * rs, v + b * rc - a * rs}; };
        auto b = p(0, body / 2), f = p(0, body);
        rect(b.x, b.y, w, body + .2f, line, zo + LINE, r); tri(f.x, f.y, w, tip, r, line, zo + LINE);
        float in = w - 2 * t;
        if (in < 1) return;
        rect(b.x, b.y, in, body + .4f, body_, zo + BODY, r); tri(f.x, f.y, in, tip * in / w, r, body_, zo + BODY);
        auto l = p(-in / 4, body / 2);
        rect(l.x, l.y, in / 2, body, soft, zo + SOFT, r);
        if (rich) { auto g = p(-in / 4, body + tip * .16f); tri(g.x - 0, g.y - tip * .16f, in / 2, tip * .55f, r, soft, zo + SOFT); }
    }
    int body_ = Fill;
};

void shape(Drawer d, SpikeForm form) {
    float W = d.W, H = d.H, t = d.t; int line = d.line, body = d.body, soft = d.soft, mark = d.mark;
    auto across = [&](float w, float h, float v) { return w * (1 - v / h); };        // width of a triangle at a height
    switch (form) {
        case SpikeForm::Thorn: {        // of a bush: bent, a second one further down, leaves at the foot
            float b = -W * .1f;
            d.lined(b, H * .2f, W * .24f, H * .44f, -58, body, true);
            d.hornLined(b, 0, W * .54f, H, W * .26f, 0, body);
            d.tri(b + W * .03f, H * .1f, W * .15f, H * .56f, 7, mark, SOFT);
            if (d.rich) for (int e : {-1, 1}) { d.gem(b + e * W * .3f, H * .1f, W * .46f, H * .2f, CapDark, TOP, e * -24.f); d.gem(b + e * W * .3f, H * .13f, W * .36f, H * .1f, CapTop, TOP + 1, e * -24.f); }
            break;
        }
        case SpikeForm::Claw: {         // grows out of a socket, a groove along it
            float b = -W * .16f;
            d.hornLined(b, H * .06f, W * .58f, H * .94f, W * .38f, 0, body);
            d.horn(b - W * .05f, H * .16f, W * .15f, H * .64f, W * .27f, 0, mark, SOFT);
            d.disc(b, H * .07f, W * .76f, H * .28f, line, TOP); d.disc(b, H * .07f, W * .76f - 2 * t, H * .28f - 2 * t, body, TOP + 1);
            if (d.rich) for (int i = -1; i <= 1; i++) d.disc(b + i * W * .2f, H * .09f, W * .1f, H * .1f, mark, TOP + 2);
            break;
        }
        case SpikeForm::Shard:          // three crystals and a splinter
            d.shard(-W * .2f, 0, W * .25f, H * .66f, -21, 0); d.shard(W * .2f, 0, W * .23f, H * .54f, 25, 0);
            d.shard(0, 0, W * .34f, H, 2, 6);
            if (d.rich) { d.tri(W * .15f, 0, W * .16f, H * .34f, 9, line, 13); d.tri(-W * .16f, 0, W * .13f, H * .25f, -8, mark, 13); }
            break;
        case SpikeForm::Lance: {        // a railing: a spearhead on a shaft, two small ones next to it
            float w = W * .44f;
            for (int e : {-1, 1}) { d.rect(e * W * .35f, H * .2f, W * .07f, H * .4f, line, LINE); d.tri(e * W * .35f, H * .36f, W * .2f, H * .27f, 0, line, LINE); d.tri(e * W * .35f, H * .4f, W * .09f, H * .12f, 0, body, BODY); }
            d.rect(0, H * .25f, W * .16f, H * .5f, line, LINE); d.rect(0, H * .25f, W * .16f - 2 * t, H * .5f, body, BODY);
            d.tri(0, H * .5f, w, H * .16f, 180, line, LINE); d.tri(0, H * .5f, w, H * .5f, 0, line, LINE);
            d.tri(0, H * .5f - .1f, w - 2.6f * t, H * .1f, 180, body, BODY); d.tri(0, H * .5f, w - 2.6f * t, H * .5f * (w - 2.6f * t) / w, 0, body, BODY);
            d.tri(0, H * .5f, w * .3f, H * .26f, 0, mark, MARK);
            d.rect(0, H * .3f, W * .84f, H * .07f, line, SOFT); d.rect(0, H * .04f, W * .92f, H * .08f, line, SOFT);
            d.gem(0, H * .3f, W * .19f, H * .19f, line, MARK); d.gem(0, H * .3f, W * .1f, H * .1f, mark, TOP);
            break;
        }
        case SpikeForm::Drill: {        // a cone with a thread in a bolted collar
            float w = W * .66f, h = H * .8f, v0 = H * .2f;
            d.lined(0, v0, w, h, 0, body);
            d.half(-w / 2 + 2.2f * t, -t * .2f, v0 + t, h * (1 - 4 * t / w), soft, SOFT);
            for (int i = 0; i < 4; i++) { float v = h * (.1f + i * .19f), l = across(w, h, v) * 1.06f; d.rect(0, v0 + v, l + t, t * 1.15f, line, MARK, 17); }
            d.rect(0, H * .16f, W * .74f, H * .13f, line, MARK); d.rect(0, H * .16f, W * .74f - 2 * t, H * .13f - 1.4f * t, soft, TOP);
            d.rect(0, H * .06f, W * .96f, H * .13f, line, MARK); d.rect(0, H * .06f, W * .96f - 2 * t, H * .13f - 1.6f * t, body, TOP);
            for (int e : {-1, 1}) d.disc(e * W * .34f, H * .06f, H * .06f, H * .06f, mark, TOP + 1);
            break;
        }
        case SpikeForm::Flame: {        // tongues of fire
            float in = 2.1f * t;
            d.ridge(-W * .46f, -W * .4f, -W * .02f, 0, H * .66f, line, line, LINE); d.ridge(W * .02f, W * .4f, W * .46f, 0, H * .54f, line, line, LINE);
            d.ridge(-W * .46f + t, -W * .4f + t * .9f, -W * .02f - in, 0, H * .66f - 3 * t, body, body, BODY); d.ridge(W * .02f + in, W * .4f - t * .9f, W * .46f - t, 0, H * .54f - 3 * t, body, body, BODY);
            d.horn(-W * .03f, 0, W * .56f, H, W * .14f, 0, line, SOFT); d.horn(-W * .03f, 0, W * .56f, H, W * .14f, 0, body, MARK, t);
            d.horn(-W * .02f, 0, W * .3f, H * .58f, -W * .05f, 0, mark, TOP); d.ridge(-W * .36f, -W * .33f, -W * .16f, 0, H * .32f, mark, mark, SOFT); d.ridge(W * .16f, W * .33f, W * .37f, 0, H * .26f, mark, mark, SOFT);
            if (d.rich) { d.gem(W * .27f, H * .74f, W * .1f, H * .13f, mark, MARK); d.gem(-W * .29f, H * .84f, W * .07f, H * .1f, line, MARK); }
            break;
        }
        case SpikeForm::Rock: {         // weathered stone, one side in the light
            float a = -W * .06f, in = 1.7f * t;
            d.ridge(-W * .4f, a, W * .4f, 0, H, line, line, LINE); d.ridge(-W * .4f + in, a, W * .4f - in, t * .6f, H - 3 * t, soft, body, BODY);
            d.ridge(-W * .4f + in, a, W * .4f - in, t * .6f, H - 3 * t, body, body, BODY - 0); d.half(-W * .4f + in, a - W * .02f, t * .6f, H * .82f, soft, SOFT);
            for (int i = 0; i < (d.rich ? 3 : 1); i++) { float v = H * (.2f + i * .2f), l = W * .4f * (1 - v / H); d.rect(a + l * .5f, v, l * .62f, t * .8f, line, MARK, -12); }
            for (int e : {-1, 1}) { float u = e * W * .33f, h = H * (e > 0 ? .4f : .28f); d.ridge(u - W * .17f, u + W * .03f, u + W * .17f, 0, h, line, line, TOP); d.ridge(u - W * .17f + in, u + W * .03f, u + W * .17f - in, 0, h - 2.4f * t, body, body, TOP + 1); }
            break;
        }
        case SpikeForm::Holo: {         // two tubes that cross at the tip, a hovering one inside
            d.tri(0, 0, W * .8f, H * .84f, 0, body, LINE);
            float k = 1.12f;
            for (int e : {-1, 1}) { d.bar(e * W * .46f, 0, e * W * .46f * (1 - k), H * .88f * k, t * 1.5f, line, BODY); d.bar(e * W * .24f, H * .13f, 0, H * .55f, t * 1.1f, mark, SOFT); }
            d.rect(0, H * .13f, W * .48f, t * 1.1f, mark, SOFT); d.rect(0, t * .5f, W * .62f, t, line, BODY);
            break;
        }
        case SpikeForm::Split:          // two halves that are pushed apart by a glowing core
            for (int e : {-1, 1}) {
                d.half(e * W * .46f, e * W * .07f, 0, H * .86f, line, LINE); d.half(e * (W * .46f - 2.2f * t), e * (W * .07f + t), t, H * .86f - 4.4f * t, body, BODY);
                d.bar(e * W * .3f, t * 1.5f, e * W * .17f, H * .3f, t * .8f, soft, SOFT);
            }
            d.rect(0, H * .4f, W * .07f, H * .74f, mark, SOFT);
            d.gem(0, H * .89f, W * .2f, H * .24f, line, MARK); d.gem(0, H * .89f, W * .1f, H * .12f, mark, TOP);
            break;
        case SpikeForm::Blade: {        // broken black glass, light on one edge only
            auto blade = [&](float l, float a, float r, float h, int zo) { d.ridge(l, a, r, 0, h, line, body, zo); d.ridge(l + 2 * t, a + .3f * t, r - .8f * t, 0, h - 2.2f * t, body, body, zo + 1); };
            blade(-W * .5f, -W * .34f, -W * .06f, H * .56f, 1); blade(W * .04f, W * .34f, W * .5f, H * .68f, 1);
            blade(-W * .27f, W * .03f, W * .25f, H, 3);
            d.bar(W * .03f, H * .74f, -W * .03f, H * .34f, t * .7f, mark, 6); if (d.rich) { d.bar(-W * .03f, H * .34f, W * .06f, H * .1f, t * .7f, mark, 6); d.bar(-W * .02f, H * .38f, W * .1f, H * .48f, t * .55f, mark, 6); }
            break;
        }
        case SpikeForm::Steps: {        // out of cubes
            float c = W / 7, h = H / 6; static constexpr int N[] {7, 5, 5, 3, 3, 1};
            for (int i = 0; i < 6; i++) d.rect(0, (i + .5f) * h, N[i] * c, h + .2f, line, LINE);
            for (int i = 0; i < 5; i++) d.rect(0, (i + .5f) * h - (i ? h * .5f : 0) , (N[i] - 1.4f) * c, h * (i ? 1.4f : .7f), body, BODY);
            d.rect(-c * .55f, h * 1.6f, c, h, mark, SOFT); d.rect(-c * .55f, h * 2.8f, c, h, soft, SOFT); d.rect(c * 1.1f, h * .9f, c, h, soft, SOFT);
            break;
        }
        case SpikeForm::Cone: {         // striped, stands in cream
            float w = W * .72f, h = H * .96f;
            d.lined(0, H * .04f, w, h, 0, body);
            for (int i = 0; i < 4; i++) { float v = h * (.16f + i * .19f), l = across(w, h, v) - 2.4f * t; d.rect(0, H * .04f + v, l, h * .075f, i % 2 ? line : mark, SOFT, -19); }
            for (int i = 0; i < 5; i++) d.disc(W * (-.36f + i * .18f), H * .06f, W * .25f, H * (i % 2 ? .22f : .28f), i % 2 ? CapDark : CapTop, MARK + (i + 1) % 2);
            break;
        }
        case SpikeForm::Frame: {        // a drawing: beams, joints, cross braces
            float w = W * .84f, h = H * .96f;
            d.tri(0, 0, w, h, 0, body, LINE);
            auto side = [&](float q) { return w / 2 * (1 - q); };
            for (int e : {-1, 1}) d.bar(e * w / 2, 0, 0, h, t * .9f, line, BODY);
            float q[] {.02f, .32f, .6f};
            for (int i = 0; i < 3; i++) d.rect(0, h * q[i], side(q[i]) * 2, t * .8f, line, BODY);
            d.bar(-side(q[0]), h * q[0], side(q[1]), h * q[1], t * .6f, soft, BODY); d.bar(side(q[0]), h * q[0], -side(q[1]), h * q[1], t * .6f, soft, BODY); d.bar(-side(q[1]), h * q[1], side(q[2]), h * q[2], t * .6f, soft, BODY);
            for (int e : {-1, 1}) { d.rect(e * w / 2, h * .03f, t * 2.8f, t * 2.8f, line, SOFT); d.disc(e * side(q[1]), h * q[1], t * 2.6f, t * 2.6f, mark, SOFT); }
            d.disc(0, h * .96f, t * 2.6f, t * 2.6f, mark, SOFT);
            break;
        }
        case SpikeForm::Sting: {        // a needle on a full bulb
            float b = W * .56f;
            for (int e : {-1, 1}) d.lined(e * W * .3f, 0, W * .22f, H * .42f, e * 20.f, body, true);
            d.lined(0, H * .3f, W * .32f, H * .7f, 0, body, true, 2);
            d.disc(0, H * .26f, b, H * .52f, line, 5); d.disc(0, H * .26f, b - 2 * t, H * .52f - 2 * t, body, 6); d.disc(0, H * .21f, b * .66f, H * .3f, mark, 7); d.disc(-b * .16f, H * .34f, b * .15f, H * .1f, line, 8);
            d.rect(0, H * .53f, W * .22f, t, line, 7); d.rect(0, H * .03f, W * .7f, H * .07f, line, 8);
            break;
        }
        case SpikeForm::Tiles: {        // put together from small ones
            float w = W * .44f, h = H * .48f, g = W * .02f;
            for (int e : {-1, 1}) { d.lined(e * (w / 2 + g), 0, w, h, 0, body); d.tri(e * (w / 2 + g), h * .16f, w * .4f, h * .4f, 0, soft, SOFT); }
            d.lined(0, H * .52f, w, h, 0, body); d.tri(0, H * .52f + h * .16f, w * .4f, h * .4f, 0, soft, SOFT);
            d.tri(0, H * .47f, w * .78f, h * .78f, 180, mark, SOFT);
            break;
        }
        case SpikeForm::Burst: {        // needles in all directions
            struct N { float r, l, w; };
            for (auto [r, l, w] : {N{-58, .6f, .15f}, N{58, .6f, .15f}, N{-30, .82f, .18f}, N{30, .82f, .18f}, N{0, 1, .22f}}) d.lined(0, H * (r == 0 ? 0 : .06f), W * w, H * l, r, body, true);
            d.tri(0, H * .2f, W * .08f, H * .5f, 0, mark, SOFT);
            for (int e : {-1, 1}) d.tri(e * W * .08f, H * .18f, W * .06f, H * .4f, e * 30.f, mark, SOFT);
            d.disc(0, H * .08f, W * .46f, H * .36f, line, MARK); d.disc(0, H * .08f, W * .46f - 2 * t, H * .36f - 2 * t, body, TOP); d.disc(0, H * .09f, W * .18f, H * .14f, mark, TOP + 1);
            break;
        }
        case SpikeForm::Fin: {          // cuts through the water
            float b = -W * .14f;
            d.hornLined(b, 0, W * .72f, H, W * .38f, 0, body);
            d.horn(b - W * .12f, H * .05f, W * .16f, H * .7f, W * .3f, 0, soft, SOFT);
            for (int i = 0; i < 3; i++) d.bar(W * (-.02f + i * .09f), H * .16f, W * (.02f + i * .08f), H * (.42f - i * .07f), t * .7f, line, MARK);
            for (int i = 0; i < 4; i++) d.disc(W * (-.36f + i * .24f), H * .02f, W * .26f, H * (i % 2 ? .16f : .22f), i % 2 ? CapTop : line, TOP + i % 2);
            break;
        }
        // ---- after the originals ----
        case SpikeForm::Blood:          // Bloodbath: black with a thin line, in other parts one half is dark red
            d.t = t * .72f; d.lined(0, 0, W, H, 0, body);
            if (d.section % 2) d.half(-W * .5f + 2.2f * t, 0, t * .72f, H - 3 * t, CapDark, SOFT);
            break;
        case SpikeForm::Circles: {      // Nine Circles: solid yellow ones and black ones in turn, small ones of the other kind next to them
            bool loud = d.column % 2 == 0;
            for (int e : {-1, 1}) d.tri(e * W * .36f, 0, W * .3f, H * .42f, 0, loud ? line : mark, LINE);
            if (loud) d.tri(0, 0, W * .8f, H, 0, mark, BODY); else d.lined(0, 0, W * .8f, H, 0, body, false, 1);
            break;
        }
        case SpikeForm::Sonic:          // Sonic Wave: black with a white line, solid ones in between
            if (d.column % 2) { d.tri(0, 0, W * .84f, H, 0, Accent, LINE); }
            else { d.t = t * .8f; d.lined(0, 0, W * .92f, H, 0, body); }
            break;
        case SpikeForm::Tartar:         // Tartarus: a hollow one inside, or burning from below
            if (d.column % 3 == 1) { d.t = t * .7f; d.line = Main; d.lined(0, 0, W, H, 0, body); d.put(1011, 0, H * .19f, 0, W * .56f / 30, H * .32f / 30, Main, SOFT); }
            else { d.t = t * .7f; d.lined(0, 0, W, H, 0, body); d.tri(0, H * .16f, W * .6f, H * .6f, 0, line, SOFT); d.tri(0, H * .2f, W * .46f, H * .46f, 0, body, MARK); }
            break;
        case SpikeForm::Dead:           // Deadlocked: a heavy bright line, teeth along the foot like on its blocks
            d.t = t * 1.35f; d.lined(0, 0, W, H, 0, body);
            for (int i = -1; i <= 1; i++) d.tri(i * W * .2f, H * .1f, W * .19f, H * .2f, 0, mark, SOFT);
            break;
        case SpikeForm::Dream:          // Nightmare: black, turns light towards the foot
            d.lined(0, 0, W, H, 0, body); d.put(1011, 0, H * .17f, 0, W * .62f / 30, H * .24f / 30, line, SOFT); 
            break;
        case SpikeForm::Wind:           // Windy Landscape: one line inside of the other
            d.t = t * .8f; d.lined(0, 0, W, H, 0, body);
            d.tri(0, H * .13f, W * .62f, H * .62f, 0, soft, SOFT); d.tri(0, H * .13f, W * .56f, H * .56f, 0, line, MARK); d.tri(0, H * .13f + t * .6f, W * .56f - 3.2f * t, H * .56f - 3 * t, 0, body, TOP);
            break;
        case SpikeForm::Dash: {         // Fingerdash: solid white teeth, three to a block
            // The palette has no white, the yellow of the ground loses its colour.
            Pen pen = d.pen; pen.add = [&](Out o) { if (o.slot == CapTop) o.extra = "41,1,42,1,43,0a0a1a0a0,44,0a0a1a0a0"; d.pen.add(std::move(o)); };
            Drawer q {pen, d.x, d.y, d.rot, d.s, d.c, W, H, t, line, body, soft, mark, d.flip, d.rich};
            for (int e : {-1, 1}) q.tri(e * W * .32f, 0, W * .34f, H * .7f, 0, CapTop, LINE);
            q.tri(0, 0, W * .42f, H, 0, CapTop, BODY); d.rect(0, H * .04f, W, H * .08f, CapDark, MARK);
            break;
        }
        // ---- one for every style ----
        case SpikeForm::Grate:          // Foundry: a furnace with a barred door
            d.lined(0, 0, W, H, 0, body); d.tri(0, H * .13f, W * .62f, H * .56f, 0, mark, SOFT);
            for (int i = -2; i <= 2; i++) d.rect(i * W * .11f, H * .36f, t * .9f, H * .5f, body, MARK);
            d.rect(0, H * .34f, W * .5f, t, body, MARK); d.rect(0, H * .72f, W * .34f, t * 1.2f, line, TOP);
            for (int e : {-1, 1}) d.disc(e * W * .37f, H * .08f, t * 1.5f, t * 1.5f, line, TOP);
            break;
        case SpikeForm::Window: {       // Basilica: a lit lancet window between buttresses
            for (int e : {-1, 1}) { d.rect(e * W * .4f, H * .16f, W * .17f, H * .32f, line, LINE); d.rect(e * W * .4f, H * .15f, W * .17f - 2 * t, H * .3f, body, BODY); d.tri(e * W * .4f, H * .32f, W * .17f, H * .17f, 0, line, LINE); }
            d.lined(0, 0, W * .72f, H, 0, body);
            d.rect(0, H * .22f, W * .22f, H * .26f, mark, SOFT); d.tri(0, H * .35f, W * .22f, H * .22f, 0, mark, SOFT); d.rect(0, H * .3f, t * .7f, H * .44f, body, MARK); d.rect(0, H * .3f, W * .22f, t * .7f, body, MARK);
            d.rect(0, H * .9f, W * .16f, t, line, MARK);
            break;
        }
        case SpikeForm::Stake: {        // Sky Islands: sharpened poles, tied together
            int line = Frame;
            struct T { float u, h, r; int z; };
            for (auto [u, h, r, z] : {T{-.24f, .74f, -9, 0}, T{.24f, .68f, 10, 0}, T{0, 1, 0, 5}}) {
                float w = W * .25f, q = h * H, k = q * .3f, a = std::sin(r * DEG), b = std::cos(r * DEG), x = u * W;
                d.rect(x + a * (q - k) / 2, b * (q - k) / 2, w, q - k, line, z + 1, r); d.tri(x + a * (q - k), b * (q - k), w, k, r, line, z + 1);
                d.rect(x + a * (q - k) / 2, b * (q - k) / 2, w - 2 * t, q - k, Shade, z + 2, r); d.tri(x + a * (q - k), b * (q - k) + t * .3f, w - 2.6f * t, k - 3 * t, r, Edge, z + 2);
            }
            for (float v : {.22f, .34f}) { d.rect(0, H * v, W * .84f, t * 2.4f, line, 9, 4); d.rect(0, H * v, W * .84f - t, t * 1.1f, mark, 10, 4); }
            break;
        }
        case SpikeForm::Harpoon:        // Pirate Cove: barbs on a shaft, rope around its foot
            d.line = line = Fill; body = Edge;
            d.rect(0, H * .4f, W * .13f, H * .8f, line, LINE); d.lined(0, H * .58f, W * .46f, H * .42f, 0, body, false, 1);
            for (int e : {-1, 1}) { d.tri(e * W * .1f, H * .6f, W * .16f, H * .24f, e * 152.f, line, LINE); d.tri(e * W * .04f, H * .36f, W * .15f, H * .26f, e * 48.f, line, LINE); }
            d.tri(0, H * .66f, W * .14f, H * .2f, 0, mark, MARK);
            for (int i = 0; i < 3; i++) { d.disc(0, H * (.05f + i * .07f), W * (.72f - i * .16f), H * .13f, line, MARK + i); d.disc(0, H * (.05f + i * .07f), W * (.72f - i * .16f) - 2 * t, H * .13f - 1.4f * t, CapDark, MARK + i); }
            break;
        case SpikeForm::Peak: {         // Aurora: a mountain with snow
            float a = W * .05f;
            d.ridge(-W * .5f, a, W * .5f, 0, H, line, line, LINE); d.ridge(-W * .5f + 2.6f * t, a, W * .5f - 2.6f * t, t, H - 4 * t, Near, body, BODY);
            d.shape({{a, H}, {a - W * .24f, H * .56f}, {a - W * .1f, H * .64f}, {a - W * .02f, H * .46f}, {a + W * .09f, H * .62f}, {a + W * .22f, H * .54f}}, {a, H * .68f}, line, SOFT);
            d.ridge(-W * .5f, -W * .3f, -W * .12f, 0, H * .34f, line, body, MARK); d.ridge(W * .14f, W * .32f, W * .5f, 0, H * .28f, line, body, MARK);
            break;
        }
        case SpikeForm::Coil:           // Reactor: rings that charge the tip
            d.rect(0, H * .4f, W * .1f, H * .7f, mark, LINE);
            for (int i = 0; i < 5; i++) { float w = W * (.86f - i * .155f), v = H * (.08f + i * .148f); d.disc(0, v, w, H * .15f, line, BODY + i); d.disc(0, v, w - 2 * t, H * .15f - 1.5f * t, i % 2 ? soft : body, BODY + i); }
            d.lined(0, H * .72f, W * .22f, H * .28f, 0, mark, false, 6);
            for (int e : {-1, 1}) { d.bar(e * W * .06f, H * .84f, e * W * .2f, H * .76f, t * .6f, mark, 9); d.bar(e * W * .2f, H * .76f, e * W * .3f, H * .86f, t * .6f, mark, 9); }
            break;
        case SpikeForm::Halftone:       // Pop Art: printed with an offset
            d.tri(W * .09f, 0, W * .9f, H * .94f, 0, mark, LINE); d.t = t * 1.5f; d.line = Frame; d.lined(-W * .04f, 0, W * .9f, H, 0, CapTop, false, 1);
            for (int i = 0; i < 4; i++) for (int j = 0; j <= 3 - i; j++) d.disc(-W * .04f + (j - (3 - i) / 2.f) * W * .15f, H * (.16f + i * .16f), t * (1.9f - i * .25f), t * (1.9f - i * .25f), Main, MARK);
            break;
        case SpikeForm::Spire: {        // Cathedral: three roofs with crosses
            struct T { float u, w, h; };
            for (auto [u, w, h] : {T{-.32f, .28f, .6f}, T{.32f, .28f, .6f}, T{0, .42f, .92f}}) {
                int z = u == 0 ? 4 : 0;
                d.rect(u * W, h * H * .15f, w * W * .8f, h * H * .3f, line, z + 1); d.rect(u * W, h * H * .15f, w * W * .8f - 2 * t, h * H * .3f, body, z + 2);
                d.tri(u * W, h * H * .28f, w * W * 1.12f, h * H * .72f, 0, line, z + 2); d.half(u * W + w * W * .42f, u * W, h * H * .33f, h * H * .52f, body, z + 3);
                d.rect(u * W, h * H * .15f, w * W * .24f, h * H * .18f, mark, z + 3);
            }
            d.rect(0, H * .93f, t * .9f, H * .14f, line, 8); d.rect(0, H * .94f, W * .13f, t * .9f, line, 8);
            break;
        }
        case SpikeForm::Ringed:         // Orbit: a ring flies around it
            d.disc(0, H * .3f, W, H * .24f, line, LINE); d.disc(0, H * .3f, W - 2.4f * t, H * .24f - 2 * t, body, BODY);
            d.lined(0, H * .06f, W * .5f, H * .94f, 0, body, false, 2); d.half(-W * .13f, 0, H * .14f, H * .55f, soft, MARK + 1);
            d.bar(-W * .4f, H * .23f, 0, H * .19f, t * 1.2f, line, TOP + 1); d.bar(0, H * .19f, W * .4f, H * .23f, t * 1.2f, line, TOP + 1);
            d.disc(W * .42f, H * .24f, W * .13f, W * .13f, mark, TOP + 2); d.rect(0, H * .02f, W * .3f, t, line, LINE);
            break;
        case SpikeForm::Shell:          // Sunset Bay: a sea snail
            for (int i = 0; i < 5; i++) { float k = 1 - i * .185f, v = H * (.1f + i * .15f); d.disc((i % 2 ? .02f : -.02f) * W, v, W * .86f * k, H * .26f * (k * .5f + .5f), line, LINE + i * 2); d.disc((i % 2 ? .02f : -.02f) * W, v, W * .86f * k - 2 * t, H * .26f * (k * .5f + .5f) - 2 * t, i % 2 ? CapDark : body, BODY + i * 2); }
            d.tri(0, H * .7f, W * .2f, H * .3f, 0, line, 11); d.disc(W * .14f, H * .09f, W * .3f, H * .12f, mark, 11);
            break;
        case SpikeForm::Bamboo: {       // Jungle: cut at an angle, tied up
            int line = Fill;
            struct T { float u, w, h; int z; };
            for (auto [u, w, h, z] : {T{-.3f, .2f, .66f, 0}, T{.29f, .21f, .76f, 0}, T{-.02f, .24f, 1, 4}}) {
                float l = (u - w / 2) * W, r = (u + w / 2) * W, top = h * H, cut = top - H * .26f;
                d.rect(u * W, cut / 2, w * W, cut, line, z + 1); d.half(l, r, cut - .1f, top - cut, line, z + 1);
                d.rect(u * W, cut / 2, w * W - 2 * t, cut, CapDark, z + 2); d.rect(l + w * W * .32f, cut / 2, w * W * .18f, cut, CapTop, z + 3);
                d.half(l + 1.5f * t, r - t, cut, top - cut - 3 * t, mark, z + 2);
                for (int i = 1; i < 3; i++) d.rect(u * W, cut * i / 3 + (u < 0 ? 1.5f : 0), w * W + t, t * 1.2f, line, z + 4);
            }
            d.gem(W * .34f, H * .16f, W * .42f, H * .14f, CapTop, 9, -30);
            break;
        }
        case SpikeForm::Obelisk: {      // Relic: carved signs, a golden tip
            float a = W * .24f, b = W * .15f, top = H * .74f;
            d.shape({{-a, 0}, {a, 0}, {b, top}, {-b, top}}, {0, H * .3f}, body, LINE, t); d.lined(0, top, b * 2.3f, H * .26f, 0, mark, false, 3);
            for (int i = 0; i < 3; i++) { float v = H * (.24f + i * .17f); if (i == 1) d.gem(0, v, W * .15f, H * .13f, mark, MARK); else { d.rect(0, v, W * .16f, t * .9f, mark, MARK); d.rect(i ? W * .05f : -W * .05f, v + H * .045f, t * .9f, H * .08f, mark, MARK); } }
            d.rect(0, H * .05f, W * .82f, H * .1f, line, MARK); d.rect(0, H * .05f, W * .82f - 2 * t, H * .1f - 1.6f * t, body, TOP); d.rect(0, H * .13f, W * .62f, H * .07f, line, MARK);
            break;
        }
        case SpikeForm::Trace: {        // Circuit: conductors that end in pads
            d.t = t * .8f; d.lined(0, 0, W, H, 0, body);
            d.rect(0, H * .36f, t * .9f, H * .6f, mark, SOFT); d.disc(0, H * .68f, t * 2.4f, t * 2.4f, line, MARK);
            for (int e : {-1, 1}) { float v = H * (e > 0 ? .16f : .28f), u = e * W * (e > 0 ? .28f : .19f); d.bar(0, v + H * .1f, u * .5f, v, t * .8f, mark, SOFT); d.bar(u * .5f, v, u, v, t * .8f, mark, SOFT); d.disc(u, v, t * 2.2f, t * 2.2f, line, MARK); }
            break;
        }
        case SpikeForm::Duo:            // Monochrome: one half black, one half white
            d.half(-W * .48f, 0, 0, H, line, LINE); d.half(W * .48f, 0, 0, H, line, LINE); d.half(W * .48f - 2.4f * t, t * .4f, t, H - 4.6f * t, body, BODY);
            break;
        case SpikeForm::Dripstone:      // Crystal Cave: grown drop by drop
            for (int i = 0; i < 5; i++) { float k = 1 - i * .19f; d.tri(0, H * i * .135f, W * .9f * k, H * (.46f - i * .0f), 0, line, LINE + i * 2); d.tri(0, H * i * .135f, W * .9f * k - 2.6f * t, H * .46f - 2.6f * t, 0, i % 2 ? Near : body, BODY + i * 2); }
            d.gem(W * .02f, H * .3f, W * .07f, H * .2f, mark, 12); d.gem(-W * .16f, H * .13f, W * .06f, H * .15f, mark, 12);
            break;
        case SpikeForm::Trident:        // Ancient Temple: three points out of a slab
            for (int e : {-1, 1, 0}) { d.lined(e * W * .3f, H * .16f, W * .34f, H * (e ? .54f : .84f), 0, body, false, e ? 0 : 2); d.tri(e * W * .3f, H * .24f, W * .12f, H * (e ? .24f : .4f), 0, mark, e ? 3 : 5); }
            d.rect(0, H * .1f, W * .92f, H * .2f, line, TOP); d.rect(0, H * .1f, W * .92f - 2 * t, H * .2f - 2 * t, body, TOP + 1);
            for (int i = -1; i <= 1; i++) d.rect(i * W * .26f, H * .1f, W * .12f, H * .07f, mark, TOP + 2);
            break;
        case SpikeForm::Eclipse:        // Eclipse: a black sun in front of it
            d.tri(0, 0, W, H, 0, line, LINE); d.tri(0, t, W - 3.4f * t, H - 3.4f * t, 0, body, BODY);
            d.disc(0, H * .33f, W * .44f, W * .44f, mark, SOFT); d.disc(W * .03f, H * .35f, W * .38f, W * .38f, Frame, MARK);
            for (int i = 0; i < 3; i++) d.rect(0, H * (.66f + i * .08f), W * (.13f - i * .035f), t * .7f, mark, SOFT);
            break;
        case SpikeForm::Tower: {        // Night City: lit windows and an antenna
            d.rect(0, H * .24f, W * .72f, H * .48f, line, LINE); d.rect(0, H * .24f - t * .5f, W * .72f - 2 * t, H * .48f - t, body, BODY);
            d.rect(0, H * .57f, W * .42f, H * .22f, line, LINE); d.rect(0, H * .56f, W * .42f - 2 * t, H * .22f - t, body, BODY); d.tri(0, H * .67f, W * .24f, H * .33f, 0, line, LINE); d.disc(0, H * .97f, t * 2, t * 2, mark, MARK);
            for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) if ((i * 3 + j * 5 + d.column) % 4) d.rect((j - 1) * W * .19f, H * (.1f + i * .13f), W * .09f, H * .07f, (i + j) % 3 ? int(mark) : int(line), SOFT);
            for (int e : {-1, 1}) d.rect(e * W * .08f, H * .57f, W * .07f, H * .08f, mark, SOFT);
            break;
        }
        case SpikeForm::Nested:         // Core: a shaft of triangles
            for (int i = 0; i < 4; i++) { float k = 1 - i * .25f; d.tri(0, i * H * .055f, W * k, H * k, 0, i == 3 ? mark : line, LINE + i * 2); if (i < 3) d.tri(0, i * H * .055f + t * .55f, W * k - 2.8f * t, H * k - 2.8f * t, 0, body, BODY + i * 2); }
            break;
        case SpikeForm::Facets: {       // Low Poly: every face has a shade of its own
            Pen::P a {-W * .5f, 0}, b {W * .5f, 0}, c {W * .04f, H}, m {-W * .08f, H * .36f}, n {W * .22f, H * .54f}, l {-W * .24f, H * .5f}, f {W * .1f, 0};
            auto face = [&](Pen::P p, Pen::P q, Pen::P r, int slot) { d.face(p, q, r, slot, BODY); };
            face(a, m, l, Texture); face(a, f, m, body); face(f, b, n, Near); face(f, n, m, Texture); face(l, m, c, line); face(m, n, c, Near);
            break;
        }
        case SpikeForm::Lotus:          // Moonlit: a closed blossom
            for (auto [r, h, z] : {std::array{-46.f, .6f, 1.f}, {46.f, .6f, 1.f}, {-23.f, .82f, 3.f}, {23.f, .82f, 3.f}, {0.f, 1.f, 5.f}}) {
                float q = H * h, x = std::sin(r * DEG) * q / 2, y = std::cos(r * DEG) * q / 2; d.gem(x, y, W * .3f, q, line, int(z), r); d.gem(x, y, W * .3f - 2.6f * t, q - 5 * t, r == 0 ? body : int(CapDark), int(z) + 1, r);
            }
            d.gem(0, H * .36f, W * .08f, H * .44f, mark, 7); d.disc(0, H * .02f, W * .4f, H * .12f, line, 7);
            break;
        case SpikeForm::Wheat:          // Golden Hour: an ear of corn
            d.line = line = Fill;
            d.rect(0, H * .3f, W * .07f, H * .6f, line, LINE);
            for (int i = 0; i < 4; i++) for (int e : {-1, 1}) { float v = H * (.32f + i * .14f), u = e * W * (.13f - i * .012f); d.gem(u, v, W * .17f, H * .25f, line, BODY + i, e * 28.f); d.gem(u, v, W * .17f - 2 * t, H * .25f - 3 * t, mark, SOFT + i, e * 28.f); }
            d.lined(0, H * .72f, W * .17f, H * .28f, 0, mark, false, 6);
            for (int e : {-1, 1}) { d.bar(e * W * .12f, H * .66f, e * W * .26f, H * .92f, t * .6f, line, LINE); d.horn(e * W * .04f, 0, W * .14f, H * .42f, e * W * .3f, 0, CapDark, LINE); }
            break;
        case SpikeForm::Tentacle: {     // Abyss: reaches out of the deep
            constexpr int N = 8;
            for (int pass : {0, 1}) for (int i = 0; i < N; i++) { float q = float(i) / N, w = W * .46f * (1 - q * .82f), u = W * .15f * std::sin(q * 5.2f), v = H * (.08f + q * .84f); d.disc(u, v, w + (pass ? -2 * t : 0), w * 1.1f + (pass ? -2 * t : 0), pass ? body : line, pass ? BODY : LINE); }
            d.lined(W * .15f * std::sin(4.7f), H * .8f, W * .14f, H * .2f, 6, body);
            for (int i = 0; i < 4; i++) { float q = i / 5.f; d.disc(W * .15f * std::sin(q * 5.2f) + W * .09f * (1 - q), H * (.1f + q * .84f), W * .13f * (1 - q * .7f), W * .13f * (1 - q * .7f), mark, SOFT); }
            break;
        }
        case SpikeForm::Flask:          // Toxic Lab: broken glass, something bubbles in it
            d.lined(0, 0, W * .88f, H * .88f, 0, body); d.rect(0, H * .66f, W * .26f, H * .16f, line, LINE); d.rect(0, H * .66f, W * .26f - 2 * t, H * .16f, body, BODY); d.lined(0, H * .72f, W * .26f, H * .28f, 0, body);
            d.tri(0, H * .05f, W * .7f, H * .48f, 0, mark, SOFT);
            d.disc(-W * .1f, H * .16f, W * .11f, W * .11f, body, MARK); d.disc(W * .09f, H * .24f, W * .08f, W * .08f, body, MARK); d.disc(W * .01f, H * .46f, W * .09f, W * .09f, mark, MARK); d.disc(-W * .03f, H * .6f, W * .06f, W * .06f, mark, MARK);
            for (int i = 0; i < 2; i++) d.rect(W * (.24f - i * .06f), H * (.12f + i * .12f), W * .1f, t * .7f, line, TOP);
            break;
        case SpikeForm::Rose:           // Rose Garden: a bud on a stem full of thorns
            d.rect(0, H * .3f, W * .1f, H * .6f, CapTop, LINE);
            for (int i = 0; i < 3; i++) { int e = i % 2 ? 1 : -1; d.tri(e * W * .04f, H * (.12f + i * .13f), W * .13f, H * .2f, e * 62.f, CapTop, LINE); }
            for (int e : {-1, 1}) d.gem(e * W * .24f, H * .1f, W * .42f, H * .19f, CapDark, LINE, e * -22.f);
            for (int e : {-1, 1}) { d.gem(e * W * .1f, H * .66f, W * .27f, H * .46f, line, BODY, e * 14.f); d.gem(e * W * .1f, H * .66f, W * .27f - 2 * t, H * .46f - 3.4f * t, mark, SOFT, e * 14.f); }
            d.gem(0, H * .73f, W * .28f, H * .54f, line, MARK); d.gem(0, H * .73f, W * .28f - 2 * t, H * .54f - 4 * t, mark, TOP); d.bar(-W * .05f, H * .62f, W * .05f, H * .78f, t * .7f, line, TOP + 1);
            for (int e : {-1, 1}) d.tri(e * W * .02f, H * .44f, W * .12f, H * .2f, e * 50.f, CapTop, TOP + 1);
            break;
        case SpikeForm::Bolt:           // Storm: lightning that strikes upwards
            d.shape({{-W * .3f, 0}, {W * .22f, 0}, {W * .12f, H * .3f}, {W * .32f, H * .34f}, {W * .06f, H}, {W * .04f, H * .55f}, {-W * .22f, H * .5f}}, {W * .03f, H * .4f}, body, LINE, t);
            d.bar(-W * .06f, H * .08f, W * .0f, H * .4f, t * 1.2f, mark, MARK); d.bar(0, H * .4f, W * .14f, H * .44f, t * 1.2f, mark, MARK); d.bar(W * .14f, H * .44f, W * .09f, H * .76f, t * 1.2f, mark, MARK);
            for (int e : {-1, 1}) d.tri(e * W * .4f, 0, W * .16f, H * .3f, e * 12.f, line, LINE);
            break;
        case SpikeForm::Prism:          // Evolution: the front of a pyramid, its sides are drawn in real depth
            d.tri(0, 0, W, H, 0, mark, LINE); d.tri(0, 0, W * .94f, H * .5f, 0, Texture, BODY); d.tri(0, H * .02f, W * .8f, H * .82f, 0, mark, SOFT);
            if (d.section % 2) { d.tri(0, H * .1f, W * .5f, H * .56f, 0, Fill, MARK); d.tri(0, H * .13f, W * .38f, H * .42f, 0, CapTop, TOP); }
            else { d.bar(0, H * .99f, -W * .5f, 0, 1, line, TOP); d.bar(0, H * .99f, W * .5f, 0, 1, line, TOP); }
            break;
        case SpikeForm::Kite:           // Flat Wave: flat black, a light rhomb lies in it
            d.tri(0, 0, W, H, 0, Frame, LINE); d.rect(0, H * .02f, W, 2 * t, Frame, LINE);
            d.gem(0, H * .34f, W * .42f, H * .5f, Edge, BODY); d.gem(0, H * .34f, W * .42f - 2.6f * t, H * .5f - 3.4f * t, Texture, MARK);
            break;
        case SpikeForm::Slats: {        // Retro Wave: cut into stripes like its sun
            float v = 0;
            for (int i = 0; i < 6; i++) {
                float h = H * (.075f + i * .012f), a = W * .5f * (1 - v / H), b = W * .5f * (1 - (v + h) / H);
                d.rect(0, v + h / 2, 2 * b, h, i % 2 ? mark : line, LINE); d.half(-a, -b, v, h, i % 2 ? mark : line, LINE); d.half(a, b, v, h, i % 2 ? mark : line, LINE);
                v += h + H * (.055f - i * .008f);
            }
            d.tri(0, v, W * (1 - v / H), H - v, 0, line, LINE);
            break;
        }
        default: d.lined(0, 0, W, H, 0, body); d.tri(0, H * .16f, W * .4f, H * .42f, 0, mark, SOFT);
    }
}

} // namespace

SpikeForm spikeForm(Plan const& p) {
    if (p.spikeForm != SpikeForm::Auto) return p.spikeForm;
    switch (p.cap) {
        case Cap::Grass: case Cap::Leaves: return SpikeForm::Thorn;
        case Cap::Snow: return SpikeForm::Shard;
        case Cap::Drip: return SpikeForm::Flame;
        case Cap::Blocky: return SpikeForm::Steps;
        case Cap::Plate: return SpikeForm::Drill;
        case Cap::Bricks: return SpikeForm::Lance;
        case Cap::Neon: return SpikeForm::Holo;
        default: break;
    }
    switch (p.kit) {
        case Kit::Foundry: return SpikeForm::Drill;
        case Kit::Gothic: return SpikeForm::Lance;
        case Kit::Tech: return SpikeForm::Split;
        case Kit::Tartarus: return SpikeForm::Tartar;
        case Kit::SonicWave: return SpikeForm::Sonic;
        case Kit::Bloodbath: return SpikeForm::Blood;
        default: return SpikeForm::Blade;
    }
}

void drawSpike(Pen& pen, Plan const& plan, SpikeSpot const& s) {
    float r = s.rot * DEG, sn = std::sin(r), cs = std::cos(r);
    bool dark = plan.spikes == 2, tiny = s.w < 15 || s.h < 10;
    auto seed = (unsigned(int(s.x * 7)) * 73856093u ^ unsigned(int(s.y * 7)) * 19349663u) >> 5;
    Drawer d {pen, s.x - sn * s.h / 2, s.y - cs * s.h / 2, s.rot, sn, cs, s.w, s.h, std::clamp(s.h / 30, .55f, 1.6f) * 1.5f,
        Edge, dark ? Frame : Fill, dark ? Texture : Shade, Accent, seed % 2 == 1, plan.thrift < 1};
    d.body_ = d.body; d.column = std::abs(int(std::floor((s.x * cs - s.y * sn) / 30))); d.section = pen.part(s.x);
    auto form = spikeForm(plan);
    // The simple one: small spikes, and all of them when there are too many objects.
    if (tiny || plan.thrift > 1) {
        bool bent = form == SpikeForm::Thorn || form == SpikeForm::Claw || form == SpikeForm::Fin || form == SpikeForm::Flame;
        if (bent && plan.thrift < 2) { d.hornLined(-s.w * .1f, 0, s.w * .8f, s.h, s.w * .25f, 0, d.body); return; }
        d.lined(0, 0, s.w, s.h, 0, d.body); d.tri(0, s.h * .2f, s.w * .34f, s.h * .4f, 0, d.mark, SOFT);
        return;
    }
    // A low one is a group of small ones, the highest in the middle.
    if (s.h < s.w * .62f) {
        auto part = [&](float u, float k) {
            Drawer q = d; float w = std::min(s.w * .42f, s.h * 1.1f) * k;
            q.x += u * cs; q.y -= u * sn; q.W = w; q.H = s.h * k; q.t = d.t * .85f; q.rich = false;
            // Levels have hundreds of these, only the one in the middle gets the full shape.
            if (u == 0) shape(q, form); else { q.lined(0, 0, w * .8f, q.H, 0, q.body); }
        };
        part(-s.w * .31f, .72f); part(s.w * .31f, .72f); part(0, 1);
        return;
    }
    shape(d, form);
}

void drawSpikeRow(Pen& pen, Plan const& plan, std::vector<SpikeSpot> const& row) {
    auto& a = row.front(); auto& b = row.back();
    float r = a.rot * DEG, s = std::sin(r), c = std::cos(r);
    auto foot = [&](SpikeSpot const& q, float u) { return Layout::Spot{q.x - s * q.h / 2 + c * u, q.y - c * q.h / 2 - s * u}; };
    auto p = foot(a, -a.w / 2), q = foot(b, b.w / 2);
    float len = std::hypot(q.x - p.x, q.y - p.y), tall = 0;
    for (auto& t : row) tall = std::max(tall, t.h);
    float x = (p.x + q.x) / 2, y = (p.y + q.y) / 2;
    auto put = [&](int id, float u, float v, float turn, float sx, float sy, int slot, int z, int zo) { pen.put(id, x + u * c + v * s, y + v * c - u * s, a.rot + turn, sx, sy, slot, slot, z, zo); };
    int n = std::max(1, int(std::ceil(len / MAX_W)));
    // Light rises behind the row.
    if (plan.glow > 0) for (int i = 0, k = std::max(1, int(len / 34)); i < k; i++) put(1886, len * ((i + .5f) / k - .5f), tall * .3f, 0, (len / k + 34) / 60, tall * 1.7f / 60, Glow, 1, -1);
    if (plan.thrift > 1 || row.size() < 2) return;
    switch (spikeForm(plan)) {
        case SpikeForm::Thorn: case SpikeForm::Rock: case SpikeForm::Shard: case SpikeForm::Blade: case SpikeForm::Burst: case SpikeForm::Claw:
            // Small ones grow in the gaps, never higher than half a spike.
            for (size_t i = 0; i + 1 < row.size(); i++) {
                auto m = foot(row[i], row[i].w / 2);
                float h = std::min(row[i].h, row[i + 1].h) * .36f, w = h * .66f;
                pen.put(149, m.x + s * h / 2, m.y + c * h / 2, a.rot, w / 30, h / 30, Edge, Edge, 5, 0);
                pen.put(149, m.x + s * h * .36f, m.y + c * h * .36f, a.rot, w * .55f / 30, h * .6f / 30, plan.spikes == 2 ? Frame : Fill, Fill, 5, 1);
            }
            break;
        case SpikeForm::Drill: case SpikeForm::Lance: case SpikeForm::Split: case SpikeForm::Holo: case SpikeForm::Frame:
            for (int i = 0; i < n; i++) put(916, len * ((i + .5f) / n - .5f), 1, 0, len / n / 15, 2 / 15.f, Edge, 5, 1);
            break;
        default: break;
    }
}

} // namespace deco
