#include "Picture.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>
#include <thread>

namespace deco {
namespace {

constexpr int TILE = 32, ROUNDS = 700, PARAMS = 10, MOST_SIDE = 1280, LEAST_SIDE = 400;
constexpr float RIM = .2f;                     // how much it matters that nothing sticks out
constexpr float COUNT[4] {1, 1, 1, 3};       // the edge of a transparent part is easy to see
enum Param { X, Y, AX, AY, BX, BY, R, G, B, O };

// How opaque the two sprites are, by the square of the distance from the middle (1 = rim). Measured in the game's own pictures.
struct Fade { std::array<float, 258> at {}, slope {}; };
std::array<Fade, 2> const& fades() {
    static auto const list = [] {
        constexpr float PLATE[17] {1, 1, 1, 1, 1, 1, 1, 1, .993f, .88f, .666f, .43f, .239f, .113f, .045f, .015f, 0};
        constexpr float BLOB[17] {1, .975f, .919f, .837f, .733f, .619f, .506f, .397f, .301f, .221f, .155f, .105f, .069f, .043f, .026f, .012f, 0};
        std::array<Fade, 2> out;
        for (int k = 0; k < 2; k++) {
            for (int i = 0; i < 257; i++) { float r = std::min(15.999f, std::sqrt(i / 256.f) * 16); int j = int(r); auto t = k ? PLATE : BLOB; out[k].at[i] = i == 256 ? 0 : t[j] + (t[j + 1] - t[j]) * (r - j); }
            for (int i = 0; i < 257; i++) out[k].slope[i] = (out[k].at[i + 1] - out[k].at[i]) * 256;
        }
        return out;
    }();
    return list;
}

struct Dot {
    std::array<float, PARAMS> p {}, mean {}, square {};
    float use = 0;                  // how much worse it would be without it
    int age = 0, frame = -1;
    Shape::Kind kind = Shape::Blob;
};

struct Layer { int w = 0, h = 0; std::vector<std::vector<float>> color; std::vector<float> weight; };     // color: one list per picture, premultiplied, 4 per pixel

template <class F> void parallel(int n, int threads, F const& f) {
    std::atomic<int> at = 0; std::vector<std::thread> list;
    auto work = [&](int id) { for (int i; (i = at++) < n;) f(i, id); };
    for (int i = 1; i < threads; i++) list.emplace_back(work, i);
    work(0);
    for (auto& t : list) t.join();
}

// Draws the dots and finds out which way every one of them has to change for the picture to get closer to the original.
struct Canvas {
    std::vector<Dot> dots;          // in drawing order
    std::vector<std::vector<float>> drawn;
    std::vector<std::array<float, PARAMS>> slope;
    int threads = std::clamp(int(std::thread::hardware_concurrency()), 1, 16);

    struct Ready { float x, y, iu, iv, ju, jv, ex, ey, ku, kv; };
    struct Part { int dot, x0, x1, y0, y1; size_t at; };
    struct Worker { std::vector<float> alpha, du, dv, under, slope; std::vector<Part> parts; };
    std::vector<Ready> ready; std::vector<Worker> workers; std::vector<std::vector<int>> bins;

    // zoom: pixels of the layer per pixel of the full size. goal: nullptr to draw only.
    void pass(int w, int h, int frames, float zoom, Layer const* goal) {
        int const tx = (w + TILE - 1) / TILE, ty = (h + TILE - 1) / TILE;
        ready.resize(dots.size()); bins.resize(size_t(tx) * ty * (frames + 1)); for (auto& b : bins) b.clear();
        for (size_t i = 0; i < dots.size(); i++) {
            auto& p = dots[i].p; auto& r = ready[i]; float ax = p[AX] * zoom, ay = p[AY] * zoom, bx = p[BX] * zoom, by = p[BY] * zoom, det = ax * by - ay * bx;
            if (std::abs(det) < 1e-6f) det = det < 0 ? -1e-6f : 1e-6f;
            r = {p[X] * zoom - .5f, p[Y] * zoom - .5f, by / det, -bx / det, -ay / det, ax / det, 0, 0, 0, 0};
            r.ku = 1 / std::hypot(r.iu, r.iv); r.kv = 1 / std::hypot(r.ju, r.jv);
            if (dots[i].kind == Shape::Square) { r.ex = std::abs(ax) + std::abs(bx) + 1; r.ey = std::abs(ay) + std::abs(by) + 1; } else { r.ex = std::hypot(ax, bx); r.ey = std::hypot(ay, by); }
            if (r.x + r.ex < 0 || r.y + r.ey < 0 || r.x - r.ex > w || r.y - r.ey > h) continue;
            int x0 = int(std::max(0.f, r.x - r.ex)) / TILE, x1 = std::min(tx - 1, int(r.x + r.ex) / TILE), y0 = int(std::max(0.f, r.y - r.ey)) / TILE, y1 = std::min(ty - 1, int(r.y + r.ey) / TILE);
            auto list = &bins[size_t(tx) * ty * (dots[i].frame + 1)];
            for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) list[y * tx + x].push_back(int(i));
        }
        drawn.resize(frames); for (auto& d : drawn) d.resize(size_t(w) * h * 4);
        workers.resize(threads); for (auto& k : workers) k.slope.assign(goal ? dots.size() * (PARAMS + 1) : 0, 0);
        parallel(tx * ty * frames, threads, [&](int job, int id) { this->tile(w, h, job / (tx * ty), job % (tx * ty) % tx, job % (tx * ty) / tx, tx, ty, goal, workers[id]); });
        if (!goal) return;
        slope.assign(dots.size(), {}); for (auto& d : dots) d.use = 0;
        for (auto& k : workers) for (size_t i = 0; i < dots.size(); i++) {
            for (int j = 0; j < PARAMS; j++) slope[i][j] += k.slope[i * (PARAMS + 1) + j] * (j < R ? zoom : 1);
            dots[i].use += k.slope[i * (PARAMS + 1) + PARAMS];
        }
    }

