#include "Shapes.hpp"
#include <algorithm>
#include <map>
#include <tuple>

namespace deco {

template <class F> void Shapes::around(float l, float r, F&& f) const {
    int last = -1;
    std::vector<int> seen;
    for (int c = int(std::floor(l / WIDTH)); c <= int(std::floor(r / WIDTH)); c++) {
        auto it = m_columns.find(c);
        if (it == m_columns.end()) continue;
        for (int i : it->second) {
            // A piece that spans several columns is only looked at once.
            auto& p = m_all[i];
            if (int first = std::max(int(std::floor(p.l / WIDTH)), int(std::floor(l / WIDTH))); first != c) continue;
            if (p.r < l || p.l > r) continue;
            f(p);
        }
    }
    (void)last;
}

void Shapes::add(Poly poly) {
    float area = 0;
    for (size_t i = 0; i < poly.p.size(); i++) { auto a = poly.p[i], b = poly.p[(i + 1) % poly.p.size()]; area += a.x * b.y - b.x * a.y; }
    if (std::abs(area) < 1) return;
    if (area < 0) std::reverse(poly.p.begin(), poly.p.end());
    poly.l = poly.r = poly.p[0].x; poly.b = poly.t = poly.p[0].y;
    for (auto q : poly.p) { poly.l = std::min(poly.l, q.x); poly.r = std::max(poly.r, q.x); poly.b = std::min(poly.b, q.y); poly.t = std::max(poly.t, q.y); }
    for (int c = int(std::floor(poly.l / WIDTH)); c <= int(std::floor(poly.r / WIDTH)); c++) m_columns[c].push_back(int(m_all.size()));
    m_all.push_back(std::move(poly));
}

bool Shapes::inside(Point q, int group, std::string const& carry, bool below) const {
    bool found = false;
    around(q.x, q.x, [&](Poly const& p) {
        if (found || p.group == group || (below && p.group > group) || q.y < p.b || q.y > p.t || p.carry != carry) return;
        for (size_t i = 0; i < p.p.size(); i++) {
            auto a = p.p[i], b = p.p[(i + 1) % p.p.size()];
            if ((b.x - a.x) * (q.y - a.y) - (b.y - a.y) * (q.x - a.x) < 0) return;
        }
        found = true;
    });
    return found;
}

std::vector<std::pair<float, float>> Shapes::exposed(Point a, Point b, int group, std::string const& carry) const {
    std::vector<std::pair<float, float>> hidden, open;
    float dx = b.x - a.x, dy = b.y - a.y;
    around(std::min(a.x, b.x), std::max(a.x, b.x), [&](Poly const& p) {
        if (p.group == group || p.carry != carry || p.t < std::min(a.y, b.y) || p.b > std::max(a.y, b.y)) return;
        float from = 0, to = 1;
        for (size_t i = 0; i < p.p.size() && from < to; i++) {
            auto q = p.p[i], r = p.p[(i + 1) % p.p.size()];
            float ex = r.x - q.x, ey = r.y - q.y, at = ex * (a.y - q.y) - ey * (a.x - q.x), step = ex * dy - ey * dx;
            if (std::abs(step) < 1e-6f) { if (at < 0) from = 2; continue; }
            if (step > 0) from = std::max(from, -at / step); else to = std::min(to, -at / step);
        }
        if (from < to) hidden.push_back({from, to});
    });
    std::sort(hidden.begin(), hidden.end());
    float at = 0;
    for (auto [f, t] : hidden) { if (f > at) open.push_back({at, f}); at = std::max(at, t); }
    if (at < 1) open.push_back({at, 1.f});
    return open;
}

// ---------------------------------------------------------------------------------------------

namespace {
struct Long { bool vertical; float c, thick, a, b; int hint; std::string carry; std::vector<std::pair<float, float>> free; };

void subtract(std::vector<std::pair<float, float>>& from, float a, float b) {
    std::vector<std::pair<float, float>> out;
    for (auto [l, r] : from) {
        if (b <= l || a >= r) { out.push_back({l, r}); continue; }
        if (a - l > .5f) out.push_back({l, a});
        if (r - b > .5f) out.push_back({b, r});
    }
    from = std::move(out);
}
}

Prepared prepare(Layout const& in) {
    Prepared out {in, {}, {}};
    auto& objects = out.layout.objects;
    for (auto& o : objects) if (o.ow <= 0 || o.oh <= 0) { o.ow = 30 * (o.scaleX > 0 ? o.scaleX : o.scale); o.oh = 30 * o.scale; }

    // Fillers that touch a block, directly or through other fillers, belong to it.
    constexpr float CELL = 60;
    std::unordered_map<int64_t, std::vector<size_t>> grid;
    auto cells = [&](LayoutObject const& o, auto&& f) {
        for (int x = int(std::floor((o.x - o.w / 2 - 2) / CELL)); x <= int(std::floor((o.x + o.w / 2 + 2) / CELL)); x++)
            for (int y = int(std::floor((o.y - o.h / 2 - 2) / CELL)); y <= int(std::floor((o.y + o.h / 2 + 2) / CELL)); y++) f((int64_t(x) << 32) ^ uint32_t(y));
    };
    std::vector<size_t> next;
    for (size_t i = 0; i < objects.size(); i++) {
        if (objects[i].kind == Kind::Filler) cells(objects[i], [&](int64_t k) { grid[k].push_back(i); });
        else if (objects[i].kind == Kind::Solid || objects[i].kind == Kind::Slope) next.push_back(i);
    }
    if (!grid.empty()) for (size_t n = 0; n < next.size(); n++) {
        auto o = objects[next[n]];
        cells(o, [&](int64_t k) {
            auto it = grid.find(k);
            if (it == grid.end()) return;
            for (size_t i : it->second) {
                auto& f = objects[i];
                if (f.kind != Kind::Filler) continue;
                float dx = std::abs(f.x - o.x) - (f.w + o.w) / 2, dy = std::abs(f.y - o.y) - (f.h + o.h) / 2;
                // Touching along a side, not only at a corner. Slopes of a diagonal do meet at their corners.
                if (std::max(dx, dy) > 1.6f || (std::min(dx, dy) > -4 && !(f.ramp && o.kind == Kind::Slope))) continue;
                // The player has to see what is inside of it.
                if (std::any_of(objects.begin(), objects.end(), [&](auto& b) { return (b.kind == Kind::Interactive || b.kind == Kind::Speed || b.kind == Kind::Hazard) && std::abs(b.x - f.x) < f.w / 2 && std::abs(b.y - f.y) < f.h / 2; })) continue;
                f.kind = f.ramp ? Kind::Slope : Kind::Solid;
                next.push_back(i);
            }
        });
    }
    // The others are decoration like any other.
    for (auto& o : objects) if (o.kind == Kind::Filler) o.kind = Kind::Decor;

    // Lines: pieces in a row become one long line.
    std::vector<Long> all;
    std::map<std::tuple<bool, int, int, std::string>, std::vector<size_t>> rows;
    for (size_t i = 0; i < objects.size(); i++) {
        auto& o = objects[i];
        if (o.kind != Kind::Solid || o.warped) continue;
        float quarter = std::abs(o.rot / 90 - std::round(o.rot / 90));
        float w = quarter > .01f && o.ow > 0 ? o.ow : o.w, h = quarter > .01f && o.oh > 0 ? o.oh : o.h;
        if (std::min(w, h) >= 7 || std::max(w, h) < std::min(w, h) * 1.8f) continue;
        out.lines.push_back(i);
        o.kind = Kind::Other;
        Point down = turn({0, o.flipY ? 1.f : -1.f}, o.rot);       // outlines sit on top of the tile they belong to
        if (quarter > .01f) {
            Point d = turn({w > h ? w / 2 : 0, w > h ? 0 : h / 2}, o.rot);
            out.walls.push_back({{o.x - d.x, o.y - d.y}, {o.x + d.x, o.y + d.y}, std::min(w, h), w > h ? down : Point{}, o.groups});
            continue;
        }
        bool vertical = h > w;
        float side = vertical ? down.x : down.y;
        int hint = side > .5f ? 1 : side < -.5f ? -1 : 0;
        rows[{vertical, int(std::round(vertical ? o.x : o.y)), hint, o.groups}].push_back(i);
    }
    for (auto& [k, list] : rows) {
        bool v = std::get<0>(k);
        auto lo = [&](size_t i) { auto& o = objects[i]; return v ? o.y - o.h / 2 : o.x - o.w / 2; };
        auto hi = [&](size_t i) { auto& o = objects[i]; return v ? o.y + o.h / 2 : o.x + o.w / 2; };
        std::sort(list.begin(), list.end(), [&](size_t a, size_t b) { return lo(a) < lo(b); });
        for (size_t i : list) {
            auto& o = objects[i];
            if (!all.empty() && &list.front() != &i && all.back().vertical == v && all.back().hint == std::get<2>(k) && lo(i) <= all.back().b + 2) { all.back().b = std::max(all.back().b, hi(i)); continue; }
            all.push_back({v, v ? o.x : o.y, v ? o.w : o.h, lo(i), hi(i), std::get<2>(k), o.groups, {}});
        }
    }
    for (auto& l : all) l.free = {{l.a, l.b}};

    // Two lines enclose something if they face each other, or if they are too close for a way through.
    std::vector<size_t> order(all.size());
    for (size_t i = 0; i < order.size(); i++) order[i] = i;
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return all[a].c < all[b].c; });
    std::vector<LayoutObject const*> busy;
    for (auto& o : in.objects) if (o.kind == Kind::Hazard || o.kind == Kind::Interactive || o.kind == Kind::Speed) busy.push_back(&o);
    std::vector<LayoutObject> filled;
    for (size_t n = 0; n < order.size(); n++) {
        auto& a = all[order[n]];
        std::vector<std::pair<float, float>> open {{a.a, a.b}};
        for (size_t m = n + 1; m < order.size() && !open.empty(); m++) {
            auto& b = all[order[m]];
            float gap = b.c - a.c;
            if (gap > 420) break;
            if (b.vertical != a.vertical || b.carry != a.carry || gap < 3) continue;
            for (auto [l, r] : std::vector(open)) {
                float from = std::max(l, b.a), to = std::min(r, b.b);
                if (to - from < 4) continue;
                subtract(open, from, to);
                bool first = a.hint >= 0, second = b.hint <= 0;
                if (!(first && second) && !((first || second) && gap <= 34)) continue;
                float x = a.vertical ? (a.c + b.c) / 2 : (from + to) / 2, y = a.vertical ? (from + to) / 2 : (a.c + b.c) / 2;
                float across = gap + (a.thick + b.thick) / 2, along = to - from;
                float w = a.vertical ? across : along, h = a.vertical ? along : across;
                if (std::any_of(busy.begin(), busy.end(), [&](auto o) { return std::abs(o->x - x) < w / 2 - 2 && std::abs(o->y - y) < h / 2 - 2; })) continue;
                LayoutObject o;
                o.kind = Kind::Solid; o.x = o.px = x; o.y = o.py = y; o.w = w; o.h = h; o.groups = a.carry;
                filled.push_back(std::move(o));
            }
        }
    }
    objects.insert(objects.end(), filled.begin(), filled.end());
    for (auto& l : all) {
        auto at = [&](float v) { return l.vertical ? Point{l.c, v} : Point{v, l.c}; };
        out.walls.push_back({at(l.a), at(l.b), l.thick, l.vertical ? Point{float(l.hint), 0} : Point{0, float(l.hint)}, l.carry});
    }
    return out;
}

} // namespace deco
