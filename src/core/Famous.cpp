// Styles after famous levels. What makes them look built: two or three colours, a lot of black,
// few motifs in a fixed grid, and every block designed symmetrically.
#include "PresetKit.hpp"

namespace deco {
namespace {
using B = Backdrop;
using T = Pattern;

Plan start(char const* title, float edge, float glow, std::vector<Pattern> patterns, int spikes, std::vector<Backdrop> backdrop) {
    Plan p; p.title = title; p.edgeWidth = edge; p.glow = glow; p.orderly = true;
    look(p, std::move(patterns), 0, spikes, Silhouette::None, std::move(backdrop));
    return p;
}
}

// Palettes: background, ground, {fill, texture, edge, glow, shade, main, detail, accent, far, near, light, frame}
// One colour in every brightness, like light in a dark hall. hot is what burns, spark the brightest point.
Section lit(float at, unsigned line, unsigned hot, unsigned spark, float air = .16f) {
    auto k = [](unsigned c, float f) { RGB r = hex(c); return RGB{uint8_t(r.r * f), uint8_t(r.g * f), uint8_t(r.b * f)}; };
    Section s; s.at = at;
    auto& c = s.colors;
    c.bg = k(line, air); c.ground = k(line, .04f);
    c.slots[Fill] = k(line, .03f); c.slots[Texture] = k(line, .085f); c.slots[Edge] = hex(line); c.slots[Glow] = k(line, .72f); c.slots[Shade] = k(line, .46f);
    c.slots[Main] = k(line, .42f); c.slots[Detail] = hex(hot); c.slots[Accent] = hex(spark); c.slots[Far] = k(line, .62f); c.slots[Near] = k(line, .045f);
    c.slots[Light] = k(line, .38f); c.slots[Frame] = {0, 0, 0}; c.slots[CapTop] = k(line, .72f); c.slots[CapDark] = k(line, .3f); c.slots[Haze] = k(line, .44f);
    return s;
}
Plan works(char const* title, Kit kit, std::vector<Section> sections, std::vector<B> scene = {B::Hall}) {
    auto p = start(title, 1.3f, .5f, {T::Plain}, 1, std::move(scene));
    p.kit = kit; p.halo = 9; p.sections = std::move(sections);
    return p;
}

Plan foundry() { return works("Foundry", Kit::Foundry, {lit(0, 0xff4a14, 0xff7a20, 0xffc850), lit(60, 0x4c8cff, 0x50b8ff, 0xb0f0ff)}); }
Plan basilica() { return works("Basilica", Kit::Gothic, {lit(0, 0x9858ff, 0xd070ff, 0xffe890), lit(50, 0xe8b048, 0xffd070, 0xffffff)}); }
Plan mainframe() { return works("Mainframe", Kit::Tech, {lit(0, 0x20b0ff, 0x30f0ff, 0xffffff), lit(50, 0xff40a0, 0x40f0ff, 0xffffff)}); }

Plan nineCircles() {
    auto p = start("Nine Circles", 1.9f, .7f, {T::Chain}, 4, {B::Gears});
    p.extrude = 9; p.halo = 8;
    p.sections = {
        {0,  pal(0xa00830, 0x24000a, {0x080002, 0x5c1016, 0xff2430, 0xd01024, 0x5c1016, 0x1c0006, 0x500812, 0xffe020, 0xf05018, 0x780622, 0xe01038, 0x1c0006})},
        {32, pal(0x0c0002, 0x140002, {0x040001, 0x340408, 0xc01424, 0x500610, 0x340408, 0x0c0002, 0x300408, 0xb0dc20, 0x5c2028, 0x1a0306, 0x380408, 0x080001})},
        {68, pal(0x8c0608, 0x1c0002, {0x070001, 0x6c0c10, 0xff1c20, 0xe00c10, 0x6c0c10, 0x180002, 0x5c0608, 0xffc818, 0xa0d818, 0x640406, 0xc80c10, 0x180002})},
    };
    mat(p, Cap::None, {{0xb84048, 0x8c1c24, 0xc00c34}, {0x702830, 0x480c14, 0x1c0206}, {0xd82028, 0x8c1218, 0xa80a0c}});
    return p;
}

Plan sonicWave() {
    auto p = works("Sonic Wave", Kit::SonicWave, {}, {B::Hall});
    p.edgeWidth = 1.9f; p.spikes = 4; p.extrude = 9; p.halo = 12; p.glow = .5f;
    p.sections = {
        {0,  pal(0x04182c, 0x02080e, {0x010406, 0x103440, 0xf0f8ff, 0x1c5c90, 0x0c2830, 0x020a10, 0x08202c, 0x28a0a0, 0x2c5c84, 0x183c5c, 0x0c3c60, 0x01060a, 0x9ca8b4, 0x3c4854, 0x1c3868})},
        {45, pal(0x031626, 0x01070e, {0x01050a, 0x0c2a44, 0xe8f6ff, 0x3c90ff, 0x184890, 0x4c98f0, 0x0c2c50, 0x40d8e8, 0x3450a0, 0x102c50, 0x2468c0, 0x01060a, 0xb8e4ff, 0x388c9c, 0x06243c})},
    };
    return p;
}

Plan windyLandscape() {
    auto p = start("Windy Landscape", 1.8f, .9f, {T::Mesh, T::Circuit}, 4, {B::Notes});
    p.halo = 9;
    p.sections = {
        {0,  pal(0x50084c, 0x140214, {0x0a010a, 0x68105c, 0xffffff, 0xff50f0, 0x68105c, 0x140214, 0x48083c, 0xf020e0, 0xa8149c, 0x741070, 0xa010a0, 0x0a010a})},
        {40, pal(0x240868, 0x08021c, {0x04010e, 0x341080, 0xffffff, 0x9050ff, 0x341080, 0x0a0220, 0x240860, 0xa030ff, 0x5c1cc0, 0x3c108c, 0x5018c0, 0x04010e})},
        {72, pal(0x0c1c90, 0x030828, {0x01020c, 0x103078, 0xffffff, 0x40a0ff, 0x103078, 0x020824, 0x0a1c60, 0x30b8ff, 0x1c58d0, 0x1438a0, 0x1c48e0, 0x01020c})},
    };
    mat(p, Cap::None, {{0xb090b0, 0x9018a0, 0x780c74}, {0xa090c0, 0x5820b0, 0x380c94}, {0x90a0c0, 0x2060c0, 0x1428b0}});
    p.modules = {M("chains", Ceiling, 90, 0, {P("chain_long", 0, 33, 1, 0, Far)})};
    return p;
}

Plan bloodbath() {
    auto p = works("Bloodbath", Kit::Bloodbath, {}, {B::Hall});
    p.edgeWidth = 1.5f; p.spikes = 1; p.halo = 9; p.glow = .6f;
    // fill, texture, edge, glow, shade, main, detail, accent, far, near, light, frame, top line, dim line, haze
    p.sections = {
        {0,  pal(0x140002, 0x0a0001, {0x060001, 0x2c0205, 0xc80810, 0x500206, 0xa80610, 0xc80812, 0xff3030, 0xff6050, 0x240003, 0x1c0002, 0x300104, 0x050000, 0xb00810, 0x5c0408, 0x1c0003})},
        {22, pal(0x500a10, 0x120102, {0x0a0001, 0x380408, 0xff2028, 0xf01018, 0x3c0206, 0xe8181e, 0xff4040, 0xffd040, 0x64101a, 0x44070c, 0x700a10, 0x0a0001, 0xff3038, 0x8c0a12, 0x5c0c12})},
        {48, pal(0x1a0002, 0x080001, {0x070001, 0x280204, 0xe00c14, 0x700408, 0x240103, 0xf00a18, 0xff2030, 0x50f0ff, 0x340306, 0x240104, 0x700208, 0x060000, 0xc00a12, 0x700408, 0x200003})},
        {76, pal(0x440003, 0x0a0001, {0x0a0001, 0x300104, 0xff0c14, 0x900408, 0x1c0002, 0xd80810, 0xff2020, 0xff50ff, 0x560406, 0x380003, 0x500206, 0x050000, 0xe80a12, 0x800408, 0x4c0204})},
    };
    return p;
}

Plan tartarus() {
    auto p = works("Tartarus", Kit::Tartarus, {}, {B::Hall});
    p.edgeWidth = 1.3f; p.spikes = 1; p.halo = 12; p.glow = .6f;
    p.sections = {
        {0,  pal(0x3c1204, 0x0c0301, {0x080301, 0x482110, 0xb8501c, 0x702808, 0x1c0a03, 0xf07020, 0xffa840, 0x9c9010, 0x481a08, 0x340e03, 0x8c3408, 0x060201, 0xb05828, 0x743818, 0x481604})},
        {34, pal(0x6c1002, 0x100200, {0x0a0201, 0x401004, 0xff4010, 0xff3808, 0x240601, 0xf03c08, 0xff8424, 0x60f0ff, 0x801a06, 0x5a0c01, 0xb02404, 0x060100, 0xff5018, 0x6c1c06, 0x7c1402})},
        {68, pal(0x7c1c04, 0x120300, {0x100402, 0x54180a, 0xff5818, 0xc03408, 0x240802, 0xe85414, 0xffa030, 0xffe060, 0x902808, 0x6c1602, 0xa03008, 0x080200, 0xff6c20, 0xb03c0c, 0x8c2404})},
    };
    return p;
}

Plan deadlocked() {
    auto p = start("Deadlocked", 1.4f, 1, {T::Plain}, 1, {B::Waves});
    p.contour = Contour::Zigzag; p.extrude = 9; p.solidSide = true; p.halo = 18;
    p.sections = {
        {0,  pal(0x780850, 0x1c0214, {0x05010a, 0x600c48, 0xb8f4ff, 0x40c8ff, 0x480a38, 0xff2090, 0x400628, 0x30e8f0, 0xd8189c, 0x94106c, 0xff50b0, 0x240218})},
        {50, pal(0x240c88, 0x080224, {0x03010c, 0x281070, 0xd0e0ff, 0x6080ff, 0x281070, 0xa030ff, 0x180850, 0x40f0c0, 0x5028d8, 0x3818a8, 0x7050ff, 0x0a0330})},
    };
    mat(p, Cap::None, {{0x30e8f0, 0x600c48, 0xff70c8}, {0x40f0c0, 0x281070, 0x8c78ff}});
    return p;
}

Plan fingerdash() {
    auto p = start("Fingerdash", 1.5f, .8f, {T::Rock}, 2, {B::Cavern});
    p.textureOpacity = 1; p.orderly = false; p.halo = 14;
    p.sections = {
        {0,  pal(0x44088c, 0x180430, {0x4c0828, 0xc83070, 0x28041c, 0x9c30ff, 0x5c0c38, 0xc83070, 0x700c40, 0x30f0e8, 0x380874, 0x280558, 0xa030ff, 0x160228})},
        {35, pal(0x780c08, 0x240202, {0x400410, 0xb02440, 0x240206, 0xff5010, 0x50081c, 0xb02440, 0x640818, 0x30f0e8, 0x5c0a0a, 0x440606, 0xff3810, 0x1c0102})},
        {70, pal(0x3c3c44, 0x101012, {0x26262c, 0x90909c, 0x08080a, 0xe0e0f0, 0x36363c, 0x90909c, 0x505058, 0x30f0e8, 0x32323a, 0x232329, 0xa0a0ac, 0x0c0c0e})},
    };
    mat(p, Cap::Drip, {{0xf8f028, 0xf08018, 0x7018c0}, {0x90f020, 0x389010, 0xa81c10}, {0xffffff, 0xa0a0a8, 0x5c5c64}});
    p.modules = {
        M("rings", Ceiling, 180, .1f, {R("rect", 0, 22, .08f, 1.5f, Detail), P("dot", 0, 12, .8f, 0, Main), P("dot", 0, 26, .8f, 0, Main), P("glow_orb", 0, 50, .7f, 0, Glow), P("ring", 0, 50, .36f, 0, Accent)}),
        M("stones", Floor, 150, .2f, {P("mounds_mid", 0, 6, 1, 0, Main), P("mound_small", 19, 4, .8f, 0, Detail)}),
    };
    return p;
}

Plan nightmare() {
    auto p = start("The Nightmare", 1.8f, .3f, {T::Cells}, 2, {B::Masonry});
    p.halo = 9;
    p.sections = {
        {0,  pal(0x108030, 0x04240e, {0x000000, 0x202020, 0xffffff, 0x60ff80, 0x3c3c3c, 0x000000, 0x000000, 0xffffff, 0x128a36, 0x0f742c, 0x28b050, 0x000000})},
        {25, pal(0x5c1890, 0x180628, {0x000000, 0x202020, 0xffffff, 0xc060ff, 0x3c3c3c, 0x000000, 0x000000, 0xffffff, 0x661c9e, 0x521480, 0x8838d0, 0x000000})},
        {50, pal(0x981414, 0x280606, {0x000000, 0x202020, 0xffffff, 0xff6050, 0x3c3c3c, 0x000000, 0x000000, 0xffffff, 0xa61818, 0x881010, 0xd83c30, 0x000000})},
        {75, pal(0x086880, 0x031c22, {0x000000, 0x202020, 0xffffff, 0x50e8ff, 0x3c3c3c, 0x000000, 0x000000, 0xffffff, 0x0a748e, 0x075c72, 0x209cb8, 0x000000})},
    };
    p.modules = {M("chains", Ceiling, 120, 0, {P("chain_long", 0, 33, 1, 0, Main)}), M("bushes", Floor, 180, 0, {P("spikes_small", 0, 12, 1, 0, Main)})};
    return p;
}

} // namespace deco