    void tile(int w, int h, int frame, int cx, int cy, int tx, int ty, Layer const* goal, Worker& k) {
        int const X0 = cx * TILE, Y0 = cy * TILE, X1 = std::min(w, X0 + TILE), Y1 = std::min(h, Y0 + TILE);
        float C[TILE * TILE * 4] {}; k.parts.clear(); size_t n = 0;
        auto draw = [&](int i) {
            auto& r = ready[i]; auto& d = dots[i]; float const o = d.p[O], c[4] {d.p[R], d.p[G], d.p[B], 1};
            int x0 = std::max(X0, int(std::ceil(r.x - r.ex))), x1 = std::min(X1 - 1, int(std::floor(r.x + r.ex))), y0 = std::max(Y0, int(std::ceil(r.y - r.ey))), y1 = std::min(Y1 - 1, int(std::floor(r.y + r.ey)));
            if (x0 > x1 || y0 > y1) return;
            int const W = x1 - x0 + 1; size_t need = n + size_t(W) * (y1 - y0 + 1);
            if (k.alpha.size() < need) { k.alpha.resize(need * 2); k.du.resize(need * 2); k.dv.resize(need * 2); k.under.resize(need * 8); }
            k.parts.push_back({i, x0, x1, y0, y1, n});
            for (int y = y0; y <= y1; y++) {
                float *al = &k.alpha[n], *du = &k.du[n], *dv = &k.dv[n], *un = &k.under[n * 4], dy = y - r.y, u0 = r.iu * (x0 - r.x) + r.iv * dy, v0 = r.ju * (x0 - r.x) + r.jv * dy; n += W;
                if (d.kind == Shape::Square) for (int x = 0; x < W; x++) {      // these do not move
                    al[x] = std::clamp((1 - std::abs(u0 + r.iu * x)) * r.ku + .5f, 0.f, 1.f) * std::clamp((1 - std::abs(v0 + r.ju * x)) * r.kv + .5f, 0.f, 1.f); du[x] = dv[x] = 0;
                } else { auto& l = fades()[d.kind]; for (int x = 0; x < W; x++) {
                    float u = u0 + r.iu * x, v = v0 + r.ju * x, t = u * u + v * v; if (!(t < 1)) { al[x] = du[x] = dv[x] = 0; continue; }
                    float f = t * 256; int j = int(f); al[x] = (l.at[j] + (l.at[j + 1] - l.at[j]) * (f - j)) * o; float s = 2 * l.slope[j] * o; du[x] = s * u; dv[x] = s * v;
                } }
                float* p = C + ((y - Y0) * TILE + x0 - X0) * 4;
                for (int x = 0; x < W; x++, p += 4) for (int j = 0; j < 4; j++) { un[x * 4 + j] = p[j]; p[j] += (c[j] - p[j]) * al[x]; }
            }
        };
        size_t const cell = size_t(cy) * tx + cx, all = size_t(tx) * ty;
        for (int i : bins[cell]) draw(i);
        for (int i : bins[all * (frame + 1) + cell]) draw(i);
        for (int y = Y0; y < Y1; y++) std::memcpy(&drawn[frame][(size_t(y) * w + X0) * 4], C + (y - Y0) * TILE * 4, (X1 - X0) * 4 * sizeof(float));
        if (!goal) return;
        // Backwards from the topmost one. through: how much of a dot is still visible under what lies on it.
        float error[TILE * TILE * 4] {}, weight[TILE * TILE] {}, through[TILE * TILE]; std::fill(through, through + TILE * TILE, 1.f);
        for (int y = Y0; y < Y1; y++) for (int x = X0; x < X1; x++) {
            size_t i = size_t(y) * w + x; int t = (y - Y0) * TILE + x - X0; weight[t] = goal->weight[i];
            for (int j = 0; j < 4; j++) error[t * 4 + j] = 2 * (C[t * 4 + j] - goal->color[frame][i * 4 + j]) * weight[t] * COUNT[j];
        }
        for (size_t z = k.parts.size(); z--;) {
            auto& e = k.parts[z]; auto& p = dots[e.dot].p; auto& r = ready[e.dot]; float const c[4] {p[R], p[G], p[B], 1}; float g[PARAMS + 1] {}; size_t at = e.at; int const W = e.x1 - e.x0 + 1;
            for (int y = e.y0; y <= e.y1; y++) {
                float dy = y - r.y, u0 = r.iu * (e.x0 - r.x) + r.iv * dy, v0 = r.ju * (e.x0 - r.x) + r.jv * dy; int t = (y - Y0) * TILE + e.x0 - X0;
                for (int x = 0; x < W; x++, t++, at++) {
                    float a = k.alpha[at]; if (a <= 0) continue;
                    float s = through[t], sa = s * a, *un = &k.under[at * 4], *E = error + t * 4, d = 0, without = 0;
                    for (int j = 0; j < 4; j++) { float q = c[j] - un[j], m = q * sa; d += E[j] * q; without += m * m * weight[t] * COUNT[j] - E[j] * m; }
                    d *= s; g[R] += E[0] * sa; g[G] += E[1] * sa; g[B] += E[2] * sa; g[O] += d * a; g[PARAMS] += without;
                    float u = u0 + r.iu * x, v = v0 + r.ju * x, gu = d * k.du[at], gv = d * k.dv[at], gx = -(r.iu * gu + r.ju * gv), gy = -(r.iv * gu + r.jv * gv);
                    g[X] += gx; g[Y] += gy; g[AX] += gx * u; g[AY] += gy * u; g[BX] += gx * v; g[BY] += gy * v; through[t] = s * (1 - a);
                }
            }
            g[O] /= std::max(1e-3f, p[O]);
            float* to = &k.slope[size_t(e.dot) * (PARAMS + 1)]; for (int j = 0; j <= PARAMS; j++) to[j] += g[j];
        }
    }
};

Layer half(Layer const& a) {
    Layer o {a.w / 2, a.h / 2, {}, {}}; o.weight.resize(size_t(o.w) * o.h);
    auto sum = [&](std::vector<float> const& from, int x, int y, int n, int j) { float s = 0; for (int b = 0; b < 2; b++) for (int c = 0; c < 2; c++) s += from[(size_t(y * 2 + b) * a.w + x * 2 + c) * n + j]; return s; };
    for (auto& c : a.color) { auto& q = o.color.emplace_back(size_t(o.w) * o.h * 4); for (int y = 0; y < o.h; y++) for (int x = 0; x < o.w; x++) for (int j = 0; j < 4; j++) q[(size_t(y) * o.w + x) * 4 + j] = sum(c, x, y, 4, j) / 4; }
    for (int y = 0; y < o.h; y++) for (int x = 0; x < o.w; x++) o.weight[size_t(y) * o.w + x] = sum(a.weight, x, y, 1, 0);     // four times as much, a pixel stands for four
    return o;
}

// Every pixel becomes the average of what it covers, parts of pixels included.
Picture resize(Picture const& p, int w, int h) {
    struct Share { int from; std::vector<float> part; };
    auto shares = [](int from, int to) {
        std::vector<Share> out(to); double const k = double(from) / to;
        for (int i = 0; i < to; i++) { double a = i * k, b = (i + 1) * k; out[i].from = std::min(from - 1, int(a)); for (int j = out[i].from; j < from && (j < b - 1e-6 || out[i].part.empty()); j++) out[i].part.push_back(float((std::min(b, j + 1.) - std::max(a, double(j))) / k)); }
        return out;
    };
    auto const across = shares(p.w, w), down = shares(p.h, h); std::vector<float> rows(size_t(w) * p.h * 4);
    for (int y = 0; y < p.h; y++) for (int x = 0; x < w; x++) {
        auto o = &rows[(size_t(y) * w + x) * 4]; auto& s = across[x];
        for (size_t i = 0; i < s.part.size(); i++) { auto q = &p.rgba[(size_t(y) * p.w + s.from + i) * 4]; float a = s.part[i] * q[3]; for (int c = 0; c < 3; c++) o[c] += q[c] * a; o[3] += a; }
    }
    Picture out {w, h, {}}; out.rgba.resize(size_t(w) * h * 4);
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
        float v[4] {}; auto& s = down[y]; for (size_t i = 0; i < s.part.size(); i++) for (int c = 0; c < 4; c++) v[c] += rows[((s.from + i) * w + x) * 4 + c] * s.part[i];
        auto o = &out.rgba[(size_t(y) * w + x) * 4]; for (int c = 0; c < 3; c++) o[c] = v[3] > .01f ? uint8_t(std::clamp(v[c] / v[3] + .5f, 0.f, 255.f)) : 0;
        o[3] = uint8_t(std::clamp(v[3] + .5f, 0.f, 255.f));
    }
    return out;
}

