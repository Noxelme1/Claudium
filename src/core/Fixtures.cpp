// What holds the things the player uses, and the spikes. After the usual ways of real levels: something round behind an orb,
// a gate around a portal, a socket under a pad, a small coloured core and a common foot for spikes that stand together.
#include "Pen.hpp"
#include <algorithm>
#include <cmath>
#include <initializer_list>

namespace deco {
namespace {

bool is(int id, std::initializer_list<int> list) { return std::find(list.begin(), list.end(), id) != list.end(); }

// The hue of an orb, a pad or a portal, 0..359.
int hueOf(int id) {
    switch (id) {
        case 1333: case 1332: case 1334: case 47: return 0;
        case 45: case 286: case 749: case 745: return 28;
        case 200: return 42;
        case 36: case 35: case 11: case 111: case 1933: case 142: return 50;
        case 1022: case 1704: case 12: case 99: case 202: return 118;
        case 84: case 67: case 10: case 46: case 287: case 201: case 660: case 1594: return 190;
        case 747: case 2064: case 2902: return 215;
        case 3004: case 3005: case 1331: case 1330: return 272;
        case 141: case 140: case 13: case 101: case 203: case 1751: return 305;
        default: return 190;
    }
}
// The signal channel is red, every object turns it to its own hue.
std::string tint(int hue) {
    if (hue > 180) hue -= 360;
    auto s = std::to_string(hue) + "a1a1a0a0";
    return "41,1,42,1,43," + s + ",44," + s;
}

struct Local {      // coordinates that turn with an object
    Pen& pen; float x, y, rot, k; float s, c;
    Local(Pen& p, float px, float py, float r, float scale) : pen(p), x(px), y(py), rot(r), k(scale), s(std::sin(r * 3.14159265f / 180)), c(std::cos(r * 3.14159265f / 180)) {}
    void put(int id, float u, float v, float r, float sx, float sy, int slot, int detail, int z, int zo, std::string extra = "") const {
        pen.add({id, x + (u * c + v * s) * k, y + (v * c - u * s) * k, rot + r, sx * k, sy * k, slot, detail, z, zo, std::move(extra)});
    }
    void rect(float u, float v, float w, float h, int slot, int z, int zo, float r = 0) const { put(916, u, v, r, w / 15, h / 15, slot, slot, z, zo); }
    void disc(float d, int slot, int z, int zo) const { put(497, 0, 0, 0, d / 50, d / 50, slot, slot, z, zo); }
    // A box with an outline.
    void box(float u, float v, float w, float h, int line, int fill, int z, int zo) const { rect(u, v, w, h, line, z, zo); rect(u, v, w - 2.4f, h - 2.4f, fill, z, zo + 1); }
};

enum class Mount { Ring, Gear, Petals, Brackets, Blades, Gems };
Mount mountOf(Plan const& p) {
    auto scene = [&](std::initializer_list<Backdrop> l) { return std::any_of(p.backdrop.begin(), p.backdrop.end(), [&](auto b) { return std::find(l.begin(), l.end(), b) != l.end(); }); };
    if (p.kit == Kit::Tech) return Mount::Brackets;
    if (p.kit == Kit::Gothic) return Mount::Gems;
    if (p.kit == Kit::Tartarus) return Mount::Blades;
    if (p.kit != Kit::None || scene({Backdrop::Gears, Backdrop::Factory, Backdrop::Clocktower, Backdrop::Nuclear})) return Mount::Gear;
    if (p.cap == Cap::Grass || p.cap == Cap::Leaves || p.cap == Cap::Blocky || scene({Backdrop::Pines, Backdrop::Garlands})) return Mount::Petals;
    if (p.cap == Cap::Snow || scene({Backdrop::Shards, Backdrop::Diamonds, Backdrop::Cavern, Backdrop::Arches, Backdrop::Ruins, Backdrop::Idols, Backdrop::Spires})) return Mount::Gems;
    if (scene({Backdrop::Thornrows, Backdrop::Battlements, Backdrop::Masonry})) return Mount::Blades;
    if (scene({Backdrop::Grid, Backdrop::City, Backdrop::Hexes, Backdrop::Blocks, Backdrop::Echo, Backdrop::Stripes, Backdrop::Board, Backdrop::Lab, Backdrop::Cubes})) return Mount::Brackets;
    return Mount::Ring;
}

// Draws around a portal: u along the way of the player, v along its opening. The portal looks like a ring seen from the
// side, so everything around it lies on ellipses.
struct Around {
    Local at; int side; float a, b, cu; int rim; std::string light; bool rich;
    float m(float u) const { return side * u; }
    void put(int id, float u, float v, float r, float sx, float sy, int slot, int zo) const { if (std::min(sx, sy) >= .012f) at.put(id, m(u + cu), v, side * r, sx, sy, slot, slot, -1, zo, slot == SIGNAL ? light : ""); }
    void rect(float u, float v, float w, float h, int slot, int zo, float r = 0) const { put(916, u, v, r, w / 15, h / 15, slot, zo); }
    void bar(float u0, float v0, float u1, float v1, float w, int slot, int zo) const { rect((u0 + u1) / 2, (v0 + v1) / 2, w, std::hypot(u1 - u0, v1 - v0), slot, zo, std::atan2(u1 - u0, v1 - v0) * 57.29578f); }
    void box(float u, float v, float w, float h, int fill, int zo, float r = 0, float t = 1.3f) const { rect(u, v, w, h, rim, zo, r); rect(u, v, w - 2 * t, h - 2 * t, fill, zo + 1, r); }
    void disc(float u, float v, float dx, float dy, int slot, int zo) const { put(497, u, v, 0, dx / 50, dy / 50, slot, zo); }
    void gem(float u, float v, float w, float h, int slot, int zo, float r = 0) const { put(53, u, v, r, w / 30, h / 30, slot, zo); }
    void tri(float u, float v, float w, float h, float r, int slot, int zo) const { put(149, u + std::sin(r / 57.29578f) * h / 2, v + std::cos(r / 57.29578f) * h / 2, r, w / 30, h / 30, slot, zo); }
    // (u,v) is the middle of the foot.
    void fang(float u, float v, float w, float h, float r, int fill, int zo, float t = 1.3f) const {
        tri(u, v, w, h, r, rim, zo);
        float s = std::hypot(w / 2, h), in = w * h / (w + 2 * s), k = (in - t) / in;
        if (k > .15f) tri(u + std::sin(r / 57.29578f) * t, v + std::cos(r / 57.29578f) * t, w * k, h * k, r, fill, zo + 1);
    }
    // Bent, for flames.
    void horn(float u, float v, float w, float h, float lean, int slot, int zo) const { face({u - w / 2, v - 4}, {u + w / 2, v - 4}, {u + lean * .3f + w * .2f, v + h * .45f}, slot, zo); face({u - w / 2, v - 4}, {u + lean * .3f + w * .2f, v + h * .45f}, {u - lean * .2f - w * .3f, v + h * .4f}, slot, zo); face({u + lean * .3f + w * .2f, v + h * .45f}, {u - lean * .2f - w * .3f, v + h * .4f}, {u + lean, v + h}, slot, zo); }
    // A filled ellipse with a line around it that is as thick everywhere.
    void plate(float grow, int line, int fill, int zo, float t = 1.6f) const { disc(0, 0, 2 * (a + grow), 2 * (b + grow), line, zo); disc(0, 0, 2 * (a + grow - t), 2 * (b + grow - t), fill, zo + 1); }
    // What the ring opens into: dark, with light that gathers at its edge.
    void opening(int zo) const { disc(0, 0, 2 * a, 2 * b, SIGNAL, zo); disc(0, 0, 2 * a - 5, 2 * b - 5, Fill, zo + 1); }
    using P = Pen::P;
    static P at_(float r, float d) { return {std::sin(r / 57.29578f) * d, std::cos(r / 57.29578f) * d}; }
    // Round ones: everything around the middle of the portal.
    void circle(float d, int slot, int zo) const { disc(0, 0, d, d, slot, zo); }
    void ring(float d, float w, int line, int fill, int zo) const { circle(d, line, zo); circle(d - 2 * w, fill, zo + 1); }
    void hexagon(float d, int slot, int zo, float r = 0) const { put(405, 0, 0, r, d / 30, d / 30, slot, zo); }
    void gear(float d, int line, int body, int zo) const { at.put(676, m(cu), 0, 0, d / 51, d / 51, line, body, -1, zo); }
    // n places on a circle. f gets the place, the direction outwards and a number.
    template <class F> void spin(int n, float r, F&& f, float from = 0) const { for (int i = 0; i < n; i++) { float w = from + i * 360.f / n; P p = at_(w, r); f(p.x, p.y, w, i); } }
    void arc(float d, float from, float to, float w, int slot, int zo) const {
        int n = std::max(1, int((to - from) / 16));
        for (int i = 0; i < n; i++) { P p = at_(from + (to - from) * i / n, d / 2), q = at_(from + (to - from) * (i + 1) / n, d / 2); bar(p.x * 1.004f, p.y * 1.004f, q.x * 1.004f, q.y * 1.004f, w, slot, zo); }
    }
    void face(P p, P q, P t, int slot, int zo) const {
        Pen pen = at.pen; pen.add = [&](Out o) { if (slot == SIGNAL) o.extra = light; at.pen.add(std::move(o)); };
        auto w = [&](P e) { float u = m(e.x + cu); return P{at.x + (u * at.c + e.y * at.s) * at.k, at.y + (e.y * at.c - u * at.s) * at.k}; };
        pen.triangle(w(p), w(q), w(t), slot, -1, zo);
    }
    // Any outline around the middle. w: a line along it.
    void shape(std::vector<P> const& l, int slot, int zo, float w = 0) const {
        // The faces meet in thin seams, a disc closes them.
        float in = 1e9f; for (size_t i = 0; i < l.size(); i++) { P p = l[i], q = l[(i + 1) % l.size()]; in = std::min(in, std::abs(p.x * q.y - p.y * q.x) / std::max(.1f, std::hypot(q.x - p.x, q.y - p.y))); }
        circle(2 * in, slot, zo);
        for (size_t i = 0; i < l.size(); i++) { P p = l[i], q = l[(i + 1) % l.size()]; face({0, 0}, p, q, slot, zo); if (w > 0) { bar(p.x, p.y, q.x, q.y, w, rim, zo + 1); disc(p.x, p.y, w, w, rim, zo + 1); } }
    }
    // n places along the ellipse at the distance d. f gets the place, the direction outwards and a number.
    template <class F> void each(int n, float d, F&& f, float phase = 0) const {
        for (int i = 0; i < n; i++) {
            // Even steps along the line, not in the angle: an ellipse this narrow would get crowded at its ends.
            float w = (i + phase) / n * 6.2831853f, q = w - .24f * std::sin(2 * w) * (b - a) / b;
            float u = std::sin(q), v = std::cos(q), nu = u / a, nv = v / b, l = std::hypot(nu, nv); nu /= l; nv /= l;
            f(u * a + nu * d, v * b + nv * d, std::atan2(nu, nv) * 57.29578f, i);
        }
    }
};

Gate gateOf(Plan const& p) {
    if (p.gate != Gate::Auto) return p.gate;
    if (p.kit == Kit::Gothic || p.cap == Cap::Bricks) return Gate::Arch;
    switch (mountOf(p)) {
        case Mount::Gear: return Gate::Machine;
        case Mount::Petals: return Gate::Wreath;
        case Mount::Brackets: return Gate::Bracket;
        case Mount::Blades: return Gate::Maw;
        case Mount::Gems: return Gate::Crystal;
        default: return Gate::Rune;
    }
}

// The frame behind a portal or an orb, d says how big its opening is.
void drawGate(Pen& pen, Plan const& plan, LayoutObject const& o, Around const& d, float up, float down) {
    using P = Pen::P;
    int rim = d.rim, part = pen.part(o.px);
    bool upright = std::abs(std::remainder(d.at.rot, 360.f)) < 1, slim = d.b > d.a * 1.2f;
    auto gate = gateOf(plan);
    // A building stands on the ground. Turned around, or for something small and round, only its material is left.
    bool built = gate == Gate::Arch || gate == Gate::Posts || gate == Gate::Gable || gate == Gate::Canyon || gate == Gate::Pylon;
    float a = d.a, b = d.b, R = b + 2;
    if (built && (!upright || !slim)) {
        int n = gate == Gate::Posts ? 8 : gate == Gate::Gable ? 16 : 12; float w = 6.2831853f * (a + b) / 2 / n;
        d.each(n, 5, [&](float u, float v, float r, int i) {
            if (gate == Gate::Canyon) d.box(u, v, w * (i % 3 ? 1.1f : .9f), i % 2 ? 13.f : 17.f, i % 2 ? Texture : Fill, 2, r + (i * 7 % 5 - 2) * 4);
            else if (gate == Gate::Posts) { d.box(u, v, w * .95f, 7, Texture, 2, r); d.box(u, v, 6, 10, Fill, 4, r + 45 / 2.f); }
            else if (gate == Gate::Gable) d.fang(u, v, w * 1.05f, i % 4 ? 11.f : 20.f, r, Fill, 2);
            else { d.box(u, v, w * 1.02f, 12, i % 2 ? Texture : Fill, 2, r); if (gate == Gate::Pylon && i % 3 == 0) d.box(u * 1.16f, v * 1.16f, w * .7f, 8, Fill, 1, r); }
        }, gate == Gate::Posts ? .5f : 0.f);
        d.plate(1, rim, Fill, 6, 1.3f); d.opening(8);
        return;
    }
    // Chains hold heavy gates.
    if (upright && (gate == Gate::Machine || gate == Gate::Maw) && d.rich) for (int e : {-1, 1}) {
        float reach = e > 0 ? up : down, from = (b + 10) * o.scale;
        if (e < 0 || reach > 190 || reach < from + 12) continue;
        for (int k : {-1, 1}) for (float y = from; y < reach; y += 13) pen.put(237, o.px + d.m(d.cu) * o.scale + k * 12 * o.scale, o.py + y + 6.5f, 0, .42f, .44f, Near, Near, -3, 9);
    }
    switch (gate) {
        // ---- as in the originals ----
        case Gate::Octagram:        // Flat Wave: two black squares, a rhomb with a light line inside
            for (float r : {0.f, 45.f}) d.rect(0, 0, 1.62f * R + 14, 1.62f * R + 14, Frame, 1, r);
            d.gem(0, 0, 2 * R + 17, 2 * R + 17, Edge, 2); d.gem(0, 0, 2 * R + 11, 2 * R + 11, Texture, 3); d.circle(2 * R - 8, SIGNAL, 4); d.circle(2 * R - 14, Frame, 5);
            break;
        case Gate::Cog:             // Nine Circles: an orange ring full of black teeth
            d.gear(2 * R + 26, Far, Frame, 1); d.circle(2 * R + 2, Far, 3);
            d.spin(8, R * .84f, [&](float u, float v, float r, int) { d.rect(u, v, R * .22f, R * .3f, Frame, 4, r); });
            d.circle(2 * R - R * .34f, Frame, 5); d.arc(2 * R - R * .5f, 200, 340, 1.6f, Far, 7);
            break;
        case Gate::Blood:           // Bloodbath: a red disc, a black cogwheel in front of it
            d.put(1886, 0, 0, 0, R / 13, R / 13, Light, 1);
            d.circle(2 * R + 16, Main, 2); d.gear(2 * R + 7, Frame, Frame, 3); d.circle(2 * R - 14, CapDark, 4); d.circle(2 * R - 20, Frame, 5);
            break;
        case Gate::Zigzag:          // Sonic Wave: rings with twelve corners, links lead to them
            for (int k : {0, 1}) d.spin(12, 0, [&](float, float, float w, int) {
                float o1 = R + 10 - k * 13, o2 = R - k * 13, q = 15; P p = d.at_(w, o1), l = d.at_(w - q, o2), t = d.at_(w + q, o2);
                d.face({0, 0}, l, p, k ? int(Fill) : int(Accent), 2 + k); d.face({0, 0}, p, t, k ? int(Fill) : int(Accent), 2 + k);
            });
            d.circle(2 * R - 28, Fill, 4);
            for (int e : {-1, 1}) { d.rect(e * (R + 17.f), 0, 18, 4, Accent, 1); d.disc(e * (R + 29.f), 0, 13, 13, Accent, 2); d.disc(e * (R + 29.f), 0, 7, 7, Fill, 3); }
            break;
        case Gate::Hexagon:         // Tartarus: burning hexagon, thorny saws look out behind it
            d.put(1886, 0, 0, 0, R / 13, R / 13, Light, 0);
            d.spin(18, R - 3, [&](float u, float v, float r, int i) { d.tri(u, v, 13, i % 2 ? 15.f : 24.f, r + 16, Frame, 1); });
            d.hexagon(2 * R + 14, Main, 3, part % 2 ? 90.f : 0.f); d.hexagon(2 * R + 5, Frame, 4, part % 2 ? 90.f : 0.f); d.hexagon(2 * R - 1, Texture, 5, part % 2 ? 90.f : 0.f);
            for (int i = -2; i <= 2; i++) { float v = i * R * .3f, w = 2 * R * (i == 0 ? 1.02f : i % 2 ? .92f : .72f); d.rect(0, v, w, 1.4f, Frame, 7); for (int j : {-1, 1}) d.rect(j * R * .3f + (i % 2 ? 6 : -6), v + R * .15f, 1.4f, R * .3f, Frame, 7); }
            break;
        case Gate::Beams: {         // Deadlocked: light breaks out to both sides
            static constexpr float LEN[] {54, 34, 62, 40, 50};
            for (int e : {-1, 1}) for (int i = 0; i < 5; i++) { P f = d.at_(e * (90.f + (i - 2) * 19), R * .3f), g = d.at_(e * (90.f + (i - 2) * 19), R * .3f + LEN[(i + (e > 0)) % 5]); float w = 5.5f; P n = d.at_(e * (90.f + (i - 2) * 19) + 90, 1); d.face(f, {g.x + n.x * w, g.y + n.y * w}, {g.x - n.x * w, g.y - n.y * w}, SIGNAL, 1 + i % 2); }
            for (int e : {-1, 1}) {
                float v = e * (b + 8); d.rect(0, v, 38, 13, rim, 4); d.rect(0, v, 35, 10, Frame, 5);
                for (int i = -2; i <= 2; i++) d.rect(i * 7.f, v, 3.4f, 10, Main, 6, 28);
                for (int i = -2; i <= 2; i++) d.tri(i * 7.f, v - e * 6.5f, 6.4f, 6, e > 0 ? 180.f : 0.f, Accent, 5);
            }
            break;
        }
        case Gate::Spokes:          // Nightmare: a wheel, a star with four points behind it
            d.spin(4, 0, [&](float u, float v, float r, int) { d.tri(u, v, 26, R + 34, r, rim, 1); d.tri(u, v, 14, R + 24, r, Frame, 2); });
            d.ring(2 * R + 4, 2.4f, rim, Frame, 3);
            d.spin(8, R * .5f, [&](float u, float v, float r, int) { d.rect(u, v, 3.2f, R, rim, 5, r); }, 22.5f);
            d.ring(R * .62f, 2.4f, rim, Frame, 6);
            break;
        case Gate::Notched: {       // Windy Landscape: a pale ring with gaps, open on one side
            d.circle(2 * R + 12, Frame, 1);
            d.spin(18, R + 6, [&](float u, float v, float r, int i) { if (i % 6 != 5) d.rect(u, v, 9, 7, rim, 2, r); });
            d.arc(2 * R + 2, 32, 328, 5.5f, rim, 3); d.arc(2 * R - 11, 200, 520, 1.8f, Accent, 4); d.circle(2 * R - 22, Texture, 5); d.circle(2 * R - 26, Frame, 6);
            break;
        }
        case Gate::Dashes:          // Fingerdash: thin rings that spread
            d.put(1886, 0, 0, 0, R / 13, R / 13, Light, 0); d.circle(2 * R - 4, Fill, 1);
            for (int i = 0; i < 6; i++) d.arc(2 * R + 2, i * 60.f, i * 60.f + 42, 3.4f, CapTop, 3);
            for (int i = 0; i < 10; i++) d.arc(2 * R + 17, i * 36.f + 12, i * 36.f + 30, 1.8f, Main, 2);
            d.arc(2 * R + 32, 40, 110, 1.4f, CapTop, 2); d.arc(2 * R + 32, 220, 290, 1.4f, CapTop, 2); d.arc(2 * R - 14, 0, 360, 1.2f, Main, 3);
            break;
        // ---- one for every style ----
        case Gate::Press: {         // Foundry: the two halves of a furnace door
            float h = b + 8;
            for (int e : {-1, 1}) {
                d.box(e * (a + 8), 0, 19, 2 * h, Fill, 3, 0, 1.6f); for (int k : {-1, 1}) { d.bar(e * (a + 1), k * h * .12f, e * (a + 15), k * h * .5f, 1.6f, rim, 5); d.bar(e * (a + 15), k * h * .12f, e * (a + 1), k * h * .5f, 1.6f, rim, 5); d.disc(e * (a + 8), k * h * .8f, 6, 6, rim, 5); d.disc(e * (a + 8), k * h * .8f, 3, 3, SIGNAL, 6); }
                d.box(0, e * (h + 4), 2 * a + 46, 12, Fill, 7, 0, 1.6f); d.shape({{-13, e * (h + 9)}, {13, e * (h + 9)}, {8, e * (h + 17)}, {-8, e * (h + 17)}}, Fill, 1);
                d.rect(0, e * (h + 13), 24, 9, rim, 2); d.rect(0, e * (h + 13), 20.8f, 9, Fill, 3); d.rect(0, e * (h + 4), 26, 2.4f, SIGNAL, 9); for (int k : {-1, 1}) d.disc(k * (a + 14), e * (h + 4), 4, 4, rim, 9);
            }
            d.rect(0, 0, 2 * a, 2 * h, Fill, 1); d.put(1011, 0, -h * .35f, 0, 2 * a / 30, h * 1.3f / 30, SIGNAL, 2);
            break;
        }
        case Gate::Rosette:         // Basilica: a round window full of glass
            d.spin(12, R - 3, [&](float u, float v, float, int) { d.disc(u, v, R * .54f, R * .54f, rim, 2); d.disc(u, v, R * .54f - 3.2f, R * .54f - 3.2f, Fill, 3); });
            d.ring(2 * R + 1, 1.6f, rim, Fill, 4);
            d.spin(12, R * .72f, [&](float u, float v, float r, int i) { d.gem(u, v, R * .34f, R * .46f, i % 3 ? int(Shade) : SIGNAL, 6, r); });
            d.spin(12, R * .62f, [&](float u, float v, float r, int) { d.rect(u, v, 1.6f, R * .72f, rim, 7, r); }, 15);
            d.ring(R * .9f, 1.6f, rim, Fill, 8);
            break;
        case Gate::Posts:           // Sky Islands: a wooden gate with a hanging lantern on each side
            for (int e : {-1, 1}) {
                d.box(e * (a + 5), -3, 11, 2 * b + 14, Texture, 3); d.rect(e * (a + 3), -3, 2, 2 * b + 6, Shade, 5); d.box(e * (a + 5), -b - 7, 17, 7, Fill, 6);
                d.rect(e * (a + 21), b - 5, 1.6f, 12, rim, 2); d.box(e * (a + 21), b - 16, 11, 14, Fill, 3); d.rect(e * (a + 21), b - 16, 5, 8, SIGNAL, 5); d.rect(e * (a + 21), b - 8, 14, 2.4f, rim, 5);
            }
            d.box(0, b + 4, 2 * a + 62, 8, Texture, 6); d.box(0, b + 15, 2 * a + 74, 9, Fill, 6); for (int e : {-1, 1}) d.face({e * (a + 36.f), b + 10}, {e * (a + 36.f), b + 20}, {e * (a + 50.f), b + 25}, rim, 5);
            for (int i = -4; i <= 4; i++) { float w = 8.f + (i * i * 5) % 7; d.gem(i * 11.f, b + 21, 15, 9, i % 2 ? CapTop : CapDark, 8, i * 5.f); d.rect(i * 11.f + 3, b + 18 - w * .3f, 2, w, i % 2 ? CapTop : CapDark, 8); }
            break;
        case Gate::Helm:            // Pirate Cove: the wheel of a ship
            d.spin(8, R + 9, [&](float u, float v, float r, int) { d.box(u, v, 6.5f, 25, Texture, 2, r); P p = d.at_(r, R + 23); d.disc(p.x, p.y, 11, 11, rim, 4); d.disc(p.x, p.y, 8, 8, Main, 5); });
            d.ring(2 * R + 8, 1.6f, rim, Main, 4); d.spin(8, R - 1, [&](float u, float v, float r, int) { d.rect(u, v, 1.6f, 10, rim, 6, r); }, 22.5f);
            d.ring(2 * R - 12, 1.6f, rim, Fill, 6); d.spin(8, R * .46f, [&](float u, float v, float r, int) { d.box(u, v, 5.5f, R * .8f, Texture, 8, r, 1); });
            d.arc(2 * R - 18, 0, 360, 1.8f, SIGNAL, 8);
            break;
        case Gate::Frost:           // Aurora: a snow crystal
            d.spin(6, R * .62f, [&](float u, float v, float r, int) {
                d.rect(u, v, 4, R * 1.3f, rim, 3, r);
                for (float k : {.72f, .96f, 1.18f}) { P p = d.at_(r, R * k); float l = R * (k > 1.1f ? .2f : k > .9f ? .34f : .26f); for (int e : {-1, 1}) { P q = d.at_(r + e * 48, l); d.bar(p.x, p.y, p.x + q.x, p.y + q.y, 3, rim, 3); } }
                P t = d.at_(r, R * 1.32f); d.gem(t.x, t.y, 9, 13, rim, 4, r); d.gem(t.x, t.y, 4.5f, 7, SIGNAL, 5, r);
            });
            d.hexagon(R * 1.24f, rim, 5, 90); d.hexagon(R * 1.14f, Fill, 6, 90); d.hexagon(R * .98f, SIGNAL, 7, 90); d.hexagon(R * .9f, Fill, 8, 90);
            break;
        case Gate::Arc:             // Reactor: coils around a core
            d.ring(2 * R + 14, 1.8f, rim, Fill, 2); d.arc(2 * R - 1, 0, 360, 7, SIGNAL, 4);
            d.spin(10, R - .5f, [&](float u, float v, float r, int) { d.box(u, v, 9, 14, Fill, 5, r); for (int k : {-1, 1}) { P q = d.at_(r, k * 3.f); d.rect(u + q.x, v + q.y, 9, 1.2f, rim, 7, r); } });
            d.ring(2 * R - 14, 1.6f, rim, Fill, 7); d.arc(2 * R - 24, 20, 160, 2, rim, 9); d.arc(2 * R - 24, 200, 340, 2, rim, 9);
            break;
        case Gate::Boom: {          // Pop Art: BOOM
            static constexpr float LEN[] {30, 17, 24, 14, 28, 19, 22}; std::vector<P> l, k;
            for (int i = 0; i < 14; i++) { float w = i * 360.f / 14; P p = d.at_(w, R + LEN[i % 7]), q = d.at_(w + 12.9f, R - 2); l.push_back(p); l.push_back(q); k.push_back(d.at_(w, R * .8f + LEN[i % 7] * .55f)); k.push_back(d.at_(w + 12.9f, R * .72f)); }
            for (auto& p : l) p = {p.x + 5, p.y - 5}; d.shape(l, Frame, 1); for (auto& p : l) p = {p.x - 5, p.y + 5}; 
            d.shape(l, Accent, 3); for (size_t i = 0; i < l.size(); i++) { P p = l[i], q = l[(i + 1) % l.size()]; d.bar(p.x, p.y, q.x, q.y, 3, Frame, 4); d.disc(p.x, p.y, 3, 3, Frame, 4); }
            d.shape(k, CapTop, 5); d.spin(18, R * .72f, [&](float u, float v, float, int i) { d.disc(u, v, i % 2 ? 4.f : 6.f, i % 2 ? 4.f : 6.f, SIGNAL, 6); });
            break;
        }
        case Gate::Gable: {         // Cathedral: a pointed roof between two towers
            float w = a + 5, top = b * .5f, foot = -b - 6;
            d.face({-w - 4, top - 2}, {w + 4, top - 2}, {0, b + 40}, rim, 1); d.face({-w + 1, top}, {w - 1, top}, {0, b + 34}, Fill, 2);
            d.rect(0, (top + foot) / 2, 2 * w, top - foot, Fill, 3); d.put(1011, 0, foot + (top - foot) * .55f, 0, (2 * w - 10) / 30, (top - foot) * 1.1f / 30, SIGNAL, 4);
            d.disc(0, b + 4, 17, 17, rim, 5); d.disc(0, b + 4, 14, 14, Fill, 6); d.spin(6, 4.4f, [&](float u, float v, float, int) { d.disc(u, v + b + 4, 4.4f, 4.4f, SIGNAL, 7); });
            d.rect(0, b + 46, 2.2f, 15, rim, 3); d.rect(0, b + 48, 8, 2.2f, rim, 3);
            for (int i = 0; i < 3; i++) for (int e : {-1, 1}) { float k = .2f + i * .26f; d.gem(e * (w + 6) * (1 - k), top + (b + 42 - top) * k, 6, 9, rim, 2, e * 40.f); }
            for (int e : {-1, 1}) {
                float u = e * (w + 3); d.box(u, (top + foot) / 2 + 2, 12, top - foot + 6, Fill, 6); d.rect(u, foot + (top - foot) * .42f, 3.4f, 20, SIGNAL, 8); d.tri(u, foot + (top - foot) * .42f + 10, 3.4f, 6, 0, SIGNAL, 8);
                d.box(u, top + 6, 17, 5, Fill, 8); d.fang(u, top + 8, 13, 32, 0, Fill, 6); d.disc(u, top + 40, 4, 4, rim, 8); d.box(u, foot + 1, 19, 7, Fill, 8);
            }
            break;
        }
        case Gate::Saturn: {        // Orbit: a planet, its wide ring runs around it
            constexpr int N = 26; float t = 20 / 57.29578f, s = std::sin(t), c = std::cos(t);
            auto band = [&](float x, float y, float w, int slot, int zo) { P last {}; for (int i = 0; i <= N; i++) { float q = i * 6.2831853f / N, u = std::cos(q) * x, v = std::sin(q) * y; P p {u * c - v * s, u * s + v * c}; if (i) d.bar(last.x * 1.01f, last.y * 1.01f, p.x * 1.01f, p.y * 1.01f, w, slot, i <= N / 2 ? zo : zo + 8); last = p; } };
            band(R + 30, 19, 6, rim, 1); band(R + 21, 13, 2.4f, SIGNAL, 1);
            d.ring(2 * R, 1.8f, rim, Fill, 3); for (int i = 0; i < 3; i++) d.rect(i * 4.f - 5, 24.f - i * 21, 2 * R * (i == 1 ? .86f : .72f), 6, i == 1 ? int(Shade) : int(Texture), 5, 0);
            d.disc(-R * .72f, R * .98f, 14, 14, rim, 5); d.disc(-R * .72f, R * .98f, 11, 11, Accent, 6);
            break;
        }
        case Gate::Panes: {         // Glass: eight panes that hold each other
            std::vector<P> l; for (int i = 0; i < 8; i++) l.push_back(d.at_(i * 45.f, i % 2 ? R * .82f : R + 20)); static constexpr int COLOR[] {Texture, Shade, Fill, Accent, Shade, Texture, Accent, Fill};
            for (int i = 0; i < 8; i++) { P p = l[i], q = l[(i + 1) % 8]; d.face({0, 0}, p, q, COLOR[i], 2); d.bar(p.x, p.y, q.x, q.y, 2, rim, 5); d.bar(0, 0, p.x, p.y, 1.4f, rim, 4); d.gem(p.x, p.y, 8, 8, rim, 6); P h = {(p.x + q.x) * .34f, (p.y + q.y) * .34f}; if (i % 2 == 0) d.face(h, {h.x + (p.x - h.x) * .7f, h.y + (p.y - h.y) * .7f}, {h.x + (q.x - h.x) * .5f, h.y + (q.y - h.y) * .5f}, rim, 3); }
            d.shape({{0, R * .8f}, {R * .5f, 0}, {0, -R * .8f}, {-R * .5f, 0}}, Fill, 7, 1.8f); 
            break;
        }
        case Gate::Shell: {         // Sunset Bay: a scallop, its ribs open upwards
            float v0 = -b - 4;
            for (int pass : {0, 1}) for (int i = -4; i <= 4; i++) { P p = d.at_(i * 14.f, (b + R) * (1.02f - i * i * .012f) - 12), n = d.at_(i * 14.f + 90, 1); float w = 12.5f - pass * 1.6f; int slot = pass ? (i % 2 ? int(Fill) : int(Texture)) : rim; d.face({0, v0}, {p.x + n.x * w, v0 + p.y + n.y * w}, {p.x - n.x * w, v0 + p.y - n.y * w}, slot, 2 + pass * 2 + (i + 8) % 2); d.disc(p.x, v0 + p.y, 2 * w, 2 * w, slot, 2 + pass * 2 + (i + 8) % 2); }
            d.disc(0, 2, 2 * a + 10, 2 * b - 6, SIGNAL, 6); d.disc(0, 2, 2 * a + 6, 2 * b - 10, Fill, 7);
            for (int e : {-1, 1}) d.shape({{e * 5.f, v0 + 5}, {e * 26.f, v0 + 9}, {e * 22.f, v0 - 6}, {e * 5.f, v0 - 5}}, rim, 1); d.box(0, v0 - 1, 24, 9, Texture, 8);
            break;
        }
        case Gate::Fronds:          // Jungle: huge leaves
            d.each(10, -6, [&](float u, float v, float r, int i) {
                float l = i % 2 ? 40.f : 50.f, w = i % 2 ? 19.f : 24.f, q = r + (i % 2 ? 9 : -9); P n = d.at_(q, l / 2); int zo = i % 2 ? 2 : 5;
                d.gem(u + n.x, v + n.y, w, l, Fill, zo, q); d.gem(u + n.x, v + n.y, w - 3.6f, l - 7, i % 2 ? CapDark : CapTop, zo + 1, q);
                for (int k = 1; k < 4; k++) for (int e : {-1, 1}) { P m = d.at_(q, l * (.3f + k * .14f)), t = d.at_(q + e * 58, w * (.42f - k * .06f)); if (d.rich) d.bar(u + m.x, v + m.y, u + m.x + t.x, v + m.y + t.y, 1.3f, Fill, zo + 2); }
                d.rect(u + n.x, v + n.y, 1.8f, l - 8, Fill, zo + 2, q);
            });
            d.plate(2, Fill, CapDark, 8, 2); d.opening(10); d.each(4, 6, [&](float u, float v, float, int) { d.disc(u, v, 9, 9, Fill, 12); d.disc(u, v, 6, 6, Accent, 13); }, .5f);
            break;
        case Gate::Splash:          // Tide: water that swirls and sprays
            d.spin(9, R - 1, [&](float u, float v, float r, int i) {
                float l = i % 3 ? 17.f : 26.f; for (int pass : {0, 1}) { float t = pass * 1.7f; P e = d.at_(r + 62, l), n = d.at_(r, 9 - t), k = d.at_(r, -9 + t); d.disc(u, v, 19 - 2 * t, 19 - 2 * t, pass ? CapTop : rim, 2 + pass); d.face({u + n.x, v + n.y}, {u + k.x, v + k.y}, {u + e.x * (1 - pass * .16f), v + e.y * (1 - pass * .16f)}, pass ? CapTop : rim, 2 + pass); }
                P q = d.at_(r + 20, R + 21 + i % 2 * 7); d.disc(q.x, q.y, 6.f - i % 2 * 2, 6.f - i % 2 * 2, rim, 2);
            });
            d.ring(2 * R + 3, 1.8f, rim, CapDark, 4); d.ring(2 * R - 9, 2, CapTop, Fill, 6); d.arc(2 * R - 19, 30, 150, 2, SIGNAL, 8); d.arc(2 * R - 19, 210, 330, 2, SIGNAL, 8);
            break;
        case Gate::Chip: {          // Circuit: a chip, its wires lead away
            float w = a + 7, h = b + 4;
            for (int e : {-1, 1}) for (int i = -3; i <= 3; i++) {
                float v = i * h * .27f, l = 9.f + (i + 3 + (e > 0)) % 3 * 6; d.rect(e * (w + 4), v, 9, 4.6f, rim, 2); d.rect(e * (w + 8 + l / 2), v, l, 1.4f, i % 2 ? int(rim) : SIGNAL, 1); 
                if (i % 2 == 0) { d.disc(e * (w + 9 + l), v, 5.4f, 5.4f, rim, 2); d.disc(e * (w + 9 + l), v, 2.8f, 2.8f, Fill, 3); } else d.bar(e * (w + 8 + l), v, e * (w + 14 + l), v + (i > 0 ? 6 : -6), 1.4f, rim, 1);
            }
            d.box(0, 0, 2 * w, 2 * h, Fill, 4, 0, 1.6f); d.box(0, 0, 2 * w - 9, 2 * h - 9, Frame, 6, 0, 1); d.disc(-w + 9, h - 9, 5, 5, SIGNAL, 8);
            for (int e : {-1, 1}) for (int f : {-1, 1}) d.bar(e * a * .5f, f * h * .5f, e * (w - 6), f * h * .74f, 1.2f, rim, 8);
            break;
        }
        case Gate::Shuriken:        // Midnight: four blades
            d.spin(4, 0, [&](float, float, float r, int) {
                P o1 = d.at_(r + 8, R + 36), i1 = d.at_(r - 32, R * .92f), i2 = d.at_(r + 45, R * .62f);
                d.face({0, 0}, i1, o1, rim, 2); d.face({0, 0}, o1, i2, rim, 2); P o2 = d.at_(r + 7, R + 27), j1 = d.at_(r - 30, R * .83f), j2 = d.at_(r + 41, R * .58f); d.face({0, 0}, j1, o2, Fill, 3); d.face({0, 0}, o2, j2, Texture, 3);
            }, 45);
            d.shape({{0, R * .98f}, {R * .62f, 0}, {0, -R * .98f}, {-R * .62f, 0}}, Fill, 4, 1.8f); d.shape({{0, R * .82f}, {R * .5f, 0}, {0, -R * .82f}, {-R * .5f, 0}}, SIGNAL, 6); d.shape({{0, R * .76f}, {R * .46f, 0}, {0, -R * .76f}, {-R * .46f, 0}}, Fill, 7);
            break;
        case Gate::Halves: {        // Monochrome: black here, white there
            float x = a + 17, y = b + 22;
            for (int i = 0; i < 4; i++) { float k = 1 - i * .2f; bool on = i % 2 == 0; d.face({0, y * k}, {0, -y * k}, {-x * k, 0}, on ? rim : int(Fill), 2 + i); d.face({0, y * k}, {0, -y * k}, {x * k, 0}, on ? int(Fill) : rim, 2 + i); }
            d.bar(0, y, x, 0, 1.6f, rim, 7); d.bar(0, -y, x, 0, 1.6f, rim, 7); d.gem(-x - 9, 0, 9, 9, rim, 3); d.gem(x + 9, 0, 9, 9, Fill, 3);
            break;
        }
        case Gate::Geode: {         // Crystal Cave: a broken stone, crystals line the hollow
            static constexpr float LEN[] {15, 9, 18, 11, 16, 8, 14, 19, 10, 13}; std::vector<P> l;
            for (int i = 0; i < 10; i++) { P p = d.at_(i * 36.f + 9, 1); float q = 1 / std::hypot(p.x / (a + 3), p.y / b); l.push_back({p.x * (q + LEN[i]), p.y * (q + LEN[i])}); }
            d.shape(l, Texture, 2, 2); for (int i = 0; i < 10; i += 2) { P p = l[i], q = l[i + 1]; d.face({p.x * .5f, p.y * .5f}, p, q, Fill, 3); }
            d.plate(3, rim, CapDark, 5, 1.4f); d.opening(7);
            d.each(18, 2, [&](float u, float v, float r, int i) { d.fang(u, v, 7.5f, i % 3 ? 9.f + i % 2 * 4 : 17.f, r + 180 + (i % 2 ? 12 : -12), i % 3 ? int(CapTop) : SIGNAL, 9, 1); });
            break;
        }
        case Gate::Vent:            // Magma: slabs of rock that float on the glow
            d.put(1886, 0, 0, 0, R / 13, R / 12, Light, 1); d.disc(0, 0, 2 * a + 26, 2 * b + 26, CapDark, 2); d.disc(0, 0, 2 * a + 19, 2 * b + 19, CapTop, 3);
            if (plan.craft != Craft::None && plan.thrift > 3) d.each(9, 9, [&](float u, float v, float r, int i) { d.rect(u, v, i % 2 ? 24.f : 29.f, 17, Frame, 4, r); d.rect(u, v, i % 2 ? 20.f : 25.f, 13, i % 2 ? Fill : Texture, 5, r); });
            else d.each(9, 9, [&](float u, float v, float r, int i) { float w = i % 2 ? 12.f : 15.f; P n = d.at_(r + 90, 1), k = d.at_(r, 1); auto q = [&](float s, float t) { return P{u + n.x * s + k.x * t, v + n.y * s + k.y * t}; }; for (int pass : {0, 1}) { float t = pass * 1.8f; P c = q(0, 0); std::vector<P> l {q(-w + t, -7 + t), q(-w * .7f + t, 7 - t), q(w * .2f, 11 - t), q(w - t, 5 - t), q(w * .8f - t, -8 + t)}; for (int j = 0; j < 5; j++) d.face(c, l[j], l[(j + 1) % 5], pass ? (i % 2 ? Fill : Texture) : Frame, 4 + pass); } });
            for (int i = -2; i <= 2; i++) if (upright) { P p {i * 13.f, b + 15 - i * i * 4.f}; d.horn(p.x, p.y, 9, i % 2 ? 15.f : 23.f, i % 2 ? 4.f : -4.f, CapTop, 3); }
            d.opening(7);
            break;
        case Gate::Pylon: {         // Ancient Temple: steps lead up to it and hang down from above
            for (int i = 0; i < 5; i++) for (int e : {-1, 1}) d.box(e * (a + 14.f - i * 1.8f), -b + 2 + i * (2 * b - 4) / 4.6f, 24.f - i * 3.6f, (2 * b - 4) / 4.6f + 1.3f, i % 2 ? Texture : Fill, 3);
            d.rect(0, -2, 2 * a + 6, 2 * b + 8, Fill, 1); d.put(1011, 0, -b * .3f, 0, 2 * a / 30, b * 1.4f / 30, SIGNAL, 2);
            for (int i = 0; i < 3; i++) d.box(0, b + 5 + i * 8, 2 * a + 40 - i * 22, 9.3f, i % 2 ? Texture : Fill, 5);
            for (int i = 0; i < 2; i++) d.box(0, -b - 5 - i * 7, 2 * a + 62 + i * 16, 8.3f, i ? Texture : Fill, 5);
            d.disc(0, b + 13, 19, 19, rim, 8); d.disc(0, b + 13, 15, 15, Fill, 9); d.disc(0, b + 13, 9, 9, SIGNAL, 10); for (int e : {-1, 1}) { d.rect(e * 24.f, b + 5, 8, 2.4f, Accent, 7); d.rect(e * 38.f, -b - 5, 12, 2, Accent, 7); }
            break;
        }
        case Gate::Corona:          // Eclipse: the edge of a dark sun
            d.put(1886, 0, 0, 0, R / 9.5f, R / 9.5f, Light, 0);
            d.spin(28, R - 4, [&](float u, float v, float r, int i) { static constexpr float LEN[] {13, 8, 19, 9, 30, 10, 15}; d.tri(u, v, 9, LEN[i % 7] + 4, r, i % 7 == 4 ? int(Accent) : rim, 2); });
            d.circle(2 * R + 4, rim, 3); d.disc(4, 4, 2 * R - 4, 2 * R - 4, Accent, 4); d.disc(2, 2, 2 * R - 4, 2 * R - 4, Frame, 5); d.disc(R * .7f, R * .7f, 9, 9, Edge, 6); d.gem(R * .7f, R * .7f, 6, 40, rim, 6, 45); d.gem(R * .7f, R * .7f, 6, 40, rim, 6, 135);
            break;
        case Gate::Sign: {          // Night City: a sign with bulbs all around
            float w = a + 11, h = b + 8; d.box(0, 0, 2 * w, 2 * h, Fill, 3, 0, 1.6f); d.box(0, 0, 2 * w - 17, 2 * h - 17, Frame, 7, 0, 1.4f);
            int nv = int(h / 5.5f), nu = int(w / 5.5f), k = 0; auto bulb = [&](float u, float v) { d.disc(u, v, 4.6f, 4.6f, k++ % 2 ? int(Accent) : SIGNAL, 5); };
            for (int e : {-1, 1}) { for (int i = 0; i <= nv; i++) bulb(e * (w - 4.6f), e * (h - 4.6f) * (1 - 2.f * i / nv)); for (int i = 1; i < nu; i++) bulb(-e * (w - 4.6f) * (1 - 2.f * i / nu), -e * (h - 4.6f)); }
            for (int e : {-1, 1}) { d.rect(e * w * .6f, -h - 7, 5, 14, rim, 1); d.rect(e * w * .6f, -h - 7, 2.6f, 14, Fill, 2); }
            d.shape({{-20, h + 5}, {8, h + 5}, {8, h + 1}, {24, h + 10.5f}, {8, h + 20}, {8, h + 16}, {-20, h + 16}}, Fill, 1); for (int i = 0; i < 3; i++) d.put(460, -10.f + i * 9, h + 10.5f, 0, .13f, .13f, i == 1 ? SIGNAL : int(Accent), 4);
            { P l[] {{-20, h + 5}, {8, h + 5}, {8, h + 1}, {24, h + 10.5f}, {8, h + 20}, {8, h + 16}, {-20, h + 16}}; for (int i = 0; i < 7; i++) { P p = l[i], q = l[(i + 1) % 7]; d.face({0, h + 10.5f}, p, q, Fill, 2); d.bar(p.x, p.y, q.x, q.y, 1.6f, rim, 3); } }
            break;
        }
        case Gate::Draft: {         // Blueprint: a drawing with its measures
            d.arc(2 * R + 4, 0, 360, 1.8f, rim, 3); for (int i = 0; i < 12; i++) d.arc(2 * R + 24, i * 30.f, i * 30.f + 18, 1.1f, rim, 2); d.arc(2 * R - 16, 0, 360, 1, rim, 3);
            for (int e : {-1, 1}) { for (float q = R - 8; q < R + 30; q += 12) { d.rect(e * (q + 3), 0, 7, 1.1f, rim, 2); d.rect(0, e * (q + 3), 1.1f, 7, rim, 2); } for (int f : {-1, 1}) { float u = e * (R + 10), v = f * (R + 10); d.rect(u - e * 5, v, 12, 2, rim, 3); d.rect(u, v - f * 5, 2, 12, rim, 3); } }
            d.rect(R + 26, 0, 1.2f, 2 * R + 4, Accent, 3); for (int e : {-1, 1}) { d.rect(R + 22, e * (R + 2), 14, 1.2f, Accent, 3); d.tri(R + 26, e * (R - 6), 6, 8, e > 0 ? 0.f : 180.f, Accent, 4); }
            P c = d.at_(45, R + 2); d.bar(0, 0, c.x, c.y, 1.1f, Accent, 3); d.disc(c.x, c.y, 5, 5, Accent, 4);
            break;
        }
        case Gate::Nested:          // Core: triangles inside of each other, every one turned a bit further
            for (int i = 0; i < 5; i++) { float q = (R + 26) * (1 - i * .15f), w = i * 10.f; d.shape({d.at_(w, q), d.at_(w + 120, q), d.at_(w + 240, q)}, i % 2 ? Texture : Fill, 1 + i * 2, i == 2 ? 2.6f : 1.8f); }
            d.spin(3, R + 26, [&](float u, float v, float, int) { d.disc(u, v, 9, 9, rim, 12); d.disc(u, v, 5.6f, 5.6f, Accent, 13); });
            break;
        case Gate::Facets: {        // Low Poly: cut like a gem
            static constexpr int COLOR[] {Edge, Far, Texture, Near, Fill, Texture, Near, Far}; std::vector<P> o1, i1; for (int i = 0; i < 8; i++) { o1.push_back(d.at_(i * 45.f + 22.5f, R + 16)); i1.push_back(d.at_(i * 45.f, R * .84f)); }
            for (int i = 0; i < 8; i++) { int j = (i + 1) % 8; d.face(i1[i], o1[i], i1[j], COLOR[i], 2); d.face(o1[i], i1[j], o1[j], COLOR[(i + 3) % 8], 2); d.face({0, 0}, i1[i], i1[j], i % 2 ? Fill : Texture, 3); }
            d.spin(8, R * .56f, [&](float u, float v, float r, int i) { if (i % 2) d.gem(u, v, 6, 16, SIGNAL, 5, r); });
            break;
        }
        case Gate::Moon: {          // Moonlit: a crescent holds it, stars hang down
            d.put(1886, 0, 0, 0, R / 12, R / 12, Light, 0); std::vector<P> l;
            auto lune = [&](float g, int slot, int zo) { constexpr int N = 14; P lo {}, li {}; for (int i = 0; i <= N; i++) { float q = 180 + 18 + g * .8f + (360 - 36 - g * 1.6f) * i / N - 90, k = std::sin(3.14159265f * i / N); P p = d.at_(q - 90 + 0, R + 9 - g), e {p.x * (1 - .34f * k) + 0 , p.y * (1 - .34f * k)}; if (g > 0) { P n = d.at_(q - 90, 1); e.x += n.x * g * k; e.y += n.y * g * k; } if (i) { d.face(lo, li, p, slot, zo); d.face(li, p, e, slot, zo); d.bar(li.x, li.y, p.x, p.y, 1.2f, slot, zo); d.bar(lo.x, lo.y, li.x, li.y, 1.2f, slot, zo); } lo = p; li = e; } };
            d.circle(2 * R - 6, Fill, 1); d.arc(2 * R - 6, 0, 360, 1.4f, rim, 2); lune(0, rim, 3); lune(2.2f, Texture, 5);
            for (auto [u, v, z] : {std::array{-R * .92f, R * .98f, 13.f}, {R * 1.02f, R * .86f, 17.f}, {R * 1.12f, -R * .7f, 11.f}, {-R * 1.05f, -R * .85f, 9.f}}) { d.gem(u, v, z * .4f, z * 1.5f, rim, 4); d.gem(u, v, z * 1.5f, z * .4f, rim, 4); d.gem(u, v, z * .4f, z * .4f, SIGNAL, 5, 45); }
            break;
        }
        case Gate::Roses: {         // Rose Garden: two stems cross, big blossoms on them
            for (int e : {-1, 1}) { P last {}; for (int i = 0; i <= 22; i++) { float q = i / 22.f * 6.2831853f; P n = {std::sin(q) * a, std::cos(q) * b}; float l = std::hypot(n.x, n.y), g = 1 + (3 + e * 4.5f * std::sin(q * 5)) / l; P p {n.x * g, n.y * g}; if (i) d.bar(last.x, last.y, p.x, p.y, 3, e > 0 ? CapTop : CapDark, 4); last = p; } }
            d.disc(0, 0, 2 * a, 2 * b, Fill, 1); d.disc(0, 0, 2 * a - 6, 2 * b - 6, SIGNAL, 2); d.disc(0, 0, 2 * a - 11, 2 * b - 11, Fill, 3);
            d.each(14, 5, [&](float u, float v, float r, int i) { if (i % 2) d.tri(u, v, 5, 9, r + 24, CapTop, 3); else { P n = d.at_(r + 40, 8); d.gem(u + n.x, v + n.y, 9, 17, CapDark, 3, r + 40); } });
            for (auto [u, v, z] : {std::array{-a * .82f, -b * .72f, 27.f}, {a * .95f, b * .66f, 23.f}, {-a * .7f, b * .92f, 16.f}, {a * .8f, -b * .92f, 15.f}}) {
                for (int i = 0; i < 6; i++) { P p = d.at_(i * 60.f + 10, z * .33f); d.disc(u + p.x, v + p.y, z * .62f, z * .62f, rim, 7); d.disc(u + p.x, v + p.y, z * .62f - 2.4f, z * .62f - 2.4f, Accent, 8); }
                d.disc(u, v, z * .64f, z * .64f, rim, 9); d.disc(u, v, z * .54f, z * .54f, Accent, 10); d.disc(u + z * .05f, v - z * .04f, z * .34f, z * .34f, rim, 11); d.disc(u + z * .05f, v - z * .04f, z * .24f, z * .24f, Accent, 12);
            }
            break;
        }
        case Gate::Bolts:           // Storm: lightning strikes out of it, clouds above and below
            d.spin(4, 0, [&](float, float, float r, int) {
                float n = R + 34; P p[] {d.at_(r, R * .7f), d.at_(r + 9, R * .98f), d.at_(r - 5, R + 6), d.at_(r + 7, R + 18), d.at_(r, n)}; for (int i = 0; i < 4; i++) { float w = 6.5f - i * 1.2f; d.bar(p[i].x, p[i].y, p[i + 1].x, p[i + 1].y, w, rim, 2); d.disc(p[i + 1].x, p[i + 1].y, w, w, rim, 2); d.bar(p[i].x, p[i].y, p[i + 1].x, p[i + 1].y, w * .42f, Accent, 3); }
            }, 45);
            d.ring(2 * R - 2, 1.8f, rim, Fill, 4); d.arc(2 * R - 14, 15, 165, 2, SIGNAL, 6); d.arc(2 * R - 14, 195, 345, 2, SIGNAL, 6);
            for (int e : {-1, 1}) for (int pass : {0, 1}) for (int i = -2; i <= 2; i++) { float z = 21.f - i * i * 2.6f - pass * 3.2f; d.disc(i * 11.f, e * (R - 1 + (i % 2 ? 0 : 4)), z, z * .86f, pass ? int(Texture) : rim, 7 + pass); }
            break;
        case Gate::Sun: {           // Retro Wave: the striped sun, lines run towards it
            d.put(1886, 0, 0, 0, R / 11, R / 11, Light, 0); d.circle(2 * R + 24, Accent, 1); d.disc(0, -4, 2 * R + 16, 2 * R + 16, Glow, 2);
            float z = R + 12; for (int i = 0; i < 6; i++) { float v = z * (.22f - i * .23f), h = 2 + i * 1.5f; d.rect(0, v, 2 * std::sqrt(std::max(0.f, z * z - v * v)) + 4, h, Frame, 4); }
            d.disc(0, 0, 2 * a + 6, 2 * b - 4, rim, 5); d.disc(0, 0, 2 * a + 2, 2 * b - 8, Fill, 6);
            for (int e : {-1, 1}) for (int i = 0; i < 3; i++) d.rect(e * (z + 13.f + i * 3), -10.f - i * 11, 22, 1.6f, rim, 3);
            break;
        }
        case Gate::Canyon: {        // Desert: an arch that the wind has left
            static constexpr float W[] {25, 18, 21, 15, 19}; float h = (2 * b + 2) / 5;
            for (int e : {-1, 1}) for (int i = 0; i < 5; i++) { float w = W[(i + (e > 0) * 2) % 5] + (i == 0 ? 7 : 0); d.box(e * (a + w / 2 - 1), -b + h * (i + .5f), w, h + 1.3f, i % 2 ? Texture : Fill, 3); d.rect(e * (a + w * .5f), -b + h * (i + .75f), w * .5f, 1.2f, Shade, 5); }
            d.box(-3, b + 7, 2 * a + 40, 14, Fill, 5); d.box(5, b + 18, 2 * a + 14, 10, Texture, 5); d.box(-14, b + 25, 21, 7, Fill, 5); d.rect(-10, b + 6, 30, 1.3f, Shade, 7);
            d.rect(0, 0, 2 * a + 4, 2 * b + 2, Fill, 1); d.put(1011, 0, -b * .3f, 0, 2 * a / 30, b * 1.4f / 30, SIGNAL, 2);
            for (int e : {-1, 1}) d.fang(e * a * .45f, b + 1, 9, e > 0 ? 15.f : 10.f, 180, Texture, 4);
            break;
        }
        case Gate::Tank: {          // Toxic Lab: a tube full of something, hoses go into it
            float w = a + 5, h = b - 5; d.rect(0, 0, 2 * w, 2 * h, rim, 2); d.rect(0, 0, 2 * w - 3.4f, 2 * h, Fill, 3); d.put(1011, 0, -h * .2f, 0, (2 * w - 7) / 30, h * 1.6f / 30, SIGNAL, 4);
            for (auto [u, v, z] : {std::array{-.6f, -.5f, 9.f}, {-.72f, .05f, 6.f}, {.7f, .4f, 7.f}, {-.5f, .55f, 5.f}, {.76f, -.2f, 5.f}, {.62f, -.75f, 8.f}}) { d.disc(u * w, v * h, z, z, rim, 5); d.disc(u * w, v * h, z - 2, z - 2, Fill, 6); }
            for (int e : {-1, 1}) {
                d.box(0, e * (h + 5), 2 * w + 12, 12, Texture, 6); d.box(0, e * (h + 14), 2 * w - 8, 8, Fill, 6); d.rect(0, e * (h + 5), 2 * w, 1.8f, rim, 8); for (int k : {-1, 0, 1}) d.disc(k * w * .7f, e * (h + 5), 4, 4, k ? int(rim) : SIGNAL, 9);
                P last {e * 15.f, e * (h + 16)}; for (int i = 1; i <= 7; i++) { float q = i / 7.f; P p {e * (15 + 34 * std::sin(q * 2.2f)), e * (h + 16 + 11 * std::sin(q * 3.14159265f) - q * q * 52)}; d.bar(last.x, last.y, p.x, p.y, 6.4f, rim, 1); d.disc(p.x, p.y, 6.4f, 6.4f, rim, 1); d.bar(last.x, last.y, p.x, p.y, 3.4f, Texture, 2); d.disc(p.x, p.y, 3.4f, 3.4f, Texture, 2); last = p; }
            }
            break;
        }
        case Gate::Tunnel:          // Evolution: the first of a row of frames that goes on in real depth
            d.rect(0, 0, 40, 2 * b + 14, rim, 6); d.rect(0, 0, 35, 2 * b + 9, Main, 7); d.rect(0, 0, 32, 2 * b + 6, Fill, 8);
            d.put(1011, 0, -b * .4f, 0, 32 / 30.f, (b * 1.2f + 3) / 30, SIGNAL, 9);
            for (int e : {-1, 1}) for (int f : {-1, 1}) { d.rect(e * 19.f, f * (b + 6), 6, 6, SIGNAL, 10); d.rect(e * 19.f, f * (b + 6), 3, 3, Fill, 11); }
            break;
        case Gate::Tentacles:       // Abyss: arms that hold it
            d.each(8, 0, [&](float u, float v, float r, int i) {
                float dir = i % 2 ? 1.f : -1.f, q = r; P p {u, v}; if (plan.craft != Craft::None && plan.thrift > 1 && i % 2) return; for (int k = 0; k < 9; k++) { float z = 15 - k * 1.45f; d.disc(p.x, p.y, z, z, rim, 2); d.disc(p.x, p.y, z - 3, z - 3, Fill, 3); if (k % 2 == 1) { P n = d.at_(q + dir * 90, z * .22f); d.disc(p.x + n.x, p.y + n.y, z * .3f, z * .3f, Accent, 4); } P s = d.at_(q, z * .46f); p = {p.x + s.x, p.y + s.y}; q += dir * (4 + k * 6.5f); }
            }, .5f);
            d.plate(6, rim, Fill, 5, 1.8f); d.each(16, 3.4f, [&](float u, float v, float, int i) { d.disc(u, v, i % 2 ? 3.f : 4.6f, i % 2 ? 3.f : 4.6f, i % 4 ? int(Accent) : SIGNAL, 7); }); d.plate(0, rim, Fill, 8, 1.3f); d.opening(10);
            break;
        // ---- ----
        case Gate::Machine:         // a gear wheel with pistons that hold it
            d.each(18, 4, [&](float u, float v, float r, int) { d.box(u, v, 7.5f, 9, Fill, 2, r); });
            d.plate(5, rim, Fill, 4); d.plate(1.6f, rim, Fill, 6, 1.2f); d.opening(8);
            d.each(12, 3.2f, [&](float u, float v, float, int i) { d.disc(u, v, 2.2f, 2.2f, i % 3 ? int(Shade) : SIGNAL, 7); });
            for (int e : {-1, 1}) {
                d.rect(0, e * (b + 11), 10, 10, rim, 2); d.rect(0, e * (b + 11), 7, 10, Fill, 3); d.rect(0, e * (b + 9), 13, 2, rim, 4); d.rect(0, e * (b + 13), 13, 2, rim, 4);
                d.box(0, e * (b + 19), 34, 9, Fill, 5); for (int k : {-1, 0, 1}) d.disc(k * 11.f, e * (b + 19), 3, 3, k ? int(rim) : SIGNAL, 7);
            }
            break;
        case Gate::Arch: {          // a gateway of stone, light falls through it
            float w = a + 5, top = b * .3f, foot = -b - 6, rise = b + 9 - top;
            d.disc(0, top, 2 * w, 2 * rise, rim, 2); d.disc(0, top, 2 * w - 3, 2 * rise - 3, Fill, 3);
            d.rect(0, (top + foot) / 2, 2 * w - 3, top - foot, Fill, 4);
            d.put(1011, 0, foot + (top - foot) * .6f, 0, (2 * w - 12) / 30, (top - foot) * 1.2f / 30, SIGNAL, 5);
            for (int i = 0; i < 9; i++) {
                float q = (-90 + i * 22.5f) / 57.29578f, u = std::sin(q) * w, v = top + std::cos(q) * rise, r = std::atan2(std::sin(q) / w, std::cos(q) / rise) * 57.29578f;
                if (i != 4) d.box(u, v, 15.5f, 11, i % 2 ? Texture : Fill, 6, r);
            }
            for (int e : {-1, 1}) {
                float h = top - 5 - foot; int n = 4;
                for (int i = 0; i < n; i++) d.box(e * w, foot + h * (i + .5f) / n, i % 2 ? 11.f : 13.f, h / n + 1.2f, (i + (e > 0)) % 2 ? Texture : Fill, 6);
                d.box(e * w, top - 3, 18, 6, Fill, 8); d.box(e * w, foot + 2, 19, 6, Fill, 8);
            }
            d.box(0, top + rise + 1, 15, 18, Fill, 9); d.gem(0, top + rise + 1, 8, 11, SIGNAL, 11);
            d.box(0, foot - 3, 2 * w + 26, 6, Fill, 9); d.box(0, foot - 8, 2 * w + 38, 6, Fill, 9);
            break;
        }
        case Gate::Crystal: {       // crystals grow outwards all around
            static constexpr float LEN[] {30, 13, 21, 11, 17, 12, 19};
            d.each(14, -3, [&](float u, float v, float r, int i) {
                float l = LEN[i % 7] + (i % 7 == 0 ? 0 : 3), w = 8 + l * .16f, bend = i % 2 ? 9.f : -7.f; int zo = i % 2 ? 2 : 5;
                d.fang(u, v, w, l + 5, r + bend, Fill, zo, 1.2f);
                float s = std::sin((r + bend) / 57.29578f), c = std::cos((r + bend) / 57.29578f);
                d.tri(u + s * 3 - c * w * .12f, v + c * 3 + s * w * .12f, w * .3f, l * .72f, r + bend, i % 7 == 0 ? SIGNAL : int(Shade), zo + 2);
            });
            d.plate(1, rim, Fill, 8, 1.4f); d.opening(10);
            break;
        }
        case Gate::Wreath: {        // two branches with leaves and blossoms
            d.disc(0, 0, 2 * a, 2 * b, Fill, 2); d.put(1011, 0, -b * .15f, 0, a * 1.3f / 30, b * 1.4f / 30, SIGNAL, 3);
            d.each(26, 1.5f, [&](float u, float v, float r, int i) {
                float wave = std::sin(i * 1.45f) * 2.4f; float s = std::sin(r / 57.29578f), c = std::cos(r / 57.29578f);
                d.rect(u + s * wave, v + c * wave, 11, 4.2f, CapDark, 5, r + (i % 2 ? 9.f : -9.f));
                d.rect(u - s * wave, v - c * wave, 11, 2.4f, CapTop, 6, r + (i % 2 ? -11.f : 11.f));
                if (!d.rich && i % 2) return;
                float t = i % 2 ? 38.f : -38.f, x = u + s * 8, y = v + c * 8;
                d.gem(x, y, 7.5f, 16, i % 3 ? int(CapDark) : int(rim), 4, r + t); d.gem(x + s, y + c, 4.6f, 11, CapTop, 5, r + t);
            });
            d.each(5, 3, [&](float u, float v, float r, int) {
                for (int k = 0; k < 5; k++) { float q = (r + k * 72) / 57.29578f; d.disc(u + std::sin(q) * 4.4f, v + std::cos(q) * 4.4f, 6, 6, Accent, 8); }
                d.disc(u, v, 5, 5, Fill, 9); d.disc(u, v, 3, 3, SIGNAL, 10);
            }, .5f);
            break;
        }
        case Gate::Rune:            // a magic circle
            d.each(4, 11, [&](float u, float v, float r, int) { d.fang(u, v, 11, 13, r, Fill, 2); d.tri(u, v, 4, 7, r, SIGNAL, 4); });
            d.plate(13, rim, Fill, 4, 1.2f); d.plate(9, SIGNAL, Fill, 6, 1); 
            d.each(28, 11, [&](float u, float v, float r, int i) { if (i % 7) d.rect(u, v, 1.1f, 2.6f, Shade, 8, r); });
            // Zigzag of a star between the rings.
            d.each(12, 5.4f, [&](float u, float v, float r, int i) { if (i % 2) d.gem(u, v, 5, 6.5f, rim, 8, r); else d.tri(u, v, 5.5f, 5, r + 180, SIGNAL, 8); });
            d.plate(1.6f, rim, Fill, 9, 1.3f); d.opening(11);
            d.each(4, 11, [&](float u, float v, float r, int) { d.gem(u, v, 10, 12, rim, 12, r); d.gem(u, v, 6.5f, 8, Fill, 13, r); d.gem(u, v, 3.4f, 4.5f, SIGNAL, 14, r); });
            break;
        case Gate::Bracket:         // two clamps that do not touch, a display next to them
        case Gate::Neon: {          // tubes, one inside the other
            // An angular ring: half of its corners, the rest is mirrored.
            auto ring = [&](float grow, float w, int slot, int zo, float gap) {
                float x = a + grow, y = b + grow, k = x * .5f, j = y * .58f;
                for (int e : {-1, 1}) {
                    d.bar(-k - w * .2f, e * y, k + w * .2f, e * y, w, slot, zo);
                    for (int f : {-1, 1}) { d.bar(f * k, e * y, f * x, e * j, w, slot, zo); d.bar(f * x, e * (j + w * .2f), f * x, e * j * gap, w, slot, zo); }
                }
            };
            if (gate == Gate::Neon) {
                d.disc(0, 0, 2 * a, 2 * b, Fill, 2);
                ring(2, 3.2f, rim, 4, 0); ring(7.5f, 1.8f, SIGNAL, 3, 0); if (d.rich) ring(13, 1, rim, 2, .35f);
                for (int e : {-1, 1}) { d.rect(0, e * (b + 2), a * .5f, 5.4f, SIGNAL, 5); d.rect(0, e * (b + 19), a * .7f, 1.6f, rim, 3); d.rect(0, e * (b + 22.5f), a * .34f, 1.6f, SIGNAL, 3); }
                break;
            }
            ring(5, 9, rim, 2, .52f); ring(5, 6, Fill, 3, .54f); ring(3.6f, 1.6f, SIGNAL, 4, .6f);
            for (int e : {-1, 1}) {
                d.box(0, e * (b + 7), 19, 9, Fill, 5); d.rect(0, e * (b + 7), 10, 2, SIGNAL, 7);
                for (int f : {-1, 1}) { d.box(f * (a + 5), e * b * .28f, 11, 6, Fill, 5); d.rect(f * (a + 5), e * b * .2f, 3, 3, SIGNAL, 5); }
            }
            if (d.rich) for (int i = 0; i < 5; i++) { static constexpr float LEN[] {13, 8, 15, 6, 10}; d.rect(-a - 17 - LEN[i] / 2, 12 - i * 6.f, LEN[i], 1.8f, i % 2 ? int(rim) : SIGNAL, 4); }
            break;
        }
        case Gate::Maw:             // teeth in a throat, thorns around it
            d.each(16, 3, [&](float u, float v, float r, int i) { bool big = i % 2 == 0; d.fang(u, v, big ? 11.f : 8.f, big ? 21.f : 12.f, r + (i < 8 ? 14 : -14), Fill, 2); });
            d.plate(5, rim, Fill, 4); d.disc(0, 0, 2 * a + 2, 2 * b + 2, rim, 6); d.opening(7);
            d.each(16, 1, [&](float u, float v, float r, int i) { d.fang(u, v, 6.5f, i % 2 ? 7.f : 11.f, r + 180, Fill, 9, 1); }, .5f);
            d.each(8, 3.2f, [&](float u, float v, float, int) { d.disc(u, v, 2, 2, SIGNAL, 9); });
            break;
        case Gate::Blocks: {        // a frame of cubes
            constexpr float K = 11; int n = int((2 * b + 22) / K / 2 + .5f);
            d.rect(0, 0, 5 * K, 2 * n * K, Fill, 2); 
            for (int i = 0; i < 9; i++) d.rect((i * 7 % 5 - 2) * K * .8f, (i * 5 % 9 - 4) * K * .95f, K * .5f, K * .5f, SIGNAL, 3);
            auto cube = [&](float u, float v, int k) { d.box(u, v, K + .3f, K + .3f, k % 3 ? int(Fill) : int(Texture), 5, 0, 1); d.rect(u - K * .2f, v + K * .2f, K * .26f, K * .26f, k % 4 ? int(Shade) : SIGNAL, 7); };
            for (int e : {-1, 1}) { for (int i = -n; i < n; i++) cube(e * 3 * K, (i + .5f) * K, i + n + (e > 0)); for (int i = -2; i <= 2; i++) cube(i * K, e * (n - .5f) * K, i + 4 + (e > 0)); }
            break;
        }
        case Gate::Orbit: {         // rings around a dark star, planets on them
            d.plate(3, rim, Fill, 4, 1.4f); d.opening(6);
            for (int k : {-1, 1}) {
                float t = k * 24 / 57.29578f, s = std::sin(t), c = std::cos(t), x = a + 26, y = 15; constexpr int N = 30; Pen::P last {};
                for (int i = 0; i <= N; i++) {
                    float q = i * 6.2831853f / N, u = std::cos(q) * x, v = std::sin(q) * y; Pen::P p {u * c - v * s, u * s + v * c};
                    if (i) d.bar(last.x, last.y, p.x, p.y, 1.4f, k > 0 ? int(rim) : SIGNAL, i <= N / 2 ? 2 : 9);
                    last = p;
                }
                d.disc(k * x * c, k * x * s, 13, 13, rim, 10); d.disc(k * x * c, k * x * s, 10.4f, 10.4f, Fill, 11); d.disc(k * x * c - 1.6f, k * x * s + 1.6f, 4.6f, 4.6f, SIGNAL, 12);
            }
            if (d.rich) for (auto [u, v, z] : {std::array{-38.f, 46.f, 5.f}, {36.f, 52.f, 7.f}, {-42.f, -50.f, 7.f}, {40.f, -44.f, 4.f}, {-52.f, 20.f, 3.5f}}) { d.gem(u, v, z * .42f, z * 1.5f, rim, 3); d.gem(u, v, z * 1.5f, z * .42f, rim, 3); }
            break;
        }
        case Gate::Stripes:         // a sugar ring with cream
            d.plate(9, rim, CapTop, 3, 1.4f);
            d.each(22, 4.4f, [&](float u, float v, float r, int i) { if (i % 2) d.rect(u, v, 5, 7.4f, i % 4 == 1 ? int(Accent) : SIGNAL, 5, r + 24); });
            d.plate(.8f, rim, Fill, 6, 1.4f); d.opening(8);
            for (int e : {-1, 1}) { for (int k : {-1, 0, 1}) { d.disc(k * 9.f, e * (b + 5 + (k ? 0 : 3)), 15, 13, rim, 9); d.disc(k * 9.f, e * (b + 5 + (k ? 0 : 3)), 12.6f, 10.6f, CapTop, 10); } d.disc(0, e * (b + 14), 8, 8, rim, 11); d.disc(0, e * (b + 14), 5.6f, 5.6f, SIGNAL, 12); }
            break;
        case Gate::Cells:           // hexagons side by side
            if (d.rich) d.each(9, 17, [&](float u, float v, float, int i) { if (i % 3 == 0) return; d.put(405, u, v, 0, .36f, .36f, rim, 2); d.put(405, u, v, 0, .27f, .27f, i % 3 == 1 ? int(Fill) : int(Texture), 3); }, .5f);
            d.each(18, 4, [&](float u, float v, float, int i) { d.put(405, u, v, 0, .52f, .52f, rim, 4); d.put(405, u, v, 0, .42f, .42f, Fill, 5); d.put(405, u, v, 0, .24f, .24f, i % 3 ? int(Shade) : SIGNAL, 6); });
            d.plate(-2, rim, Fill, 7, 1.3f); d.disc(0, 0, 2 * a - 7, 2 * b - 7, SIGNAL, 9); d.disc(0, 0, 2 * a - 11, 2 * b - 11, Fill, 10);
            break;
        default:                    // Rays: a sun
            d.each(20, 4, [&](float u, float v, float r, int i) { bool big = i % 2 == 0; if (big) d.fang(u, v, 9, i % 4 ? 17.f : 25.f, r, Accent, 2, 1.1f); else d.gem(u + std::sin(r / 57.29578f) * 9, v + std::cos(r / 57.29578f) * 9, 3.6f, 11, rim, 2, r); });
            d.plate(6, rim, Fill, 5); d.each(20, 3.6f, [&](float u, float v, float r, int i) { d.gem(u, v, 4, 4, i % 2 ? SIGNAL : int(rim), 7, r); });
            d.plate(1.2f, rim, Fill, 8, 1.2f); d.opening(10);
    }
}

void drawPortal(Pen& pen, Plan const& plan, LayoutObject const& o, float up, float down) {
    float half = is(o.id, {10, 11, 2926}) ? 39 : 44;
    Around d {Local(pen, o.px, o.py, o.rot, o.scale), o.flipX ? -1 : 1, 27, half + 5, -4, plan.edge == 3 ? Shade : Edge, tint(hueOf(o.id)), plan.thrift < 2};
    d.put(1886, 0, 0, 0, 1.7f, 2.5f, SIGNAL, 0);
    drawGate(pen, plan, o, d, up, down);
}

void drawSpeed(Pen& pen, Plan const& plan, LayoutObject const& o) {
    // The same frame, smaller and round.
    Local at(pen, o.px, o.py, o.rot, o.scale * .72f);
    Around d {at, o.flipX ? -1 : 1, 40, 40, 0, plan.edge == 3 ? Shade : Edge, tint(hueOf(o.id)), plan.thrift < 1};
    d.put(1886, 0, 0, 0, 2.2f, 1.9f, SIGNAL, 0);
    drawGate(pen, plan, o, d, 0, 0);
}

void drawOrb(Pen& pen, Plan const& plan, LayoutObject const& o, float up, float down) {
    Local at(pen, o.px, o.py, 0, o.scale);
    auto light = tint(hueOf(o.id));
    int rim = plan.edge == 3 ? Shade : Edge;
    // Held by a chain or standing on a post, when there is something close by.
    float hold = up < 170 && up > 34 ? up : down < 130 && down > 34 ? -down : 0;
    if (hold > 0) for (float d = 24 * o.scale; d < hold; d += 13) pen.put(237, o.px, o.py + d + 6.5f, 0, .42f, .44f, Near, Near, -3, 9);
    if (hold < 0) {
        float from = 22 * o.scale, len = down - from;
        pen.rect(o.px, o.py - from - len / 2, 6, len, Near, -3, 9);
        pen.rect(o.px, o.py - from - len / 2, 2, len, Far, -3, 10);
        pen.rect(o.px, o.py - down + 3, 20, 6, Near, -3, 10);
        pen.rect(o.px, o.py - from - 3, 14, 4, Near, -3, 10);
    }
    at.put(1886, 0, 0, 0, 1.15f, 1.15f, SIGNAL, SIGNAL, -1, 1, light);
    Around d {Local(pen, o.px, o.py, 0, o.scale * .5f), 1, 41, 41, 0, rim, light, false};
    drawGate(pen, plan, o, d, 0, 0);
    at.put(497, 0, 0, 0, .8f, .8f, SIGNAL, SIGNAL, -1, 14, light); at.disc(36, Fill, -1, 15);
}

void drawPad(Pen& pen, Plan const& plan, LayoutObject const& o) {
    Local at(pen, o.px, o.py, o.rot + (o.flipY ? 180 : 0), o.scale);
    auto light = tint(hueOf(o.id));
    int rim = plan.edge == 3 ? Shade : Edge;
    at.put(1011, 0, 20, 0, .8f, 1.5f, SIGNAL, SIGNAL, -1, 2, light);
    at.put(1011, 0, 13, 0, .45f, 1, SIGNAL, SIGNAL, -1, 3, light);
    for (int d : {-1, 1}) { at.box(d * 16.5f, 1.5f, 6, 8, rim, Fill, 1, 5); at.put(53, d * 16.5f, 8, 0, .13f, .13f, SIGNAL, SIGNAL, 1, 6, light); }
    at.rect(0, -1.6f, 30, 2, rim, 1, 4);
}

} // namespace

void drawFixture(Pen& pen, Plan const& plan, LayoutObject const& o, float up, float down) {
    if (!plan.fixtures) { float g = std::clamp(std::max(o.w, o.h) / 38, .7f, 4.f); pen.add({1886, o.px, o.py, 0, g, g, Light, Light, -1, 3, ""}); }
    else if (is(o.id, {36, 84, 141, 1022, 1330, 1333, 1594, 1704, 1751, 3004})) drawOrb(pen, plan, o, up, down);
    else if (is(o.id, {35, 67, 140, 1332, 3005})) drawPad(pen, plan, o);
    else if (is(o.id, {200, 201, 202, 203, 1334})) drawSpeed(pen, plan, o);
    else if (is(o.id, {10, 11, 2926, 12, 13, 47, 111, 660, 745, 1331, 1933, 99, 101, 45, 46, 286, 287, 747, 749, 2064, 2902})) drawPortal(pen, plan, o, up, down);
    else { float g = std::clamp(std::max(o.w, o.h) / 38, .7f, 4.f); pen.add({1886, o.px, o.py, 0, g, g, Light, Light, -1, 3, ""}); }
}

} // namespace deco
