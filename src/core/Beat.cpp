#include "Deco.hpp"
#include <algorithm>
#include <cmath>

namespace deco {

// Tempo and first beat of a song. Looks for the grid of beats that the onsets (sudden rises in loudness) fit best.
Beat findBeat(std::vector<float> const& mono, float rate) {
    int hop = std::max(1, int(rate / 200));     // 5 ms steps
    size_t n = mono.size() / hop;
    if (n < 200 * 8) return {};
    std::vector<float> onset(n);
    float low = 0, k = 1 - std::exp(-2 * 3.14159265f * 160 / rate), before[2] {-20, -20};
    for (size_t i = 0; i < n; i++) {
        float energy[2] {1e-6f, 1e-6f};         // kick range and everything
        for (int j = 0; j < hop; j++) {
            float v = mono[i * hop + j];
            low += (v - low) * k;
            energy[0] += low * low;
            energy[1] += v * v;
        }
        for (int b = 0; b < 2; b++) {
            float l = std::log(energy[b] / hop + 1e-5f);
            onset[i] += std::max(0.f, l - before[b]) * (b ? .6f : 1.f);
            before[b] = i ? before[b] + (l - before[b]) * .5f : l;
        }
    }
    // Only what sticks out of the surrounding second counts.
    std::vector<float> flat(n);
    double sum = 0;
    for (size_t i = 0; i < n; i++) sum += onset[i];
    float mean = float(sum / n);
    for (size_t i = 0; i < n; i++) {
        float m = 0; int c = 0;
        for (size_t j = i > 100 ? i - 100 : 0; j < std::min(n, i + 100); j += 4) { m += onset[j]; c++; }
        flat[i] = std::max(0.f, onset[i] - std::max(m / c, mean * .3f));
    }
    // Similarity to itself after 1, 2 and 4 beats.
    float step = float(hop) / rate;
    auto same = [&](float lag) {
        size_t a = size_t(lag);
        float f = lag - a, r = 0;
        for (size_t i = 0; i + a + 1 < n; i++) r += flat[i] * (flat[i + a] * (1 - f) + flat[i + a + 1] * f);
        return r / float(n - a);
    };
    float base = same(0) + 1e-9f, best = 0, bpm = 0;
    auto score = [&](float b) {
        float lag = 60 / b / step;
        float d = std::log2(b / 140);           // songs in the game are rarely slower than 100 or faster than 200
        return (same(lag) + same(lag * 2) + same(lag * 4)) / (3 * base) * std::exp(-d * d * .9f);
    };
    for (float b = 75; b < 210; b += .5f) if (float s = score(b); s > best) { best = s; bpm = b; }

    // The exact tempo is the one whose grid still fits after a minute. The phase comes with it.
    float hit = 0, exact = bpm, offset = 0;
    auto at = [&](float i) { size_t a = size_t(i); return a + 1 < n ? std::max(flat[a], flat[a + 1]) : 0.f; };
    for (float b = bpm - .8f; b <= bpm + .8f; b += .02f) {
        float lag = 60 / b / step;
        for (float o = 0; o < lag; o += 1) {
            float s = 0; int c = 0;
            for (float i = o; i < n; i += lag) { s += at(i); c++; }
            if (s / c > hit) { hit = s / c; exact = b; offset = o * step; }
        }
    }
    if (std::abs(exact - std::round(exact)) < .09f) exact = std::round(exact);
    double all = 0;
    for (float v : flat) all += v;
    // How much louder the beats are than the average moment.
    return {exact, offset, hit / float(all / n + 1e-9)};
}

} // namespace deco