// Fits into the box without being stretched, the rest stays transparent.
Picture inside(Picture const& p, int w, int h) {
    float k = std::min(float(w) / p.w, float(h) / p.h); int a = std::clamp(int(std::lround(p.w * k)), 1, w), b = std::clamp(int(std::lround(p.h * k)), 1, h);
    if (w - a < 4) a = w; if (h - b < 4) b = h;
    auto s = resize(p, a, b); if (a == w && b == h) return s;
    Picture out {w, h, std::vector<uint8_t>(size_t(w) * h * 4)};
    for (int y = 0; y < b; y++) std::copy_n(&s.rgba[size_t(y) * a * 4], a * 4, &out.rgba[(size_t(y + (h - b) / 2) * w + (w - a) / 2) * 4]);
    return out;
}

// How much of what there is to see is the same in all pictures, 0..1.
float alike(std::span<Picture const> pictures) {
    if (pictures.size() < 2) return 1;
    constexpr int W = 64, H = 48; std::vector<double> mean(W * H * 4); double all = 0, same = 0; double const n = double(pictures.size());
    auto edges = [&](auto const& at) { double e = 0; for (int y = 1; y < H; y++) for (int x = 1; x < W; x++) for (int c = 0; c < 4; c++) { double v = at((y * W + x) * 4 + c); e += std::pow(v - at((y * W + x - 1) * 4 + c), 2) + std::pow(v - at(((y - 1) * W + x) * 4 + c), 2); } return e; };
    for (auto& p : pictures) { auto s = inside(p, W, H); for (size_t i = 0; i < mean.size(); i++) mean[i] += s.rgba[i] / n; all += edges([&](size_t i) { return double(s.rgba[i]); }) / n; }
    same = edges([&](size_t i) { return mean[i]; });
    return all > 0 ? float(std::clamp(same / all, 0., 1.)) : 1.f;
}

