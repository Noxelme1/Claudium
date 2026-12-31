#pragma once
// Short forms to write a style down with.
#include "Deco.hpp"
#include <array>
#include <vector>

namespace deco {

inline RGB hex(unsigned v) { return {int(v >> 16 & 255), int(v >> 8 & 255), int(v & 255)}; }

// bg, ground, then the slots in order: fill, texture, edge, glow, shade, main, detail, accent, far, near, light
inline Palette pal(unsigned bg, unsigned g, std::array<unsigned, SLOT_COUNT> s) {
    Palette p; p.bg = hex(bg); p.ground = hex(g);
    for (int i = 0; i < SLOT_COUNT; i++) p.slots[i] = hex(s[i]);
    // Silhouettes: a very dark version of the ground, never plain black in bright themes.
    if (!s[Frame]) p.slots[Frame] = {p.ground.r * 3 / 10, p.ground.g * 3 / 10, p.ground.b * 3 / 10};
    auto mix = [](RGB a, RGB b, float t) { return RGB{int(a.r + (b.r - a.r) * t), int(a.g + (b.g - a.g) * t), int(a.b + (b.b - a.b) * t)}; };
    if (!s[CapTop]) p.slots[CapTop] = p.slots[Edge];
    if (!s[CapDark]) p.slots[CapDark] = mix(p.slots[CapTop], p.slots[Fill], .55f);
    if (!s[Haze]) p.slots[Haze] = mix(p.bg, p.slots[Light], .4f);
    return p;
}
inline Part P(char const* o, float x, float y, float s = 1, float rot = 0, Slot c = Main, Slot d = Detail) { return {o, x, y, rot, s, s, c, d}; }
inline Part R(char const* o, float x, float y, float sx, float sy, Slot c = Main, float rot = 0) { return {o, x, y, rot, sx, sy, c, Detail}; }
inline Module M(char const* n, Anchor a, float spacing, float jitter, std::vector<Part> parts, bool front = false) { return {n, a, spacing, jitter, front, std::move(parts)}; }

using enum Anchor;

inline void look(Plan& p, std::vector<Pattern> patterns, int edge, int spikes, Silhouette frame, std::vector<Backdrop> backdrop) {
    p.patterns = std::move(patterns); p.edge = edge; p.spikes = spikes; p.frame = frame; p.backdrop = std::move(backdrop);
}

// What lies on the blocks, and the colour the distance fades into. One row per section: top, underside, haze.
inline void mat(Plan& p, Cap cap, std::vector<std::array<unsigned, 3>> rows) {
    p.cap = cap;
    for (size_t i = 0; i < p.sections.size() && i < rows.size(); i++) {
        auto& c = p.sections[i].colors.slots;
        c[CapTop] = hex(rows[i][0]); c[CapDark] = hex(rows[i][1]); c[Haze] = hex(rows[i][2]);
    }
}

// Modelled on well-known levels: their colours, block designs and backgrounds, no copied parts.
Plan foundry(); Plan basilica(); Plan mainframe(); Plan nineCircles(); Plan bloodbath(); Plan sonicWave(); Plan tartarus(); Plan deadlocked(); Plan nightmare();
Plan windyLandscape(); Plan fingerdash();

} // namespace deco