bool usable(Picture const& p) { return p.w > 1 && p.h > 1 && p.rgba.size() >= size_t(p.w) * p.h * 4; }

} // namespace

Picture shrink(Picture const& p, int side) {
    float k = std::min(1.f, float(side) / std::max({1, p.w, p.h})); return k < 1 ? resize(p, std::max(1, int(std::lround(p.w * k))), std::max(1, int(std::lround(p.h * k)))) : p;
}

Mosaic buildMosaic(std::span<Picture const> pictures, size_t maxObjects, std::vector<Focus> const& focus, std::function<bool(float)> const& progress) {
    if (pictures.empty() || !maxObjects || !std::all_of(pictures.begin(), pictures.end(), usable)) return {};
    int const frames = int(pictures.size()); auto& first = pictures[0]; int const side = std::max(first.w, first.h);
    // More objects can show finer things, so they get a finer picture to work with. What all pictures share counts for each of them.
    float const shared = alike(pictures), each = float(maxObjects) * (shared + (1 - shared) / frames), most = std::min(float(MOST_SIDE), MOST_SIDE * std::sqrt(4.f / frames));
    float const k = std::min(std::max(std::min(16.5f * std::sqrt(each), most), float(LEAST_SIDE)) / side, 8.f);
    int const iw = std::max(4, int(first.w * k + 2) & ~3), ih = std::max(4, int(first.h * k + 2) & ~3);
    // Around the picture is a rim that should stay empty, or else the dots would stick out. A little is fine, it looks better than an edge without detail.
    int const rim = std::max(4, std::max(iw, ih) / 40 & ~3), w = iw + rim * 2, h = ih + rim * 2; size_t const area = size_t(w) * h; float const px = std::max(w, h) / 900.f;
    std::array<Layer, 3> layers; auto& full = layers[2]; full = {w, h, {}, std::vector<float>(area, 1.f)};
    for (auto& p : pictures) {
        auto s = inside(p, iw, ih); auto& c = full.color.emplace_back(area * 4);
        for (int y = 0; y < ih; y++) for (int x = 0; x < iw; x++) { auto q = &s.rgba[(size_t(y) * iw + x) * 4]; auto o = &c[(size_t(y + rim) * w + x + rim) * 4]; float a = q[3] / 255.f; for (int j = 0; j < 3; j++) o[j] = q[j] / 255.f * a; o[3] = a; }
    }
    for (auto& f : focus) for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
        float r = std::max(.01f, f.size) * std::max(w, h), dx = (x - rim - f.x * iw) / r, dy = (y - rim - f.y * ih) / r; full.weight[size_t(y) * w + x] *= 1 + 9 * std::exp(-(dx * dx + dy * dy));
    }
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) if (x < rim || y < rim || x >= w - rim || y >= h - rim) full.weight[size_t(y) * w + x] = RIM;
    layers[1] = half(full); layers[0] = half(layers[1]);

    Canvas canvas; auto& dots = canvas.dots;
    std::mt19937 random(5); auto chance = [&] { return float(random() >> 8) / 16777216.f; };
    // New dots go where a list says that most is missing.
    struct Spots { std::vector<double> sum; double total = 0; void add(double v) { sum.push_back(total += v); } };
    auto add = [&](Layer const& l, Spots const& s, int frame, float size, std::vector<Dot>& to) {
        size_t i = std::min<size_t>(std::lower_bound(s.sum.begin(), s.sum.end(), chance() * s.total) - s.sum.begin(), s.sum.size() - 1); float zoom = float(l.w) / w;
        Dot d; d.frame = frame; d.kind = chance() < .5f ? Shape::Blob : Shape::Plate;
        float turn = chance() * 6.2832f, e = .6f + chance(), q = size * (d.kind == Shape::Blob ? 1.8f : 1.1f), a = q * e, b = q / e;
        d.p = {(i % l.w + chance()) / zoom, (i / l.w + chance()) / zoom, std::cos(turn) * a, std::sin(turn) * a, -std::sin(turn) * b, std::cos(turn) * b, 0, 0, 0, .8f};
        auto& from = l.color[frame < 0 ? size_t(chance() * frames) % frames : frame]; float alpha = std::max(.1f, from[i * 4 + 3]); for (int j = 0; j < 3; j++) d.p[R + j] = std::min(1.f, from[i * 4 + j] / alpha);
        to.push_back(d);
    };
    // The differences of all pictures consist of what they have in common and what is special about each.
    auto split = [&](Layer const& l, auto const& value, int n, std::vector<Spots>& out) {
        out.assign(frames > 1 ? frames + 1 : 1, {}); std::vector<float> v(size_t(frames) * n);
        for (auto& s : out) s.sum.reserve(size_t(l.w) * l.h);
        for (size_t i = 0; i < size_t(l.w) * l.h; i++) {
            double same = 0; std::array<float, 8> mean {};
            for (int f = 0; f < frames; f++) { value(f, i, &v[size_t(f) * n]); for (int j = 0; j < n; j++) mean[j] += v[size_t(f) * n + j] / frames; }
            for (int j = 0; j < n; j++) same += mean[j] * mean[j];
            out[0].add(same * frames * l.weight[i]); if (frames == 1) continue;
            for (int f = 0; f < frames; f++) { double e = 0; for (int j = 0; j < n; j++) { float d = v[size_t(f) * n + j] - mean[j]; e += d * d; } out[f + 1].add(e * l.weight[i]); }
        }
    };
    auto spread = [&](Layer const& l, std::vector<Spots> const& spots, size_t n, float size, std::vector<Dot>& to) {
        double total = 0; for (auto& s : spots) total += s.total; if (total <= 0) return;
        for (size_t i = 0; i < n; i++) { double r = chance() * total; size_t s = 0; while (s + 1 < spots.size() && (r -= spots[s].total) > 0) s++; if (spots[s].total > 0) add(l, spots[s], int(s) - 1, size, to); }
    };
    auto sort = [&] { std::stable_sort(dots.begin(), dots.end(), [](Dot const& a, Dot const& b) { return a.frame < b.frame; }); };

    std::vector<Spots> spots; std::vector<Dot> fresh;
    {
        auto& l = layers[0];
        auto edges = [&](int f, size_t i, float* v) {
            int x = int(i % l.w), y = int(i / l.w); auto at = [&](int a, int b) { return &l.color[f][(size_t(std::clamp(b, 0, l.h - 1)) * l.w + std::clamp(a, 0, l.w - 1)) * 4]; };
            auto a = at(x + 1, y), b = at(x - 1, y), c = at(x, y + 1), d = at(x, y - 1); for (int j = 0; j < 4; j++) { v[j] = a[j] - b[j]; v[j + 4] = c[j] - d[j]; }
        };
        split(l, edges, 8, spots);
        // One plain block behind everything, so that nothing shines through. Several would have visible edges. Pictures with transparent parts have none.
        Dot block; block.kind = Shape::Square; bool solid = true; double c[3] {}; size_t m = 0; int const r = rim / 4;
        for (auto& p : l.color) for (int y = r; y < l.h - r; y++) for (int x = r; x < l.w - r; x++, m++) { auto q = &p[(size_t(y) * l.w + x) * 4]; solid &= q[3] > .99f; for (int j = 0; j < 3; j++) c[j] += q[j]; }
        block.p = {w / 2.f, h / 2.f, iw / 2.f, 0, 0, ih / 2.f, float(c[0] / m), float(c[1] / m), float(c[2] / m), 1}; if (solid) fresh.push_back(block);
        // A little everywhere, not only at edges.
        for (auto& s : spots) { double mean = s.total / std::max<size_t>(1, s.sum.size()) * .3, t = 0; for (auto& v : s.sum) v += t += mean; if (!s.sum.empty()) s.total = s.sum.back(); }
        size_t n = std::max(maxObjects / 2, fresh.size()); spread(l, spots, n - fresh.size(), std::sqrt(float(area) * (1 + (1 - shared) * (frames - 1)) / std::max<size_t>(1, n)) * .7f, fresh);
        dots = std::move(fresh); sort();
    }

    bool stepped = false;
    for (int round = 0; round < ROUNDS; round++) {
        float const t = float(round) / ROUNDS; auto& l = layers[t < .3f ? 0 : t < .6f ? 1 : 2];
        if (!stepped && t > .84f) { stepped = true; for (auto& d : dots) d.p[O] = std::clamp(std::round(d.p[O] * OPACITIES), 1.f, float(OPACITIES)) / OPACITIES; }
        canvas.pass(l.w, l.h, frames, float(l.w) / w, &l);
        float const slower = t < .7f ? 1 : std::pow(.05f, (t - .7f) / .3f);
        for (size_t i = 0; i < dots.size(); i++) {
            auto& d = dots[i]; auto& p = d.p; d.age++; bool const still = d.kind == Shape::Square;
            float c1 = 1 - std::pow(.9f, float(d.age)), c2 = 1 - std::pow(.99f, float(d.age)), size = std::sqrt(std::clamp(std::sqrt(std::abs(p[AX] * p[BY] - p[AY] * p[BX])) / px, 1.f, 30.f) / 6);
            for (int j = still ? R : X; j < (still || stepped ? O : PARAMS); j++) {
                float g = canvas.slope[i][j]; d.mean[j] += (g - d.mean[j]) * .1f; d.square[j] += (g * g - d.square[j]) * .01f;
                p[j] -= (j < R ? .8f * px * size : j < O ? .012f : .02f) * slower * (d.mean[j] / c1) / (std::sqrt(d.square[j] / c2) + 1e-12f);
            }
            for (int j = R; j < O; j++) p[j] = std::clamp(p[j], 0.f, 1.f);
            p[O] = std::clamp(p[O], .05f, 1.f); if (still) continue;
            float least = d.kind == Shape::Blob ? 1.1f : .7f;
            for (int j : {AX, BX}) if (float q = std::hypot(p[j], p[j + 1]); q < least) { if (q > 1e-4f) { p[j] *= least / q; p[j + 1] *= least / q; } else p[j + (j == BX)] = least; }
            p[X] = std::clamp(p[X], float(rim), float(w - rim)); p[Y] = std::clamp(p[Y], float(rim), float(h - rim));
        }
        // The least useful ones start over where the picture is furthest off.
        if ((round + 1) % 25 == 0 && t < .82f) {
            std::vector<float> uses; for (auto& d : dots) uses.push_back(d.kind == Shape::Square || d.age < 25 ? 1e30f : d.use);
            size_t want = std::min(maxObjects, size_t(maxObjects * (.5f + .5f * std::min(1.f, t / .45f))) + 1), drop = size_t(dots.size() * .2f * (1 - t));
            if (drop) { auto sorted = uses; std::nth_element(sorted.begin(), sorted.begin() + drop, sorted.end()); float cut = sorted[drop]; size_t n = 0; for (size_t i = 0; i < dots.size(); i++) if (uses[i] >= cut) dots[n++] = dots[i]; dots.resize(n); }
            split(l, [&](int f, size_t i, float* v) { for (int j = 0; j < 4; j++) v[j] = canvas.drawn[f][i * 4 + j] - l.color[f][i * 4 + j]; }, 4, spots);
            fresh.clear(); if (dots.size() < want) spread(l, spots, want - dots.size(), std::sqrt(float(area) * (.5f + .5f * frames) / maxObjects) * (1.1f - .7f * t) * .6f, fresh);
            dots.insert(dots.end(), fresh.begin(), fresh.end()); sort();
        }
        if (progress && !progress(float(round + 1) / ROUNDS)) return {};
    }
    Mosaic out {first.w, first.h, frames, {}}; float const sx = float(first.w) / iw, sy = float(first.h) / ih;
    for (auto& d : dots) {
        auto& p = d.p; if (d.kind != Shape::Square && d.use <= 0) continue;     // does nothing
        auto byte = [](float v) { return uint8_t(std::clamp(v * 255 + .5f, 0.f, 255.f)); };
        out.shapes.push_back({(p[X] - rim) * sx, (p[Y] - rim) * sy, p[AX] * sx, p[AY] * sy, p[BX] * sx, p[BY] * sy, {byte(p[R]), byte(p[G]), byte(p[B])}, d.kind, uint8_t(std::clamp(int(std::lround(p[O] * OPACITIES)), 1, OPACITIES)), int16_t(d.frame)});
    }
    return out;
}

Picture drawMosaic(Mosaic const& m, int width, int frame) {
    Picture p; if (!m.w || width < 1) return p;
    p.w = width; p.h = std::max(1, int(std::lround(float(width) * m.h / m.w))); p.rgba.resize(size_t(p.w) * p.h * 4);
    Canvas c; for (auto& s : m.shapes) if (s.frame < 0 || s.frame == frame) { Dot d; d.kind = s.kind; d.p = {s.x, s.y, s.ax, s.ay, s.bx, s.by, s.color.r / 255.f, s.color.g / 255.f, s.color.b / 255.f, float(s.opacity) / OPACITIES}; c.dots.push_back(d); }
    c.pass(p.w, p.h, 1, float(width) / m.w, nullptr);
    for (size_t i = 0; i < p.rgba.size(); i += 4) {
        float a = c.drawn[0][i + 3]; p.rgba[i + 3] = uint8_t(std::min(255.f, a * 255 + .5f));
        for (int j = 0; j < 3; j++) p.rgba[i + j] = a > 1e-4f ? uint8_t(std::clamp(c.drawn[0][i + j] / a * 255 + .5f, 0.f, 255.f)) : 0;
    }
    return p;
}

size_t triggerCount(int frames) { return frames > 1 ? size_t(frames) * 4 : 0; }

std::string mosaicString(Mosaic const& m, float x, float y, float height, std::array<int, OPACITIES> const& channels, int layer, int marker, Motion const& motion) {
    std::string s; s.reserve(m.shapes.size() * 130); char t[240]; float const unit = height / std::max(1, m.h); int const frames = m.frames; bool const moves = frames > 1 && motion.groups.size() >= size_t(frames) * 2;
    // Z order: a dot has to be above everything that it covers. Dots apart from each other can share a number.
    float const CELL = std::max(m.w, m.h) / 160.f; int const cw = int(m.w / CELL) + 1, ch = int(m.h / CELL) + 1; std::vector<int> order(m.shapes.size()), top(size_t(cw) * ch); int highest = 0, base = 0; std::vector<int> depth(frames + 1);
    for (size_t i = 0; i < m.shapes.size(); i++) {
        auto& p = m.shapes[i]; if (i && p.frame != m.shapes[i - 1].frame) { if (m.shapes[i - 1].frame < 0) base = highest; std::fill(top.begin(), top.end(), 0); }
        bool box = p.kind == Shape::Square; float ex = box ? std::abs(p.ax) + std::abs(p.bx) : std::hypot(p.ax, p.bx), ey = box ? std::abs(p.ay) + std::abs(p.by) : std::hypot(p.ay, p.by);
        int x0 = std::clamp(int((p.x - ex) / CELL), 0, cw - 1), x1 = std::clamp(int((p.x + ex) / CELL), 0, cw - 1), y0 = std::clamp(int((p.y - ey) / CELL), 0, ch - 1), y1 = std::clamp(int((p.y + ey) / CELL), 0, ch - 1), z = 0;
        for (int v = y0; v <= y1; v++) for (int u = x0; u <= x1; u++) z = std::max(z, top[size_t(v) * cw + u]);
        z++; for (int v = y0; v <= y1; v++) for (int u = x0; u <= x1; u++) top[size_t(v) * cw + u] = z;
        order[i] = z; highest = std::max(highest, p.frame < 0 ? z : 0); depth[p.frame + 1] = std::max(depth[p.frame + 1], z);
    }
    if (!m.shapes.empty() && m.shapes.back().frame < 0) base = highest;
    // In the editor, where all pictures are visible, the first one is on top.
    std::vector<int> from(frames); for (int f = frames - 1, z = base; f >= 0; f--) { from[f] = z; z += depth[f + 1]; }
    for (size_t i = 0; i < m.shapes.size(); i++) {
        auto& p = m.shapes[i];
        // The soft sprites are 32 units wide, the block behind them is 30. It is on another sprite sheet and gets a layer of its own.
        bool const block = p.kind == Shape::Square; float half = block ? 15.f : 16.f, ax = p.ax * unit / half, ay = -p.ay * unit / half, bx = p.bx * unit / half, by = -p.by * unit / half;
        // GD turns both axes on their own, that makes any ellipse out of a circle.
        auto degrees = [](float v) { return v * 57.29578f; };
        if (ax * by - ay * bx < 0) { ax = -ax; ay = -ay; }
        float turnY = -degrees(std::atan2(ay, ax)), turnX = -degrees(std::atan2(-bx, by));
        // The colour as a change of pure red, so a channel per opacity is enough for all.
        int R = p.color.r, G = p.color.g, B = p.color.b, hi = std::max({R, G, B}), lo = std::min({R, G, B}); float h = 0;
        if (hi > lo) { float d = float(hi - lo); h = 60 * (hi == R ? (G - B) / d : hi == G ? 2 + (B - R) / d : 4 + (R - G) / d); if (h > 180) h -= 360; }
        std::snprintf(t, sizeof t, "1,%d,2,%.2f,3,%.2f,128,%.3f,129,%.3f,", p.kind == Shape::Blob ? 3958 : p.kind == Shape::Plate ? 3960 : 211, x + (p.x - m.w / 2.f) * unit, y - (p.y - m.h / 2.f) * unit, std::max(.001f, std::hypot(ax, ay)), std::max(.001f, std::hypot(bx, by))); s += t;
        if (std::abs(turnX - turnY) < .02f) std::snprintf(t, sizeof t, "6,%.2f,", turnX);
        else std::snprintf(t, sizeof t, "131,%.2f,132,%.2f,", turnX, turnY);
        s += t;
        if (moves && p.frame >= 0) { std::snprintf(t, sizeof t, "57,%d,", motion.groups[p.frame]); s += t; }
        // The game can only draw some 16000 objects of a sheet in one layer.
        std::snprintf(t, sizeof t, "24,%d,25,%d,21,%d,41,1,43,%da%.2fa%.2fa0a0,121,1,64,1,67,1,372,1,61,%d;", block ? layer : layer + 2 * std::min(2, 1 + int(i / 12000)), order[i] + (p.frame < 0 ? 0 : from[p.frame]), channels[p.opacity - 1], int(std::lround(h)), hi ? 1 - float(lo) / hi : 0.f, hi / 255.f, marker); s += t;
    }
    if (!moves) return s;
    // A chain of spawn triggers, each step shows a picture, hides the one before and waits for the next. Before the level starts all but the first are hidden.
    float const left = x - m.w * unit / 2, above = y + height / 2 + 45;
    auto show = [&](int f) { return motion.groups[f]; }; auto step = [&](int f) { return motion.groups[frames + f]; };
    auto toggle = [&](float px, float py, int group, bool on, int by) { std::snprintf(t, sizeof t, "1,1049,2,%.2f,3,%.2f,%s36,1,51,%d,56,%d,", px, py, by ? "62,1,87,1," : "", group, on ? 1 : 0); s += t; if (by) s += "57," + std::to_string(by) + ","; s += "61," + std::to_string(marker) + ";"; };
    auto spawn = [&](float px, float py, int group, int by) { std::snprintf(t, sizeof t, "1,1268,2,%.2f,3,%.2f,%s36,1,51,%d,63,%.3f,", px, py, by ? "62,1,87,1," : "", group, motion.seconds); s += t; if (by) s += "57," + std::to_string(by) + ","; s += "61," + std::to_string(marker) + ";"; };
    for (int f = 1; f < frames; f++) toggle(-15, 15 + 30.f * f, show(f), false, 0);
    for (int f = motion.loop ? 0 : 1; f < frames; f++) {
        float px = left + 30.f * f; int before = (f + frames - 1) % frames, next = (f + 1) % frames;
        toggle(px, above, show(f), true, step(f)); toggle(px, above + 30, show(before), false, step(f));
        if (motion.loop || next) spawn(px, above + 60, step(next), step(f));
    }
    // Starts as soon as the picture comes into view, or later if it runs only once.
    spawn(std::max(1.f, left - (motion.loop ? 420 : 150)), above + 60, step(1), 0);
    return s;
}

} // namespace deco
