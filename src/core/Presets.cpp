#include "PresetKit.hpp"
#include <algorithm>
#include <cmath>

namespace deco {
namespace {

Plan relic() {
    Plan p; p.title = "Relic"; p.edgeWidth = 1.6f; p.glow = .6f;
    look(p, {Pattern::Glyphs}, 1, 1, Silhouette::Thorns, {Backdrop::Ruins});
    p.sections = {
        {0,  pal(0x1b2006, 0x0a0c02, {0x0b0e02, 0x4a5510, 0xc6dc2c, 0xa8c81c, 0x5c6c10, 0x0c0e03, 0x2c340a, 0xeaff6a, 0x1c2208, 0x101404, 0x8ea81c})},
        {50, pal(0x201006, 0x0c0602, {0x0e0602, 0x5a3010, 0xf0a030, 0xe07818, 0x7a4410, 0x100803, 0x3c200a, 0xffd87a, 0x281408, 0x160b04, 0xc06818})},
    };
    mat(p, Cap::Grass, {{0x7c9418, 0x2c360a, 0x4e5c12}, {0xc07820, 0x4a2808, 0x6c3c10}});
    p.modules = {
        M("black_gear", Ceiling, 300, .15f, {P("glow_orb", 0, 10, 1.7f, 0, Glow), P("gear_big", 0, 8, 1.15f, 0, Main), P("circle", 0, 8, .3f, 0, Detail), P("ring", 0, 8, .42f, 0, Edge)}),
        M("floor_gear", Floor, 340, .15f, {P("glow_orb", 0, 8, 1.7f, 0, Glow), P("gear_big", 0, 6, 1.1f, 0, Main), P("ring", 0, 6, .4f, 0, Edge)}),
        M("chains", Ceiling, 85, .35f, {P("chain_long", 0, 33, 1, 0, Detail), P("chain", 13, 16, .9f, 0, Main)}),
        M("tufts", Floor, 80, .3f, {P("thorn_c", 0, 14, 1, 0, Main), P("thorn_small", 11, 8, 1, 0, Main), P("thorn_small", -9, 7, .9f, -14, Main)}),
    };
    return p;
}
Plan tide() {
    Plan p; p.title = "Tide"; p.edgeWidth = 2.2f; p.glow = .75f;
    look(p, {Pattern::Truss}, 0, 1, Silhouette::Rocks, {Backdrop::Clouds, Backdrop::Sea});
    p.sections = {
        {0,  pal(0x04101f, 0x02060c, {0x030a16, 0x103c78, 0xd8f6ff, 0x0c7cff, 0x0a56c8, 0x14305a, 0x0a1a34, 0x54e0ff, 0x0a2c44, 0x04121f, 0x0a4cb0})},
        {50, pal(0x140422, 0x07020c, {0x0e0318, 0x4a1078, 0xf6dcff, 0xb01cff, 0x7a14c8, 0x3a145a, 0x1e0a34, 0xff5ce0, 0x2e0c48, 0x140520, 0x6c10b0})},
    };
    mat(p, Cap::Drip, {{0x3c9cff, 0x0a3a80, 0x0f3f78}, {0xc050ff, 0x4a1080, 0x4a1468}});
    p.modules = {
        M("shards", Floor, 120, .3f, {P("glow_orb", 0, 8, .9f, 0, Glow), P("crystal_a", 0, 13, .95f, 0, Accent, Shade), P("crystal_b", 14, 7, .65f, 0, Accent, Shade)}),
        M("shards_up", Ceiling, 170, .3f, {P("glow_orb", 0, 8, .8f, 0, Glow), P("crystal_a", 0, 12, .8f, 0, Accent, Shade)}),
    };
    return p;
}
Plan circuit() {
    Plan p; p.title = "Circuit"; p.edgeWidth = 2; p.glow = .6f;
    look(p, {Pattern::Pins}, 5, 1, Silhouette::None, {Backdrop::Board});
    p.sections = {
        {0,  pal(0x020817, 0x01040c, {0x04142c, 0x1c5c90, 0xd4f4ff, 0x14a0ff, 0x1276b8, 0x0a3a60, 0x061c34, 0x2cf0ff, 0x0c4a78, 0x030d1c, 0x0a50b8})},
        {50, pal(0x03120c, 0x010805, {0x042014, 0x1c8058, 0xdcffec, 0x14ff9a, 0x128a58, 0x0a5034, 0x062c1c, 0xc8ff3c, 0x0c5c3c, 0x03150d, 0x0a9058})},
    };
    mat(p, Cap::Neon, {{0x2cf0ff, 0x0a4a70, 0x083060}, {0xc8ff3c, 0x2c6020, 0x0a4c30}});
    p.modules = {
        M("post", Floor, 240, .1f, {R("rect", 0, 2, .7f, .13f, Edge), R("rect", 0, 16, .1f, .9f, Main), R("rect", -4, 12, .06f, .6f, Main), P("glow_orb", 0, 32, .5f, 0, Glow), P("diamond", 0, 32, .3f, 0, Accent)}),
        M("bits", Sky, 85, .4f, {R("rect", 0, 0, .14f, .14f, Far), R("rect", 13, 9, .22f, .22f, Far), R("rect", -8, 21, .1f, .1f, Accent)}),
    };
    return p;
}
Plan slaughter() {
    Plan p; p.title = "Midnight"; p.edgeWidth = 1.8f; p.glow = .45f;
    look(p, {Pattern::Marks}, 0, 1, Silhouette::None, {Backdrop::Echo, Backdrop::Stripes});
    p.sections = {
        {0,  pal(0x24405f, 0x0a0e18, {0x05070d, 0x20344c, 0xd2eef4, 0x4c8cc8, 0x16283c, 0xb8dce4, 0x08101a, 0xff7a4a, 0x1a3048, 0x101d2e, 0x3c78b4})},
        {50, pal(0x5c1c24, 0x180608, {0x0b0305, 0x4a1c24, 0xffe0d4, 0xe04848, 0x3c1218, 0xf0c0b4, 0x1a080a, 0x5ad8ff, 0x46141c, 0x2a0b10, 0xc03c3c})},
    };
    mat(p, Cap::None, {{0xd2eef4, 0x20344c, 0x4c7090}, {0xffe0d4, 0x4a1c24, 0xa04038}});
    p.modules = {
        M("squares", Sky, 170, .4f, {R("rect", 0, 0, .3f, .3f, Accent), R("rect", 26, -30, .16f, .16f, Accent)}),
        M("dashes", Sky, 210, .2f, {P("chevron", 0, 0, .22f, 45, Edge), P("chevron", 7, -7, .22f, 45, Edge), P("chevron", 14, -14, .22f, 45, Edge)}),
        M("under_spikes", Ceiling, 34, 0, {R("triangle", 0, 5, .5f, .32f, Shade)}),
    };
    return p;
}
Plan mono() {
    Plan p; p.title = "Monochrome"; p.edgeWidth = 1.6f; p.glow = .25f;
    look(p, {Pattern::Weave}, 4, 2, Silhouette::None, {Backdrop::Cubes});
    p.sections = {
        {0,  pal(0x6c6c70, 0x2a2a2c, {0x111113, 0x5a5a5e, 0xf0f0f0, 0xb8b8bc, 0xc8c8cc, 0x2c2c30, 0x18181a, 0x4cc8ff, 0x7c7c80, 0x58585c, 0xa0a0a4})},
        {50, pal(0x2c2c30, 0x101012, {0x0a0a0b, 0x48484c, 0xffffff, 0x8c8c90, 0x9c9ca0, 0x1c1c1e, 0x0e0e10, 0xff4c4c, 0x3e3e42, 0x202023, 0x6c6c70})},
    };
    mat(p, Cap::None, {{0xf0f0f0, 0x5a5a5e, 0x9c9ca2}, {0xffffff, 0x48484c, 0x58585e}});
    p.modules = {
        M("teeth", Ceiling, 30, 0, {R("triangle", 0, 4, .4f, .27f, Main)}),
    };
    return p;
}

Plan cave() {
    Plan p; p.title = "Crystal Cave";   p.edgeWidth = 2; p.glow = .55f;
    p.texture = 0;
    p.textureOpacity = 1;
    look(p, {Pattern::Rock}, 0, 1, Silhouette::Rocks, {Backdrop::Cavern, Backdrop::Rays});
    p.sections = {
        {0,  pal(0x1a1030, 0x120a24, {0x120b22, 0x6a4f9c, 0xc9a8ff, 0x8a3cff, 0x7a3fd6, 0xb78cff, 0x4a2390, 0xff8af0, 0x2a1a4d, 0x1c1138, 0x7a40ff})},
        {50, pal(0x0c1f36, 0x081527, {0x0a1626, 0x3f7a9c, 0xa8ecff, 0x1fa8ff, 0x2a86d6, 0x8ce0ff, 0x1c5a90, 0x9affd8, 0x14304d, 0x0d2038, 0x2f9cff})},
    };
    mat(p, Cap::Grass, {{0xd060ff, 0x4c1c80, 0x4a2c90}, {0x40e8c8, 0x145c78, 0x1c6088}});
    p.modules = {
        M("crystals", Floor, 150, .25f, {P("glow_orb", 0, 12, 1.3f, 0, Glow), P("crystal_b", 11, 8, .8f), P("crystal_a", -5, 14, 1.15f), P("sparkle", -12, 32, .6f, 0, Accent)}),
        M("small_crystals", Floor, 110, .3f, {P("crystal_b", 0, 7, .7f)}),
        M("ceiling_crystals", Ceiling, 130, .3f, {P("glow_orb", 0, 10, 1.f, 0, Glow), P("crystal_a", 0, 12, 1.f), P("crystal_b", -14, 7, .7f, -10)}),
        M("hanging_chain", Ceiling, 260, .2f, {P("chain_long", 0, 34)}),
        M("veins", Inside, 95, .3f, {P("rune", 0, 0, .8f, 35, Shade), P("dot", 14, 8, .7f, 0, Edge), P("dot", -12, -9, .5f, 0, Edge)}),
        M("dust", Sky, 70, .5f, {P("dot", 0, 0, .35f, 0, Accent), P("sparkle", 30, 40, .5f, 0, Edge)}),
    };
    return p;
}
Plan neon() {
    Plan p; p.title = "Neon Grid"; p.edgeWidth = 2; p.glow = .7f;
    look(p, {Pattern::Nodes, Pattern::Marks}, 1, 1, Silhouette::None, {Backdrop::City, Backdrop::Grid});
    p.sections = {
        {0,  pal(0x0a0618, 0x0a0618, {0x0b0716, 0x2a1c4d, 0x22f0ff, 0x00b4ff, 0x0a5cff, 0x22f0ff, 0x0b2a4d, 0xff2ec8, 0x1c1040, 0x140b30, 0xff1f9c})},
        {50, pal(0x18061a, 0x18061a, {0x140614, 0x4d1c48, 0xff4fd8, 0xff1f9c, 0xc81fff, 0xff4fd8, 0x4d0b3a, 0x22f0ff, 0x3a1040, 0x260b30, 0x3f5cff})},
    };
    mat(p, Cap::Neon, {{0xff2ec8, 0x4a1050, 0x3c1470}, {0x22f0ff, 0x104a70, 0x5c1450}});
    p.modules = {
        M("panel_lights", Inside, 70, .1f, {R("rect", 0, 0, .7f, .12f, Edge), R("rect", 0, -7, .4f, .08f, Shade), P("dot", 15, 0, .5f, 0, Accent)}),
        M("antenna", Floor, 210, .2f, {R("rect", 0, 22, .08f, 1.5f, Main), P("glow_orb", 0, 46, .8f, 0, Glow), P("diamond", 0, 46, .35f, 0, Accent), R("rect", 0, 3, .5f, .2f, Main)}),
        M("under_lights", Ceiling, 120, 0, {R("rect", 0, 3, .8f, .2f, Main), R("fade", 0, 24, .7f, 1.4f, Glow, 0)}),
        M("bracket", Wall, 90, 0, {R("rect", 0, 3, .6f, .2f, Main), P("dot", 0, 8, .6f, 0, Accent)}),
        M("hex_sky", Sky, 230, .4f, {P("hex_ring", 0, 0, 1.4f, 0, Near), P("hex_ring_small", 34, 28, 1.f, 0, Near)}),
    };
    return p;
}
Plan forest() {
    Plan p; p.title = "Forest"; p.texture = 5; p.textureOpacity = .3f; p.edgeWidth = 3; p.glow = .15f;
    look(p, {Pattern::Strata}, 3, 2, Silhouette::Leaves, {Backdrop::Pines, Backdrop::Rays});
    p.sections = {
        {0,  pal(0x5fb8c9, 0x2a5a3a, {0x3a2618, 0x7a5236, 0x6fd45a, 0xc8ff8a, 0x4c8a34, 0x4fb84a, 0x2a7a3c, 0xffd24a, 0x3f8f8f, 0x2c6b5c, 0xe8ffc0})},
        {55, pal(0xd9784a, 0x4a2a30, {0x2e1a1c, 0x6e4038, 0xe0a03c, 0xffc46a, 0xa85a2c, 0xc9822e, 0x8a4a26, 0xff5a4a, 0xa04a48, 0x6a3040, 0xffd890})},
    };
    mat(p, Cap::Grass, {{0x74d850, 0x2c7a38, 0xb8ecd8}, {0xf0a838, 0xa04c20, 0xffd0a0}});
    p.modules = {
        M("bushes", Floor, 130, .25f, {P("bush_c", -9, 12), P("bush_a", 11, 9, .95f)}),
        M("flowers", Floor, 95, .2f, {P("flower", 0, 8, .9f, 0, Main, Accent), P("grass_a", 8, 6, .8f)}),
        M("tree", Floor, 330, .2f, {R("rect", 0, 30, .3f, 2, Texture), P("bush_c", 0, 74, 1.9f), P("bush_a", -22, 58, 1.3f), P("bush_a", 22, 60, 1.3f)}),
        M("vines", Ceiling, 26, .4f, {P("reeds_mid", 0, 7, 1.f)}),
        M("roots", Ceiling, 160, .3f, {P("thorn_b", 0, 14)}),
        M("clouds", Sky, 280, .3f, {P("cloud_a", 0, 40, 1.3f, 0, Light)}),
    };
    return p;
}
Plan ice() {
    Plan p; p.title = "Frozen"; p.texture = 6; p.textureOpacity = .28f; p.edgeWidth = 2.6f; p.glow = .35f;
    look(p, {Pattern::Facets}, 0, 1, Silhouette::Rocks, {Backdrop::Peaks, Backdrop::Clouds});
    p.sections = {
        {0, pal(0x3a7cb8, 0x2a5a90, {0x1c3f66, 0x9ad8ff, 0xf2fdff, 0x7ad4ff, 0x6ab8ec, 0xd6f6ff, 0x5aa8dc, 0xffffff, 0x4f94cc, 0x346fa8, 0xc4f0ff})},
        {55, pal(0x1c2f66, 0x142250, {0x101f44, 0x6a90e0, 0xd8e6ff, 0x5a7aff, 0x4a68d8, 0xb8ccff, 0x3c56b8, 0xa0ffe8, 0x2a4488, 0x1c3068, 0x6affd8})},
    };
    mat(p, Cap::Snow, {{0xffffff, 0xa8dcf8, 0xb4e0ff}, {0xe8f0ff, 0x8098e0, 0x6080c8}});
    p.modules = {
        M("ice_crystals", Floor, 140, .3f, {P("glow_orb", 0, 12, 1.1f, 0, Glow), P("crystal_a", 0, 14, 1.2f), P("crystal_b", 15, 7, .7f)}),
        M("snow", Sky, 38, .6f, {P("dot", 0, 0, .4f, 0, Accent), P("dot", 22, 60, .3f, 0, Accent), P("dot", 8, -50, .35f, 0, Accent)}),
    };
    return p;
}
Plan lava() {
    Plan p; p.title = "Inferno";   p.edgeWidth = 2; p.glow = .65f;
    p.texture = 0;
    p.textureOpacity = 1;
    look(p, {Pattern::Rock}, 0, 1, Silhouette::Thorns, {Backdrop::Peaks});
    p.sections = {
        {0, pal(0x3a0c08, 0x2a0806, {0x140706, 0x8a2c14, 0xffb03c, 0xff4a0c, 0xd83a0c, 0x2c100c, 0xff7a1c, 0xffe07a, 0x5a140c, 0x260a08, 0xff5a14})},
        {60, pal(0x2a0420, 0x1c0318, {0x12040e, 0x7a1a4a, 0xff7ab0, 0xff1c5a, 0xc81448, 0x260a1c, 0xff4a7a, 0xffd0a0, 0x4a0c34, 0x1e0618, 0xff2c6a})},
    };
    mat(p, Cap::Drip, {{0xff7a14, 0x8a1c08, 0xa82c10}, {0xff3c78, 0x700c38, 0x7c1048}});
    p.modules = {
        M("flames", Floor, 150, .25f, {P("glow_orb", 0, 14, 1.5f, 0, Glow), P("fire_big", 0, 16, 1, 0, Edge), P("fire_small", 16, 12, .8f, 0, Accent)}),
        M("thorns", Floor, 120, .3f, {P("thorn_a", 0, 14, 1.1f), P("thorn_small", 15, 8)}),
        M("black_spikes", Ceiling, 55, .4f, {R("triangle", 0, 13, .5f, 1, Main), R("triangle", 10, 8, .35f, .6f, Main)}),
        M("chains", Ceiling, 230, .2f, {P("chain_ornate", 0, 32)}),
        M("embers_inside", Inside, 85, .4f, {P("diamond", 0, 0, .25f, 0, Detail), P("diamond", 13, 7, .15f, 0, Edge)}),
        M("embers", Sky, 45, .6f, {P("diamond", 0, 0, .13f, 0, Edge), P("diamond", 20, 55, .1f, 0, Accent), P("diamond", -8, -60, .16f, 0, Detail)}),
    };
    return p;
}
Plan space() {
    Plan p; p.title = "Deep Space"; p.texture = 0; p.textureOpacity = .22f; p.edgeWidth = 1.8f; p.glow = .6f;
    look(p, {Pattern::Marks, Pattern::Nodes}, 5, 1, Silhouette::Rocks, {Backdrop::Islands});
    p.sections = {
        {0, pal(0x0a0a24, 0x08081c, {0x121230, 0x4a4a8a, 0xe0d8ff, 0x7a5cff, 0x4a3cc0, 0xbcb0ff, 0x3a2c8a, 0xffd86a, 0x2a2060, 0x181640, 0x5a3cff})},
        {55, pal(0x1c0a2c, 0x140820, {0x1e1030, 0x7a3c8a, 0xffd8f4, 0xff5cc8, 0xa03cb0, 0xffb0e8, 0x7a2c70, 0x7affe0, 0x4a1c58, 0x2c1240, 0xff4ab0})},
    };
    mat(p, Cap::Plate, {{0x8a80d8, 0x382c78, 0x2c2468}, {0xe08cd0, 0x642870, 0x581c60}});
    p.modules = {
        M("beacon", Floor, 220, .2f, {R("rect", 0, 12, .1f, .8f, Main), P("glow_orb", 0, 28, .9f, 0, Glow), P("circle", 0, 28, .2f, 0, Accent), P("ring", 0, 28, .4f, 0, Main)}),
        M("asteroid_rocks", Floor, 120, .3f, {P("mounds_mid", 0, 7)}),
        M("alien_plants", Ceiling, 170, .3f, {P("thorn_c", 0, 14), P("dot", 7, 28, .8f, 0, Accent)}),
        M("planet", Sky, 620, .3f, {P("glow_orb", 0, 30, 4, 0, Light), P("circle", 0, 30, 2, 0, Far), P("circle", -13, 42, .45f, 0, Near), P("circle", 20, 15, .3f, 0, Near), Part{"ring", 0, 30, -20, 3.4f, .7f, Near, Near}}),
        M("stars", Sky, 32, .6f, {P("dot", 0, 0, .28f, 0, Edge), P("sparkle", 14, 70, .6f, 0, Edge), P("dot", 20, -70, .2f, 0, Accent)}),
    };
    return p;
}
Plan temple() {
    Plan p; p.title = "Ancient Temple";   p.edgeWidth = 2.2f; p.glow = .3f;
    p.texture = 0;
    p.textureOpacity = 1;
    look(p, {Pattern::Bricks}, 0, 1, Silhouette::Leaves, {Backdrop::Idols});
    p.sections = {
        {0, pal(0xb88a4a, 0x7a5a30, {0x4a3420, 0xa88050, 0xf0d090, 0xffc85a, 0xb08040, 0xd0a868, 0x7a5830, 0x3cd8c0, 0x9a7038, 0x6a4c28, 0xffe8a0})},
        {55, pal(0x1c4a50, 0x12343a, {0x1a3034, 0x4a8080, 0xa8f0d8, 0x3cffc8, 0x2c9a88, 0x70b8a8, 0x2a5c58, 0xffc85a, 0x1a6068, 0x12424a, 0x5affd8})},
    };
    mat(p, Cap::Bricks, {{0xe4c080, 0x8c6434, 0xe8b868}, {0x88d0b8, 0x2c6860, 0x348078}});
    p.modules = {
        M("column", Floor, 230, .1f, {R("rect", 0, 3, 1, .2f, Main), R("rect", 0, 30, .55f, 1.6f, Detail), R("rect", -5, 30, .08f, 1.6f, Main), R("rect", 5, 30, .08f, 1.6f, Main), R("rect", 0, 56, .9f, .2f, Main), P("diamond", 0, 66, .45f, 0, Accent)}),
        M("runes", Inside, 90, .1f, {P("diamond", 0, 0, .5f, 0, Shade), P("diamond", 0, 0, .25f, 0, Accent)}),
        M("weeds", Floor, 65, .4f, {P("grass_b", 0, 4, .9f), P("grass_c", 9, 6, .8f)}),
        M("lamps", Ceiling, 190, .1f, {P("chain", 0, 16), P("glow_orb", 0, 40, 1.1f, 0, Glow), P("diamond", 0, 40, .5f, 0, Accent)}),
        M("dust", Sky, 85, .5f, {P("dot", 0, 0, .3f, 0, Edge), P("dot", 30, 50, .22f, 0, Edge)}),
    };
    return p;
}
Plan machine() {
    Plan p; p.title = "Clockwork";  p.edgeWidth = 2.2f; p.glow = .45f;
    p.texture = 0;
    p.textureOpacity = 1;
    look(p, {Pattern::Panel, Pattern::Bevel}, 5, 1, Silhouette::Spikes, {Backdrop::Clocktower});
    p.sections = {
        {0, pal(0x3c2c20, 0x2a1e16, {0x201812, 0x6a4c30, 0xe0a050, 0xff9a30, 0x7a5028, 0xb07a3c, 0x5a3c20, 0x5ae0ff, 0x5a4028, 0x362618, 0xffb050})},
        {55, pal(0x1a2c38, 0x12202a, {0x101a20, 0x3c5a6a, 0x90d0e0, 0x30b0ff, 0x285870, 0x5a90a4, 0x20404e, 0xffa030, 0x284858, 0x182e3a, 0x50c0ff})},
    };
    mat(p, Cap::Plate, {{0xc88840, 0x6a4420, 0x84582c}, {0x6cacc0, 0x2c5060, 0x34586c}});
    p.modules = {
        M("gears_inside", Inside, 62, .25f, {P("gear_mid", 0, 0, .85f, 0, Shade), P("circle", 0, 0, .15f, 0, Edge)}),
        M("floor_gears", Floor, 170, .2f, {P("gear_big", 0, 14, 1, 0, Detail), P("gear_small", 28, 9, 1, 0, Main)}),
        M("pipe", Floor, 250, .15f, {R("rect", 0, 20, .4f, 1.4f, Main), R("rect", 0, 38, .65f, .25f, Detail), R("rect", 0, 4, .65f, .25f, Detail), P("dot", 0, 22, .8f, 0, Accent)}),
        M("hanging_gears", Ceiling, 180, .2f, {P("chain", 0, 16), P("gear_mid", 0, 42, .9f, 0, Main)}),
    };
    return p;
}
Plan candy() {
    Plan p; p.title = "Candy"; p.texture = 7; p.textureOpacity = .2f; p.edgeWidth = 3.5f; p.glow = .15f;
    look(p, {Pattern::Dots}, 3, 2, Silhouette::None, {Backdrop::Clouds});
    p.sections = {
        {0, pal(0xff9ed0, 0xe070b0, {0xb84a90, 0xffb0e0, 0xffffff, 0xffe0f4, 0xff80c8, 0xff70b8, 0xfff0a0, 0x70e8ff, 0xffb8e0, 0xf080c0, 0xffffff})},
        {55, pal(0x90d8ff, 0x60a8e8, {0x4a70c8, 0xa0c8ff, 0xffffff, 0xd0f0ff, 0x80b0ff, 0x70a0ff, 0xffb0e0, 0xfff080, 0xb0e4ff, 0x78bcf4, 0xffffff})},
    };
    mat(p, Cap::Drip, {{0xfff4fc, 0xffb0dc, 0xffe0f0}, {0xffffff, 0xc0dcff, 0xe4f6ff}});
    p.modules = {
        M("lollipop", Floor, 170, .25f, {R("rect", 0, 16, .1f, 1.1f, Edge), P("circle", 0, 40, .55f, 0, Main), P("spiral_small", 0, 40, 1, 0, Edge)}),
        M("gumdrops", Floor, 80, .3f, {P("mound", 0, 7, .9f, 0, Accent), P("mound_small", 13, 5, .8f, 0, Detail)}),
        M("hearts", Sky, 120, .4f, {P("heart", 0, 0, .6f, -12, Near), P("star", 40, 40, .5f, 10, Near)}),
    };
    return p;
}

Plan eclipse() {
    Plan p; p.title = "Eclipse"; p.edgeWidth = 2; p.glow = .6f;
    look(p, {Pattern::Frames}, 1, 1, Silhouette::Spikes, {Backdrop::Peaks});
    p.sections = {
        {0,  pal(0x2a0306, 0x120103, {0x0c0203, 0x5a0c14, 0xff3a44, 0xff1020, 0x8a1420, 0x160305, 0x4a0a10, 0xffb0a0, 0x3c060c, 0x1c0305, 0xc80c1c})},
        {50, pal(0x1c0a24, 0x0c0410, {0x0a040e, 0x40185a, 0xd86aff, 0xa020ff, 0x5a1c88, 0x120618, 0x34104a, 0xffc0f0, 0x2c1038, 0x14081a, 0x8018d0})},
    };
    mat(p, Cap::None, {{0xff3a44, 0x5a0c14, 0x64101c}, {0xd86aff, 0x40185a, 0x44185c}});
    p.modules = {
        M("sun", Sky, 700, .15f, {P("glow_orb", 0, 40, 4.5f, 0, Light), P("circle", 0, 40, 2.1f, 0, Glow), P("circle", 5, 43, 1.95f, 0, Near)}),
        M("horns", Floor, 210, .2f, {P("glow_orb", 0, 8, 1.1f, 0, Glow), P("thorn_a", -8, 14, 1, -10), P("thorn_a", 9, 13, .9f, 12), P("pike_mid", 0, 15, 1)}),
        M("teeth", Ceiling, 34, .3f, {R("triangle", 0, 7, .4f, .5f, Main), R("triangle", 13, 5, .3f, .35f, Main)}),
        M("ash", Sky, 80, .5f, {P("diamond", 0, 0, .14f, 0, Edge), P("diamond", 24, 40, .1f, 0, Accent)}),
    };
    return p;
}
Plan nightcity() {
    Plan p; p.title = "Night City"; p.edgeWidth = 1.8f; p.glow = .55f;
    look(p, {Pattern::Glass, Pattern::Hatch}, 1, 1, Silhouette::None, {Backdrop::City});
    p.sections = {
        {0,  pal(0x4c1880, 0x0c0618, {0x090512, 0x2a1450, 0x46e6ff, 0x18a0ff, 0x243c78, 0x1a0c34, 0x0e0620, 0xffd24a, 0x38106a, 0x1a0838, 0xb040ff})},
        {50, pal(0x7a1c50, 0x180614, {0x10040e, 0x50143c, 0xffa04a, 0xff5c30, 0x702850, 0x340c28, 0x1c0616, 0x5af0ff, 0x5c143e, 0x2c0a22, 0xff5a80})},
    };
    mat(p, Cap::Neon, {{0xffd24a, 0x5c3c70, 0xb0409c}, {0x5af0ff, 0x5c3050, 0xe06850}});
    p.modules = {
        M("moon", Sky, 800, .1f, {P("glow_orb", 0, 60, 4, 0, Light), P("circle", 0, 60, 1.8f, 0, Shade), P("circle", -14, 68, .4f, 0, Near), P("circle", 16, 50, .3f, 0, Near)}),
        M("street_lamp", Floor, 200, .1f, {R("rect", 0, 22, .1f, 1.5f, Main), R("rect", 6, 44, .5f, .1f, Main), P("glow_orb", 12, 38, .9f, 0, Glow), R("rect", 12, 41, .25f, .12f, Accent)}),
        M("grass", Floor, 26, .4f, {P("reeds_small", 0, 5, .9f, 0, Edge)}),
        M("sign", Ceiling, 230, .1f, {R("rect", -10, 6, .05f, .4f, Main), R("rect", 10, 6, .05f, .4f, Main), R("rect", 0, 18, 1.1f, .5f, Main), R("rect", 0, 18, .8f, .08f, Accent)}),
    };
    return p;
}
Plan blueprint() {
    Plan p; p.title = "Blueprint"; p.edgeWidth = 1.6f; p.glow = .12f;
    look(p, {Pattern::Hatch, Pattern::Plain}, 1, 1, Silhouette::None, {Backdrop::Grid, Backdrop::Triangles});
    p.sections = {
        {0,  pal(0x1450a0, 0x0e3c7c, {0x0f438a, 0x2c6cc0, 0xf4faff, 0xa0d0ff, 0x6ca6e8, 0xe4f2ff, 0x3c78c8, 0xffe070, 0x2a66b8, 0x1a58aa, 0x3a80d8})},
        {50, pal(0x14705c, 0x0e5446, {0x0f5e4c, 0x2c9078, 0xf4fffa, 0xa0ffd8, 0x6cd0b0, 0xe4fff4, 0x3ca084, 0xffe070, 0x2a8a70, 0x1a7660, 0x3ab890})},
    };
    mat(p, Cap::None, {{0xf4faff, 0x2c6cc0, 0x2c70c4}, {0xf4fffa, 0x2c9078, 0x2c9078}});
    p.modules = {
        M("measure", Floor, 230, .05f, {R("rect", 0, 20, 1.8f, .04f, Main), R("rect", -27, 20, .04f, .4f, Main), R("rect", 27, 20, .04f, .4f, Main), P("mini_x", 0, 28, .9f, 0, Accent)}),
        M("compass", Sky, 330, .2f, {P("ring", 0, 0, 1.3f, 0, Far), R("rect", 0, 0, 2.8f, .04f, Far), R("rect", 0, 0, .04f, 2.8f, Far)}),
        M("notes", Sky, 130, .3f, {P("mini_x", 0, 0, .9f, 0, Far), R("rect", 22, 10, .6f, .05f, Far), R("rect", 18, 4, .35f, .05f, Far)}),
        M("bracket", Ceiling, 190, .1f, {R("rect", 0, 10, .04f, .7f, Main), P("square_frame", 0, 26, .28f, 45, Main)}),
    };
    return p;
}
Plan core() {
    Plan p; p.title = "Core"; p.edgeWidth = 1.8f; p.glow = .18f;
    look(p, {Pattern::Maze}, 0, 1, Silhouette::None, {Backdrop::Rings, Backdrop::Columns});
    p.sections = {
        {0,  pal(0x05060c, 0x030408, {0x020204, 0x1c1c24, 0xf6f8ff, 0x7088b0, 0x8890a8, 0xd8dcf0, 0x101018, 0xff50c8, 0x186878, 0x0c3440, 0x2c4c80})},
        {50, pal(0x0c050c, 0x060306, {0x030203, 0x241c24, 0xfff6fc, 0xb07090, 0xa88898, 0xf0d8e4, 0x181018, 0x50ffb0, 0x5c2478, 0x301240, 0x70306c})},
    };
    mat(p, Cap::None, {{0xf6f8ff, 0x303040, 0x143c58}, {0xfff6fc, 0x3c2c3c, 0x3c1850}});
    p.modules = {
        M("pixels", Sky, 100, .4f, {R("rect", 0, 0, .2f, .2f, Far), R("rect", 10, 10, .12f, .12f, Accent), R("rect", -14, 22, .3f, .3f, Near)}),
        M("stubs", Floor, 120, .2f, {R("rect", 0, 5, .12f, .35f, Edge), R("rect", 7, 3, .12f, .2f, Edge), R("rect", -7, 3, .12f, .2f, Edge)}),
        M("drops", Ceiling, 140, .2f, {R("rect", 0, 9, .05f, .6f, Edge), P("square_frame", 0, 22, .2f, 0, Edge)}),
    };
    return p;
}
Plan lowpoly() {
    Plan p; p.title = "Low Poly"; p.textureOpacity = .6f; p.edgeWidth = 2; p.glow = .35f;
    look(p, {Pattern::Facets}, 0, 1, Silhouette::None, {Backdrop::Peaks, Backdrop::Shards});
    p.sections = {
        {0,  pal(0x3a2468, 0x1e1240, {0x2c1c58, 0x50369a, 0xe8d0ff, 0x9a5cff, 0x6c48c0, 0x8c64e0, 0x4a2c90, 0x6affe8, 0x4c3088, 0x5e3ea4, 0x8a50e8})},
        {50, pal(0x1c5068, 0x0e2c3c, {0x143c50, 0x2c7c98, 0xd0fcff, 0x40d0ff, 0x3498b8, 0x58c4dc, 0x206480, 0xffb060, 0x286c88, 0x3884a0, 0x40b0e0})},
    };
    mat(p, Cap::None, {{0xe8d0ff, 0x50369a, 0xb070d8}, {0xd0fcff, 0x2c7c98, 0x60b0b8}});
    p.modules = {
        M("gems", Floor, 140, .3f, {P("glow_orb", 0, 10, 1.1f, 0, Glow), P("crystal_a", 0, 14, 1.1f, 0, Main, Edge), P("crystal_b", 16, 8, .7f, 0, Main, Edge)}),
        M("hanging_gems", Ceiling, 170, .3f, {P("crystal_b", 0, 9, .9f, 0, Main, Edge)}),
        M("splinters", Sky, 90, .5f, {P("triangle", 0, 0, .3f, 25, Main), P("triangle", 26, 30, .18f, 200, Accent), P("triangle", -18, -26, .22f, 110, Near)}),
    };
    return p;
}
Plan moonlit() {
    Plan p; p.title = "Moonlit"; p.edgeWidth = 2.2f; p.glow = .45f;
    look(p, {Pattern::Frames, Pattern::Plain}, 1, 1, Silhouette::None, {Backdrop::Clouds});
    p.sections = {
        {0,  pal(0x2c2470, 0x5a2860, {0x240c30, 0x5c2050, 0xff8ac8, 0xff50a8, 0x7a2c68, 0xc05898, 0x3c1444, 0xffe890, 0x6c3480, 0x9a4488, 0xd070d0})},
        {55, pal(0x14305c, 0x1c4a70, {0x0c1c38, 0x204c78, 0x9ad8ff, 0x4aa0ff, 0x2c5c90, 0x5890c8, 0x143050, 0xfff0a0, 0x2c5890, 0x3c78a8, 0x70b0f0})},
    };
    mat(p, Cap::Grass, {{0xe868b0, 0x7c2c70, 0x9c4c98}, {0x68c0f0, 0x24588c, 0x3c78a8}});
    p.modules = {
        M("moon", Sky, 640, .1f, {P("glow_orb", 0, 30, 5, 0, Light), P("circle", 0, 30, 2.4f, 0, Far), P("circle", -20, 44, .5f, 0, Near), P("circle", 18, 16, .7f, 0, Near), P("circle", 22, 52, .25f, 0, Near)}),
        M("stars", Sky, 60, .5f, {P("star", 0, 20, .22f, 12, Accent), P("dot", 26, 60, .3f, 0, Accent), P("dot", -20, 0, .22f, 0, Edge)}),
        M("lantern", Ceiling, 200, .1f, {P("chain", 0, 16, .9f, 0, Detail), P("glow_orb", 0, 40, 1, 0, Glow), P("star", 0, 40, .5f, 0, Accent)}),
    };
    return p;
}
Plan golden() {
    Plan p; p.title = "Golden Hour"; p.edgeWidth = 3; p.glow = .3f;
    look(p, {Pattern::Ribs, Pattern::Plain}, 0, 2, Silhouette::Leaves, {Backdrop::Pines, Backdrop::Rays});
    p.sections = {
        {0,  pal(0xf09018, 0x7a3c08, {0x5a2c08, 0x90500c, 0xfff0c0, 0xffd860, 0x8a4c10, 0x6a340a, 0xffe090, 0xfff8e0, 0xf8a838, 0xe08414, 0xfff0a0})},
        {55, pal(0xe86048, 0x701c28, {0x541420, 0x8c2c38, 0xffe0cc, 0xffa880, 0x842c38, 0x64182a, 0xffc0a0, 0xfff4d0, 0xf07c60, 0xd8503c, 0xffd0a0})},
    };
    mat(p, Cap::Leaves, {{0xffd070, 0xa0580c, 0xffc858}, {0xffb498, 0xa03840, 0xffa888}});
    p.modules = {
        M("sun", Sky, 620, .1f, {P("glow_orb", 0, 40, 5, 0, Light), P("toothed_ring", 0, 40, 2, 0, Far), P("circle", 0, 40, 1.4f, 0, Edge)}),
        M("cogs", Floor, 220, .2f, {P("wheel_big", 0, 9, 1.1f, 0, Main), P("circle", 0, 9, .25f, 0, Edge)}),
        M("fringe", Ceiling, 24, .3f, {R("triangle", 0, 6, .36f, .42f, Main)}),
        M("reeds", Floor, 60, .35f, {P("reeds_mid", 0, 7, 1), P("reeds_small", 8, 5)}),
    };
    return p;
}
Plan abyss() {
    Plan p; p.title = "Abyss"; p.edgeWidth = 2; p.glow = .4f; p.texture = 7; p.textureOpacity = .25f;
    look(p, {Pattern::Scales}, 0, 1, Silhouette::Rocks, {Backdrop::Cavern, Backdrop::Rays});
    p.sections = {
        {0,  pal(0x0c5c74, 0x06303e, {0x07303c, 0x18647c, 0xa8fff4, 0x30d8e0, 0x187890, 0x1c8090, 0x0c4858, 0xff9a70, 0x10687e, 0x0a4a5c, 0x50e8f0})},
        {55, pal(0x142c60, 0x0a1838, {0x0a1a38, 0x204880, 0xb8d0ff, 0x4878ff, 0x203c80, 0x2c509c, 0x102450, 0x60ffc0, 0x1a3870, 0x10264e, 0x5088ff})},
    };
    mat(p, Cap::Grass, {{0x40d8b8, 0x10687c, 0x1c8898}, {0x58a8ff, 0x1c3c88, 0x24509c}});
    p.modules = {
        M("coral", Floor, 170, .3f, {P("glow_orb", 0, 10, 1, 0, Glow), P("thorn_c", 0, 14, 1.1f, 0, Accent), P("thorn_small", 12, 8, 1, 10, Accent), P("mound_small", -10, 5, 1, 0, Main)}),
        M("seaweed", Floor, 44, .4f, {P("reeds_big", 0, 14, .95f), P("reeds_mid", 10, 7, 1)}),
        M("bubbles", Sky, 75, .5f, {P("ring", 0, 0, .24f, 0, Edge), P("ring", 14, 26, .14f, 0, Edge), P("ring", -8, 44, .1f, 0, Edge)}),
        M("kelp", Ceiling, 60, .4f, {P("reeds_mid", 0, 7, 1.1f)}),
    };
    return p;
}
Plan hive() {
    Plan p; p.title = "Hive"; p.edgeWidth = 2.4f; p.glow = .5f;
    look(p, {Pattern::Nodes}, 1, 1, Silhouette::None, {Backdrop::Hexes});
    p.sections = {
        {0,  pal(0x5c3404, 0x2a1602, {0x1c0f02, 0x70460a, 0xffc830, 0xffa010, 0x9a6410, 0x3c2204, 0x7a4c08, 0xfff0b0, 0x8a540a, 0x6e4006, 0xffa820})},
        {50, pal(0x182c1c, 0x0a140c, {0x08120a, 0x2c5c30, 0xa8ff60, 0x50ff40, 0x34783c, 0x122c18, 0x245030, 0xffe860, 0x24502c, 0x1a3c20, 0x50e050})},
    };
    mat(p, Cap::Drip, {{0xffb818, 0x9a5c04, 0xb87010}, {0x90f048, 0x2c6c2c, 0x34743c}});
    p.modules = {
        M("comb", Floor, 170, .15f, {P("glow_orb", 0, 10, 1.1f, 0, Glow), P("hexagon", 0, 11, .8f, 0, Main), P("hex_ring_small", 0, 11, 1.1f, 0, Edge), P("hexagon", 19, 7, .5f, 0, Main)}),
        M("pollen", Sky, 60, .5f, {P("dot", 0, 0, .35f, 0, Accent), P("dot", 20, 30, .22f, 0, Edge)}),
        M("cells", Sky, 300, .3f, {P("glow_orb", 0, 0, 1.6f, 0, Light), P("hexagon", 0, 0, 1.3f, 0, Near), P("hex_ring_small", 0, 0, 1.5f, 0, Edge)}),
    };
    return p;
}
Plan castle() {
    Plan p; p.title = "Castle";   p.edgeWidth = 2.6f; p.glow = .2f;
    p.texture = 0;
    p.textureOpacity = 1;
    look(p, {Pattern::Bricks}, 0, 2, Silhouette::None, {Backdrop::Bricks, Backdrop::Clouds});
    p.sections = {
        {0,  pal(0x1c50b0, 0x14161c, {0x24262e, 0x6a6e7c, 0xf4f6ff, 0x90b8ff, 0x4c505e, 0x1a1c22, 0x3c404c, 0xffc040, 0x2a62c4, 0x2058b8, 0x70a8ff})},
        {55, pal(0x583018, 0x1a1210, {0x2c2220, 0x7a6458, 0xfff0dc, 0xffb060, 0x5a463c, 0x201816, 0x4a3a32, 0x60c8ff, 0x6c4024, 0x60381e, 0xffa050})},
    };
    mat(p, Cap::Bricks, {{0xa4acc0, 0x545a6c, 0x6c9ce8}, {0xc8a890, 0x6c5040, 0xb87844}});
    p.modules = {
        M("torch", Wall, 130, .1f, {R("rect", 0, 5, .12f, .4f, Detail), P("glow_orb", 0, 14, 1.1f, 0, Glow), P("diamond", 0, 14, .3f, 0, Accent)}),
        M("banner", Ceiling, 210, .1f, {R("rect", 0, 2, .8f, .12f, Main), R("rect", 0, 17, .6f, 1, Accent), P("diamond", 0, 32, .55f, 0, Accent), P("diamond", 0, 18, .25f, 0, Main)}),
        M("flag", Floor, 270, .1f, {R("rect", 0, 26, .07f, 1.7f, Main), R("rect", 9, 44, .6f, .4f, Accent)}),
        M("keep", Background, 330, .25f, {R("rect", 0, 75, 3, 5, Near), R("rect", -36, 152, .7f, .7f, Near), R("rect", 0, 152, .7f, .7f, Near), R("rect", 36, 152, .7f, .7f, Near), R("rect", 0, 100, .5f, 1, Far)}),
    };
    return p;
}
Plan toxiclab() {
    Plan p; p.title = "Toxic Lab"; p.edgeWidth = 2; p.glow = .6f;
    look(p, {Pattern::Panel}, 5, 1, Silhouette::None, {Backdrop::Lab});
    p.sections = {
        {0,  pal(0x0c2412, 0x061008, {0x061008, 0x1c5024, 0x80ff50, 0x30ff30, 0x1c6428, 0x143c1c, 0x0a2010, 0xe8ff40, 0x184a24, 0x103418, 0x30d040})},
        {50, pal(0x201030, 0x0e0616, {0x0e0616, 0x482468, 0xd080ff, 0xa040ff, 0x5c2c84, 0x34184c, 0x1c0c2a, 0x60ff80, 0x3c1c58, 0x2a143e, 0x9040e0})},
    };
    mat(p, Cap::Drip, {{0x70ff30, 0x1c7020, 0x1c5c24}, {0xc060ff, 0x501c80, 0x4c2070}});
    p.modules = {
        M("tank", Floor, 240, .1f, {R("rect", 0, 3, 1, .2f, Main), R("rect", 0, 24, .75f, 1.2f, Detail), P("glow_orb", 0, 22, 1.4f, 0, Glow), R("rect", 0, 18, .6f, .7f, Glow), P("dot", -4, 22, .5f, 0, Accent), P("dot", 5, 30, .35f, 0, Accent), R("rect", 0, 44, 1, .2f, Main)}),
        M("valve", Wall, 150, .1f, {R("rect", 0, 4, .2f, .3f, Main), P("wheel_small", 0, 12, .8f, 0, Main)}),
        M("fumes", Sky, 110, .5f, {P("ring", 0, 0, .18f, 0, Edge), P("dot", 12, 24, .5f, 0, Accent)}),
    };
    return p;
}
Plan rosegarden() {
    Plan p; p.title = "Rose Garden"; p.edgeWidth = 2.8f; p.glow = .25f;
    look(p, {Pattern::Frames, Pattern::Hatch}, 3, 1, Silhouette::None, {Backdrop::Clouds, Backdrop::Hexes});
    p.sections = {
        {0,  pal(0xa86c94, 0x5a2c4c, {0x3c1c34, 0x7c4468, 0xffd8ec, 0xffa0d0, 0x8c5078, 0x6cb880, 0x3c7858, 0xff6090, 0xb87ca4, 0x98587f, 0xffd0e8})},
        {55, pal(0x7080b8, 0x2c3868, {0x202848, 0x4c5c90, 0xdce8ff, 0xa0b8ff, 0x5c6ca0, 0x70b8a0, 0x386c6c, 0xffa060, 0x8090c4, 0x6070a4, 0xd0dcff})},
    };
    mat(p, Cap::Leaves, {{0x78d088, 0x34705c, 0xe8b0cc}, {0x80ccb8, 0x346878, 0xb0bce8}});
    p.modules = {
        M("roses", Floor, 90, .25f, {P("thorn_b", 0, 13, .9f, 0, Main), P("flower", 0, 28, .9f, 0, Accent, Edge), P("grass_a", 9, 6, .8f)}),
        M("ivy", Ceiling, 34, .4f, {P("reeds_mid", 0, 7, 1.1f), P("dot", 3, 15, .5f, 0, Accent)}),
        M("bush", Floor, 160, .25f, {P("bush_c", 0, 12, 1, 0, Main, Detail), P("dot", -6, 16, .8f, 0, Accent), P("dot", 7, 11, .8f, 0, Accent)}),
        M("petals", Sky, 70, .5f, {P("heart", 0, 0, .18f, 30, Edge), P("heart", 24, 34, .13f, -40, Accent)}),
    };
    return p;
}
Plan storm() {
    Plan p; p.title = "Storm"; p.edgeWidth = 1.8f; p.glow = .5f;
    look(p, {Pattern::Facets, Pattern::Truss}, 0, 1, Silhouette::Spikes, {Backdrop::Peaks, Backdrop::Rays});
    p.textureOpacity = .35f;
    p.sections = {
        {0,  pal(0x283440, 0x10161c, {0x10161c, 0x34485a, 0xe0f4ff, 0x70b0e0, 0x3c5468, 0x202c38, 0x182028, 0xfff080, 0x34444f, 0x222e38, 0x88b8d8})},
        {50, pal(0x302848, 0x141020, {0x141020, 0x484068, 0xf0e8ff, 0x9070f0, 0x504878, 0x2c2444, 0x1e1830, 0xfff080, 0x403660, 0x2a2440, 0xa088f0})},
    };
    mat(p, Cap::Bricks, {{0xa0b4c4, 0x48586a, 0x587084}, {0xa898d0, 0x504478, 0x645490}});
    p.modules = {
        M("bolt", Sky, 420, .2f, {P("glow_orb", 0, 40, 3, 0, Light), R("rect", 8, 66, .12f, 1.1f, Accent, 25), R("rect", 3, 44, .1f, .8f, Accent, -35), R("rect", -2, 22, .12f, 1.1f, Accent, 25)}),
        M("clouds", Sky, 260, .3f, {P("cloud_b", 0, 60, 1.6f, 0, Near), P("cloud_a", 50, 74, 1.3f, 0, Far)}),
        M("rain", Sky, 26, .3f, {R("rect", 0, 0, .04f, .7f, Edge, 14), R("rect", 14, 50, .04f, .5f, Edge, 14), R("rect", 5, -60, .04f, .6f, Edge, 14)}),
        M("rod", Floor, 260, .15f, {R("rect", 0, 22, .08f, 1.5f, Edge), P("dot", 0, 46, .8f, 0, Accent), R("rect", 0, 3, .6f, .2f, Main)}),
        M("roots", Ceiling, 110, .4f, {P("thorn_c", 0, 14)}),
    };
    return p;
}
Plan retro() {
    Plan p; p.title = "Retro Wave"; p.edgeWidth = 2; p.glow = .7f;
    look(p, {Pattern::Checker, Pattern::Hatch}, 1, 1, Silhouette::None, {Backdrop::Grid});
    p.sections = {
        {0,  pal(0x341054, 0x140424, {0x12041e, 0x501868, 0xff60d0, 0xff20a8, 0x702088, 0x401060, 0x200834, 0x40f0ff, 0x6c1c80, 0x240a3e, 0xff4090})},
        {50, pal(0x0c3058, 0x061428, {0x06101e, 0x185880, 0x50f0ff, 0x10c0ff, 0x186c98, 0x0c3c60, 0x082034, 0xff70c0, 0x1c6090, 0x0a2440, 0x20b0ff})},
    };
    mat(p, Cap::Neon, {{0x40f0ff, 0x4c2080, 0x9c2890}, {0xff70c0, 0x205080, 0x1c78a8}});
    p.modules = {
        M("sunset", Sky, 660, .1f, {P("glow_orb", 0, 20, 5, 0, Light), P("circle", 0, 20, 2.6f, 0, Accent), R("rect", 0, 20, 4.4f, .1f, Near), R("rect", 0, 8, 4.4f, .16f, Near), R("rect", 0, -6, 4.4f, .22f, Near), R("rect", 0, -22, 4.4f, .3f, Near)}),
        M("palm", Floor, 300, .15f, {R("rect", 0, 22, .12f, 1.5f, Main), P("thorn_c", -9, 48, 1, -70), P("thorn_c", 9, 48, 1, 70), P("thorn_c", 0, 54, .9f, 0)}),
        M("pyramids", Background, 240, .3f, {R("triangle", 0, 60, 6, 4, Near), R("triangle", 70, 38, 4, 2.6f, Near)}),
        M("shapes", Sky, 150, .4f, {P("mini_triangle", 0, 0, 1.6f, 20, Edge), P("mini_x", 30, 30, 1.3f, 0, Accent), P("ring", -20, 40, .2f, 0, Edge)}),
        M("lights", Ceiling, 110, 0, {R("rect", 0, 2, .8f, .12f, Edge), R("fade", 0, 20, .7f, 1.2f, Glow, 0)}),
    };
    return p;
}
Plan desert() {
    Plan p; p.title = "Desert"; p.texture = 6; p.textureOpacity = .25f; p.edgeWidth = 2.6f; p.glow = .2f;
    look(p, {Pattern::Strata}, 0, 2, Silhouette::None, {Backdrop::Rays});
    p.sections = {
        {0,  pal(0xd87850, 0x8a4428, {0x6c301c, 0xb0603c, 0xffdca0, 0xffb870, 0x9c5030, 0x487850, 0x305c40, 0xfff0c0, 0xc0603c, 0x9a482c, 0xffd890})},
        {55, pal(0x30386c, 0x281c3c, {0x20162c, 0x4c3858, 0xc8b8f0, 0x8088e0, 0x483858, 0x38606c, 0x244450, 0xffe8a0, 0x404078, 0x342c58, 0xa0a8f0})},
    };
    mat(p, Cap::Snow, {{0xffd890, 0xe0a060, 0xf4ac70}, {0xd8c8f0, 0x7868a0, 0x64609c}});
    p.modules = {
        M("cactus", Floor, 210, .25f, {R("rect", 0, 18, .3f, 1.2f, Main), P("circle", 0, 36, .18f, 0, Main), R("rect", -9, 20, .4f, .2f, Main), R("rect", -13, 26, .2f, .6f, Main), R("rect", 9, 14, .4f, .2f, Main), R("rect", 13, 21, .2f, .6f, Main), P("flower", 0, 41, .5f, 0, Accent, Edge)}),
        M("stones", Floor, 95, .3f, {P("mounds_mid", 0, 6, .9f, 0, Shade), P("mound_small", 15, 5, .8f, 0, Texture)}),
        M("dry_grass", Floor, 55, .4f, {P("reeds_small", 0, 5, 1, 0, Edge)}),
        M("sun", Sky, 700, .1f, {P("glow_orb", 0, 40, 4.5f, 0, Light), P("circle", 0, 40, 1.5f, 0, Edge)}),
        M("mesa", Background, 260, .3f, {P("steps_big", 0, 60, 2.6f, 0, Far), R("rect", 0, 45, 4, 3, Far), R("rect", 0, 90, 3, .5f, Far)}),
        M("dunes", Background, 150, .3f, {P("hills_wide", 0, 26, 2, 0, Near), R("rect", 0, 6, 8, .4f, Near)}),
    };
    return p;
}

Plan islands() {
    Plan p; p.title = "Sky Islands"; p.edgeWidth = 2.4f; p.glow = .2f; p.textureOpacity = .4f;
    look(p, {Pattern::Strata}, 3, 1, Silhouette::None, {Backdrop::Islands, Backdrop::Clouds});
    p.sections = {
        {0,  pal(0x58b0f0, 0x3c80c0, {0x6c4a3c, 0x9a6c50, 0xfff4d0, 0xfff0b0, 0xa87858, 0x58b848, 0x347c48, 0xff6c7c, 0x70a8d8, 0x4c80b8, 0xffffff, 0x3c2838})},
        {55, pal(0xf08c90, 0xb05878, {0x4c2c50, 0x744468, 0xffe8d0, 0xffd090, 0x8c5078, 0xe8a048, 0xa85c48, 0x60e8e0, 0xd87890, 0xa85480, 0xffe8c0, 0x2c1838})},
    };
    mat(p, Cap::Grass, {{0x80e050, 0x3c9048, 0xc8ecff}, {0xffb850, 0xb85c50, 0xffd0b8}});
    p.modules = {
        M("tree", Floor, 260, .3f, {R("rect", 0, 14, .28f, 1.9f, Texture), P("cloud_a", 0, 42, .85f, 0, Detail), P("circle", -9, 38, .5f, 0, Main), P("circle", 9, 40, .56f, 0, Main), P("circle", 0, 50, .6f, 0, CapTop)}),
        M("flowers", Floor, 90, .35f, {P("flower", 0, 8, .8f, 0, Main, Accent), P("flower", 11, 6, .6f, 0, Main, Edge)}),
        M("roots", Ceiling, 120, .4f, {P("thorn_small", 0, 8, .9f, 0, CapDark), R("rect", 9, 8, .06f, 1, CapDark)}),
        M("birds", Sky, 260, .4f, {P("chevron", 0, 0, .13f, -90, Edge), P("chevron", 13, 6, .1f, -90, Edge)}),
    };
    return p;
}
Plan aurora() {
    Plan p; p.title = "Aurora"; p.edgeWidth = 2; p.glow = .4f;
    look(p, {Pattern::Facets, Pattern::Plain}, 0, 1, Silhouette::None, {Backdrop::Aurora, Backdrop::Pines});
    p.sections = {
        {0,  pal(0x081c40, 0x061228, {0x0c1c34, 0x1c3c5c, 0xc8fff0, 0x30ffb8, 0x1c5c78, 0x3c8c98, 0x144050, 0xff80d8, 0x103850, 0x08203a, 0x28f0a0})},
        {50, pal(0x201048, 0x100828, {0x180c34, 0x3c2068, 0xf0d8ff, 0xc060ff, 0x50308c, 0x7c50b8, 0x34206c, 0x60ffd0, 0x301c60, 0x1c1040, 0xb840ff})},
    };
    mat(p, Cap::Snow, {{0xe4fcff, 0x5c98b0, 0x1c5870}, {0xf4e8ff, 0x7c60b0, 0x4c2c80}});
    p.modules = {
        M("crystals", Floor, 190, .3f, {P("glow_orb", 0, 12, 1.2f, 0, Glow), P("crystal_a", 0, 13, 1, 0, Main, Edge), P("crystal_b", 14, 7, .6f, 0, Main, Edge)}),
        M("stars", Sky, 44, .6f, {P("dot", 0, 40, .24f, 0, Edge), P("sparkle", 22, 80, .4f, 0, Edge), P("dot", -10, 0, .16f, 0, Accent)}),
        M("lantern", Ceiling, 230, .1f, {R("rect", 0, 9, .05f, 1.2f, Main), P("glow_orb", 0, 22, .9f, 0, Glow), P("diamond", 0, 22, .36f, 0, Accent)}),
    };
    return p;
}
Plan pixel() {
    Plan p; p.title = "Pixel World"; p.edgeWidth = 2.5f; p.glow = .1f; p.textureOpacity = .45f;
    look(p, {Pattern::Checker, Pattern::Tiles}, 3, 2, Silhouette::None, {Backdrop::Blocks});
    p.sections = {
        {0,  pal(0x5c94f0, 0x3c64b8, {0x7c4c2c, 0x94603c, 0xffffff, 0xe0f0ff, 0xa87048, 0x48b030, 0x2c7c2c, 0xffd838, 0x74a8f8, 0x4c80dc, 0xffffff, 0x3c2014})},
        {50, pal(0x2c2048, 0x181028, {0x40405c, 0x54547c, 0xffffff, 0xff9040, 0x64648c, 0x8c5cc8, 0x583890, 0xff6038, 0x3c2c60, 0x241838, 0xff8040, 0x100c1c})},
    };
    mat(p, Cap::Blocky, {{0x64d040, 0x38902c, 0xb0d4ff}, {0xb070f0, 0x643ca0, 0x5c3c80}});
    p.modules = {
        M("pixel_cloud", Sky, 250, .3f, {R("rect", 0, 60, 4, .8f, Edge), R("rect", -6, 70, 2, .8f, Edge), R("rect", 10, 72, 1.2f, .8f, Edge), R("rect", 0, 53, 3.4f, .3f, Haze)}),
        M("pixel_tree", Floor, 270, .2f, {R("rect", 0, 15, .5f, 2, Texture), R("rect", 0, 42, 2.4f, 1.6f, Detail), R("rect", 0, 56, 1.4f, .6f, Main), R("rect", -8, 46, .8f, .8f, Main), R("rect", 10, 38, .5f, .5f, Main)}),
        M("pixel_flower", Floor, 95, .3f, {R("rect", 0, 4, .16f, .6f, Detail), R("rect", 0, 10, .5f, .5f, Accent), R("rect", 0, 10, .16f, .16f, Edge)}),
        M("coins", Sky, 210, .4f, {R("rect", 0, 0, .6f, .8f, Accent), R("rect", 0, 0, .2f, .45f, Edge)}),
        M("hills", Background, 210, .3f, {R("rect", 0, 30, 10, 4, Near), R("rect", 0, 66, 7, .9f, Near), R("rect", 5, 80, 4, .9f, Near), R("rect", 0, 73, 7, .2f, Far)}),
    };
    return p;
}
Plan harbor() {
    Plan p; p.title = "Pirate Cove"; p.edgeWidth = 2.2f; p.glow = .25f; p.textureOpacity = .5f;
    look(p, {Pattern::Planks}, 3, 1, Silhouette::None, {Backdrop::Clouds, Backdrop::Sea});
    p.sections = {
        {0,  pal(0x1c84a8, 0x0c4860, {0x4c2c1c, 0x84583c, 0xffe8b8, 0xffd078, 0x94603c, 0x70482c, 0x3c2418, 0xffc030, 0x2c98b4, 0x0c587c, 0xd0fff0, 0x20100c})},
        {55, pal(0x34285c, 0x181434, {0x2c1c28, 0x5c3c40, 0xffc890, 0xff9848, 0x643c3c, 0x503030, 0x281820, 0x58f0c8, 0x483470, 0x201c44, 0xff9c60, 0x100810})},
    };
    mat(p, Cap::Planks, {{0xd09858, 0x5c381c, 0x8cdcd8}, {0xa87058, 0x402428, 0x8c4c78}});
    p.modules = {
        M("barrels", Floor, 170, .3f, {R("rect", 0, 10, 1, 1.35f, Main), R("rect", 0, 5, 1.06f, .14f, Accent), R("rect", 0, 15, 1.06f, .14f, Accent), R("rect", 16, 7, .7f, .95f, Detail), R("rect", 16, 7, .74f, .12f, Accent)}),
        M("mast", Floor, 340, .2f, {R("rect", 0, 36, .16f, 4.8f, Main), R("rect", 11, 52, 1.3f, 1.4f, Edge), R("rect", 9, 34, 1, .8f, Edge), R("rect", 5, 70, .7f, .3f, Accent)}),
        M("lantern", Ceiling, 170, .1f, {P("chain", 0, 16, .9f, 0, Detail), P("glow_orb", 0, 38, 1.1f, 0, Glow), R("rect", 0, 38, .5f, .65f, Accent), R("rect", 0, 44, .7f, .14f, Main)}),
        M("ropes", Ceiling, 75, .4f, {R("rect", 0, 9, .07f, 1.2f, Shade), P("circle", 0, 19, .08f, 0, Shade)}),
        M("gulls", Sky, 280, .4f, {P("chevron", 0, 60, .13f, -90, Edge), P("chevron", 16, 68, .1f, -90, Edge)}),
    };
    return p;
}
Plan reactor() {
    Plan p; p.title = "Reactor"; p.edgeWidth = 2; p.glow = .65f;
    look(p, {Pattern::Panels, Pattern::Glass}, 5, 1, Silhouette::None, {Backdrop::Nuclear});
    p.sections = {
        {0,  pal(0x0c2c38, 0x06161c, {0x0c1c24, 0x24505c, 0xffb050, 0xff7818, 0x2c5c68, 0x38606c, 0x183038, 0xff5020, 0x144450, 0x0a2a34, 0x18b8c8})},
        {50, pal(0x34101c, 0x18080e, {0x200c14, 0x60283c, 0x70f8ff, 0x18c8ff, 0x74304c, 0x643048, 0x341824, 0x50ffd8, 0x501c30, 0x30101e, 0xff3860})},
    };
    mat(p, Cap::Plate, {{0x64909c, 0x28444c, 0x1c6470}, {0xa85870, 0x50243a, 0x802444}});
    p.modules = {
        M("core", Floor, 280, .2f, {P("glow_orb", 0, 24, 2, 0, Glow), R("rect", 0, 3, 2, .4f, Main), R("rect", 0, 24, .9f, 2.4f, Detail), R("rect", 0, 24, .5f, 2.1f, Edge), R("rect", 0, 16, 1.2f, .2f, Main), R("rect", 0, 24, 1.2f, .2f, Main), R("rect", 0, 32, 1.2f, .2f, Main), R("rect", 0, 44, 1.6f, .4f, Main)}),
        M("cables", Ceiling, 90, .4f, {R("rect", 0, 12, .1f, 1.6f, Detail), R("rect", 5, 8, .1f, 1, Detail), P("dot", 0, 25, .45f, 0, Accent)}),
        M("vent", Wall, 130, .1f, {R("rect", 0, 3, 1.2f, .4f, Main), R("rect", 0, 7, .9f, .12f, Accent)}),
        M("sparks", Sky, 75, .5f, {R("rect", 0, 0, .1f, .1f, Accent), R("rect", 14, 26, .3f, .05f, Edge)}),
    };
    return p;
}
Plan pop() {
    Plan p; p.title = "Pop Art"; p.edgeWidth = 3; p.glow = 0; p.textureOpacity = .55f;
    look(p, {Pattern::Dots, Pattern::Hatch}, 4, 2, Silhouette::None, {Backdrop::Dots, Backdrop::Stripes});
    p.sections = {
        {0,  pal(0xffc828, 0xff5078, {0xf03c68, 0xff7894, 0xffffff, 0xffffff, 0xff8ca4, 0x2050d8, 0x1838a0, 0x20c8e8, 0xffb010, 0xff9c10, 0xfff0a0, 0x1c1030})},
        {50, pal(0x30c8d8, 0x5830c0, {0x6834d0, 0x8c5cf0, 0xffffff, 0xffffff, 0xa070ff, 0xff4890, 0xc02870, 0xffe030, 0x20b4cc, 0x18a0bc, 0xb0fff0, 0x140c30})},
    };
    mat(p, Cap::None, {{0xffffff, 0x1c1030, 0xffe070}, {0xffffff, 0x140c30, 0x80ece8}});
    p.modules = {
        M("burst", Sky, 280, .3f, {P("star", 0, 20, 1.9f, 12, Frame), P("star", 0, 20, 1.6f, 12, Accent), P("star", 0, 20, .8f, 12, Edge)}),
        M("bubbles", Floor, 170, .3f, {P("circle", 0, 14, .62f, 0, Frame), P("circle", 0, 14, .5f, 0, Main), P("circle", -4, 18, .14f, 0, Edge), P("circle", 20, 8, .38f, 0, Frame), P("circle", 20, 8, .27f, 0, Accent)}),
        M("zigzag", Ceiling, 30, 0, {R("triangle", 0, 6, .9f, .42f, Frame), R("triangle", 0, 4.5f, .6f, .3f, Accent)}),
        M("crosses", Sky, 170, .4f, {P("mini_x", 0, 0, 2.2f, 0, Frame), P("mini_x", 0, 0, 1.6f, 0, Edge)}),
    };
    return p;
}
Plan dragon() {
    Plan p; p.title = "Dragon Scale"; p.edgeWidth = 2.6f; p.glow = .5f; p.textureOpacity = .5f;
    look(p, {Pattern::Scales}, 4, 1, Silhouette::Spikes, {Backdrop::Cavern, Backdrop::Rays});
    p.sections = {
        {0,  pal(0x0c3c38, 0x061c1c, {0x0a2824, 0x24806c, 0xffd060, 0xff9c28, 0x1c6c58, 0x3cb48c, 0x14483c, 0xff5030, 0x145048, 0x0a302e, 0xffa040})},
        {50, pal(0x44101c, 0x1c060c, {0x280a10, 0x94283c, 0xffc860, 0xff6820, 0x7c2030, 0xd04850, 0x4c1420, 0x58e8ff, 0x5c1826, 0x380e18, 0xff5830})},
    };
    mat(p, Cap::Bricks, {{0xe0b050, 0x6c4c18, 0x2c7c60}, {0xe0a048, 0x6c3414, 0x8c2c30}});
    p.modules = {
        M("horns", Floor, 170, .3f, {R("triangle", -7, 14, .4f, 1, Main, -12), R("triangle", 7, 10, .32f, .7f, Main, 14), R("triangle", 0, 19, .42f, 1.3f, Edge)}),
        M("claws", Ceiling, 60, .3f, {R("triangle", -8, 7, .26f, .5f, Edge), R("triangle", 0, 10, .3f, .7f, Edge), R("triangle", 8, 7, .26f, .5f, Edge)}),
        M("eye", Sky, 420, .3f, {P("glow_orb", 0, 0, 2.2f, 0, Light), R("circle", 0, 0, 1.1f, .56f, Accent), R("circle", 0, 0, .18f, .5f, Frame)}),
        M("embers", Sky, 55, .6f, {P("diamond", 0, 0, .12f, 0, Edge), P("diamond", 16, 44, .09f, 0, Accent)}),
    };
    return p;
}
Plan glass() {
    Plan p; p.title = "Glass"; p.edgeWidth = 1.8f; p.glow = .4f;
    look(p, {Pattern::GlassBrick}, 1, 1, Silhouette::None, {Backdrop::Greenhouse});
    p.sections = {
        {0,  pal(0x3cb4c8, 0x187890, {0x186c88, 0x38a8c0, 0xffffff, 0xb8fff8, 0x90f0f4, 0xd0fffc, 0x48b8cc, 0xffa0c8, 0x58c4d4, 0x38a4bc, 0xf0ffff, 0x0c3c50})},
        {50, pal(0xa078d8, 0x5c3c98, {0x583890, 0x9068d0, 0xffffff, 0xf0c8ff, 0xd0a8ff, 0xf4e4ff, 0x9470d0, 0xffe080, 0xb48ce0, 0x8c68c8, 0xfff0ff, 0x281848})},
    };
    mat(p, Cap::None, {{0xffffff, 0x90e0ec, 0x9cecec}, {0xffffff, 0xc8a8f0, 0xdcbcf4}});
    p.modules = {
        M("prisms", Floor, 170, .3f, {P("glow_orb", 0, 12, 1.2f, 0, Glow), P("crystal_a", 0, 14, 1.1f, 0, Detail, Edge), P("diamond", 17, 8, .42f, 0, Accent)}),
        M("drops", Ceiling, 110, .3f, {R("rect", 0, 7, .04f, .9f, Edge), P("diamond", 0, 17, .3f, 0, Main)}),
        M("bubbles", Sky, 95, .5f, {P("ring", 0, 0, .3f, 0, Edge), P("dot", -3, 3, .2f, 0, Edge), P("ring", 20, 34, .16f, 0, Edge)}),
    };
    return p;
}
Plan orbit() {
    Plan p; p.title = "Orbit"; p.edgeWidth = 1.8f; p.glow = .5f;
    look(p, {Pattern::Moons}, 0, 1, Silhouette::None, {Backdrop::Orrery});
    p.sections = {
        {0,  pal(0xe05838, 0x601c1c, {0x200c18, 0x5c2030, 0xfff0d8, 0xffb060, 0x702838, 0xffe0b8, 0x401424, 0x40e0e8, 0xf07848, 0xc84030, 0xffc070})},
        {50, pal(0x2848a8, 0x101c4c, {0x0a1030, 0x203070, 0xe4f0ff, 0x60b0ff, 0x24408c, 0xc0d8ff, 0x142050, 0xffb040, 0x3860c8, 0x1c3488, 0x60a8ff})},
    };
    mat(p, Cap::Neon, {{0x40e0e8, 0x702838, 0xffa058}, {0xffb040, 0x24408c, 0x5890e8}});
    p.modules = {
        M("dish", Floor, 250, .2f, {R("rect", 0, 8, .12f, 1.1f, Main), P("circle", 0, 24, .5f, 0, Main), P("circle", 3, 26, .4f, 0, Detail), P("circle", 0, 24, .1f, 0, Accent)}),
        M("satellites", Sky, 190, .4f, {P("circle", 0, 0, .3f, 0, Edge), P("ring", 0, 0, .55f, 0, Edge), P("circle", 14, 8, .08f, 0, Accent)}),
        M("ticks", Ceiling, 60, 0, {R("rect", 0, 5, .08f, .6f, Main), R("rect", 6, 3, .08f, .35f, Main), R("rect", -6, 3, .08f, .35f, Main)}),
    };
    return p;
}
Plan cathedral() {
    Plan p; p.title = "Cathedral"; p.edgeWidth = 2; p.glow = .45f; p.texture = 1; p.textureOpacity = .25f;
    look(p, {Pattern::Plain, Pattern::Frames}, 1, 1, Silhouette::None, {Backdrop::Spires});
    p.sections = {
        {0,  pal(0x182850, 0x0c1428, {0x141c30, 0x384868, 0xffe0a0, 0xffb850, 0x344868, 0x50648c, 0x243048, 0xff4870, 0x2c4070, 0x1c2c50, 0xffc868})},
        {50, pal(0x401838, 0x1c0a1c, {0x241024, 0x5c3054, 0xb8f0ff, 0x58c0ff, 0x5c2c58, 0x80487c, 0x3c1c3c, 0xffc040, 0x5c2850, 0x3c1838, 0x70d0ff})},
    };
    mat(p, Cap::Bricks, {{0x8898b8, 0x3c4868, 0x705c68}, {0xb080a8, 0x58305c, 0x684080}});
    p.modules = {
        M("candles", Floor, 150, .3f, {P("glow_orb", 0, 20, 1.1f, 0, Glow), R("rect", 0, 7, .17f, .95f, Edge), R("rect", 7, 5, .17f, .62f, Edge), R("rect", -7, 4, .17f, .5f, Edge), R("diamond", 0, 18, .1f, .2f, Accent), R("diamond", 7, 13, .1f, .2f, Accent), R("diamond", -7, 11, .1f, .2f, Accent)}),
        M("banner", Ceiling, 220, .1f, {R("rect", 0, 2, .9f, .16f, Edge), R("rect", 0, 16, .66f, 1.8f, Accent), P("diamond", 0, 29.5f, .33f, 0, Accent), P("diamond", 0, 17, .2f, 0, Edge)}),
        M("window", Inside, 120, .1f, {P("glow_orb", 0, 0, .9f, 0, Glow), P("ring", 0, 0, .4f, 0, Edge), P("diamond", 0, 0, .3f, 0, Accent)}),
        M("dust", Sky, 65, .6f, {P("dot", 0, 0, .22f, 0, Edge), P("dot", 24, 40, .16f, 0, Edge)}),
    };
    return p;
}
Plan bay() {
    Plan p; p.title = "Sunset Bay"; p.edgeWidth = 2; p.glow = .35f;
    look(p, {Pattern::Strata, Pattern::Plain}, 0, 2, Silhouette::Leaves, {Backdrop::Peaks, Backdrop::Sea});
    p.sections = {
        {0,  pal(0x783078, 0x2c1444, {0x2c1440, 0x5c2c64, 0xffd0a0, 0xff9068, 0x6c3068, 0x4c205c, 0x34184c, 0xffe070, 0xa04880, 0x54246c, 0xffa070})},
        {55, pal(0x2070a0, 0x0c2c50, {0x0c2848, 0x20587c, 0xffe8c0, 0x70e0f0, 0x20608c, 0x1c5074, 0x103858, 0xffa060, 0x2c88ac, 0x144c78, 0xb0f0f0})},
    };
    mat(p, Cap::Snow, {{0xffb878, 0xa85070, 0xff8868}, {0xffe0a8, 0x608898, 0x90dcd8}});
    p.modules = {
        M("sun", Sky, 640, .1f, {P("glow_orb", 0, 10, 5, 0, Light), P("circle", 0, 10, 2, 0, Accent)}),
        M("palm", Floor, 250, .25f, {R("rect", 1, 13, .2f, 1.8f, Main, 5), R("rect", 4, 37, .17f, 1.7f, Main, 10), P("thorn_c", -5, 54, 1, -62), P("thorn_c", 17, 55, 1, 74), P("thorn_c", 5, 60, .9f, 8), P("circle", 7, 49, .1f, 0, Accent)}),
        M("shells", Floor, 120, .4f, {P("mound_small", 0, 4, .7f, 0, Edge), P("star", 13, 4, .22f, 20, Accent)}),
        M("birds", Sky, 260, .4f, {P("chevron", 0, 60, .12f, -90, Main), P("chevron", 14, 67, .09f, -90, Main)}),
    };
    return p;
}
Plan jungle() {
    Plan p; p.title = "Jungle"; p.edgeWidth = 2.4f; p.glow = .3f; p.texture = 1; p.textureOpacity = .3f;
    look(p, {Pattern::Plain, Pattern::Frames}, 3, 1, Silhouette::Leaves, {Backdrop::Pines, Backdrop::Rays});
    p.sections = {
        {0,  pal(0x186048, 0x0c3024, {0x2c342c, 0x5c6c50, 0xf0ffb0, 0xc0ff60, 0x4c6048, 0x3c9044, 0x1c5434, 0xff7038, 0x1c6c50, 0x0e4434, 0xe0ff90})},
        {55, pal(0x184868, 0x0c2438, {0x20303c, 0x486070, 0xc0fff0, 0x50ffd8, 0x3c5868, 0x30887c, 0x18504c, 0xff60b0, 0x1c5870, 0x0e344c, 0x70ffe0})},
    };
    mat(p, Cap::Leaves, {{0x68c040, 0x246c34, 0x74b868}, {0x40c0a0, 0x1c6468, 0x4c9ca4}});
    p.modules = {
        M("ferns", Floor, 75, .4f, {P("thorn_c", -6, 12, .85f, -28), P("thorn_c", 6, 12, .85f, 28), P("thorn_c", 0, 14, .9f, 0, CapTop)}),
        M("bloom", Floor, 190, .3f, {R("rect", 0, 9, .1f, 1.2f, Main), P("glow_orb", 0, 22, .9f, 0, Glow), P("flower", 0, 24, 1.3f, 0, Main, Accent)}),
        M("idol", Inside, 130, .1f, {P("square_frame", 0, 0, .5f, 0, Shade), P("diamond", 0, 0, .3f, 0, Accent)}),
        M("fireflies", Sky, 60, .6f, {P("dot", 0, 0, .3f, 0, Edge), P("dot", 22, 36, .2f, 0, Edge)}),
    };
    return p;
}

// ---- the same styles again, composed by hand. The ones above stay as they were, they are in the Classic tab. ----

// keep: which of the small things stay, the rest is part of the picture now.
Plan crafted(Plan p, Craft craft, std::vector<char const*> keep, std::vector<std::array<unsigned, 5>> rows) {
    p.craft = craft; p.patterns = {Pattern::Plain}; p.edge = 0; p.texture = 0; p.frame = Silhouette::None; p.backdrop.clear();
    std::erase_if(p.modules, [&](Module const& m) { return std::none_of(keep.begin(), keep.end(), [&](char const* k) { return m.name == k; }); });
    // fill, silhouettes, far, near, shade
    for (size_t i = 0; i < rows.size() && i < p.sections.size(); i++) {
        auto& c = p.sections[i].colors.slots;
        c[Fill] = hex(rows[i][0]); c[Frame] = hex(rows[i][1]); c[Far] = hex(rows[i][2]); c[Near] = hex(rows[i][3]); c[Shade] = hex(rows[i][4]);
    }
    return p;
}
Plan tide2() { return crafted(tide(), Craft::Tide, {"shards"}, {{0x020812, 0x01040a, 0x0a3460, 0x061f40, 0x1068d0}, {0x0a0212, 0x050108, 0x34105c, 0x200838, 0x8a24d8}}); }
Plan abyss2() { return crafted(abyss(), Craft::Abyss, {"seaweed", "bubbles"}, {{0x03181f, 0x010c10, 0x0f5c70, 0x0a4252, 0x1f98a8}, {0x050e20, 0x020712, 0x1a3c78, 0x122a56, 0x3058b8}}); }
Plan cave2() { return crafted(cave(), Craft::Cave, {"dust"}, {{0x0a0614, 0x05030b, 0x33205c, 0x20133c, 0x8a4ce8}, {0x050e18, 0x03080e, 0x17405e, 0x0e2a42, 0x2c90e0}}); }
Plan dragon2() { return crafted(dragon(), Craft::Dragon, {"horns", "embers"}, {{0x051614, 0x020b0a, 0x135048, 0x0b3632, 0x24806a}, {0x18060a, 0x0c0305, 0x5a1a28, 0x3c101a, 0x9c2c3c}}); }
Plan jungle2() { return crafted(jungle(), Craft::Jungle, {"ferns", "fireflies"}, {{0x0a1a10, 0x03100a, 0x1f6c50, 0x104a36, 0x4c8c40}, {0x0a1820, 0x030e14, 0x1f5c74, 0x10405a, 0x3c8c94}}); }
Plan eclipse2() { return crafted(eclipse(), Craft::Eclipse, {"ash"}, {{0x080102, 0x050001, 0x40080e, 0x1a0305, 0xa81824}, {0x060209, 0x030105, 0x30123c, 0x150819, 0x7a28b4}}); }
Plan lava2() { return crafted(lava(), Craft::Lava, {"embers"}, {{0x0c0403, 0x060201, 0x5a180e, 0x300c08, 0xe0400c}, {0x0a0208, 0x050104, 0x4e0e38, 0x290720, 0xd81c50}}); }
Plan ice2() { return crafted(ice(), Craft::Ice, {"snow"}, {{0x0c2c4c, 0x0a2440, 0x5ca0d4, 0x4080b8, 0x58b4f0}, {0x0a1636, 0x060e24, 0x30509c, 0x203a78, 0x4c70e8}}); }
Plan storm2() { return crafted(storm(), Craft::Storm, {"rain", "rod"}, {{0x080c10, 0x030507, 0x36464f, 0x1c262e, 0x54748c}, {0x0a0814, 0x050409, 0x423862, 0x231c38, 0x6c60a4}}); }
Plan relic2() {
    auto p = crafted(relic(), Craft::Relic, {"tufts"}, {{0x0a0d02, 0x040500, 0x4a5412, 0x1e2406, 0x8c9c1c}, {0x0e0602, 0x060200, 0x6a3614, 0x2c1606, 0xb0682c}});
    p.sections[0].colors.bg = hex(0x4c5810); p.sections[0].colors.slots[Haze] = hex(0xa8b43c); p.sections[1].colors.bg = hex(0x6e3812); p.sections[1].colors.slots[Haze] = hex(0xd89450);
    return p;
}
Plan space2() { return crafted(space(), Craft::Space, {"stars", "beacon"}, {{0x07071a, 0x03030e, 0x2e2468, 0x1a1644, 0x5c48e0}, {0x100818, 0x08040d, 0x50205c, 0x301446, 0xb844c0}}); }
Plan nightcity2() { return crafted(nightcity(), Craft::City, {"street_lamp"}, {{0x07040e, 0x030108, 0x3c1470, 0x1c0a3c, 0x4c34a0}, {0x0c030a, 0x050104, 0x601846, 0x320c26, 0x94386c}}); }

Plan machine2() {
    auto p = crafted(machine(), Craft::Furnace, {"pipe"}, {{0x120803, 0x060301, 0x8c4410, 0x1e0d05, 0xd87818}, {0x07131a, 0x02080c, 0x256480, 0x081c28, 0x3c9cc0}});
    p.sections[0].colors.bg = hex(0x7a3a0e); p.sections[0].colors.slots[Haze] = hex(0xd08430); p.sections[1].colors.bg = hex(0x1c4a60); p.sections[1].colors.slots[Haze] = hex(0x7cd0e8);
    return p;
}
Plan circuit2() {
    auto p = crafted(circuit(), Craft::Circuit, {"bits"}, {{0x040a20, 0x01030a, 0x0c3a74, 0x081a48, 0x1c78c8}, {0x03150e, 0x010805, 0x0c5038, 0x062c24, 0x1c9468}});
    auto &a = p.sections[0].colors, &b = p.sections[1].colors; a.bg = hex(0x06184a); a.slots[Main] = hex(0x2c9cf0); a.slots[Detail] = hex(0x5024b0); b.bg = hex(0x04301e); b.slots[Main] = hex(0x24c080); b.slots[Detail] = hex(0x1c6c9c);
    return p;
}
Plan lowpoly2() { return crafted(lowpoly(), Craft::Gem, {"splinters"}, {{0x180c34, 0x0a0518, 0x40288a, 0x24124e, 0x8a5ce8}, {0x082432, 0x031018, 0x1c6c88, 0x0c3a50, 0x40b0d0}}); }
Plan midnight2() {
    auto p = crafted(slaughter(), Craft::Midnight, {"squares"}, {{0x030716, 0x010208, 0x0c2a78, 0x050f38, 0x1c58d8}, {0x120306, 0x060103, 0x5c1020, 0x2a060e, 0xd02c40}});
    auto &a = p.sections[0].colors, &b = p.sections[1].colors; a.bg = hex(0x0c2468); a.slots[Texture] = hex(0x1a48b8); a.slots[Main] = hex(0x3c8cf8); a.slots[Edge] = hex(0xb8e0ff); a.slots[Accent] = hex(0x40f0ff); a.slots[Glow] = hex(0x1850ff); a.slots[Light] = hex(0x1c48d0);
    b.slots[Texture] = hex(0x9c2034); b.slots[Main] = hex(0xf05058);
    return p;
}
// Flat areas, one thick black line, a light one along its inside and a band that follows both. Nothing glows, nothing fades.
Plan flatwave() {
    Plan p; p.title = "Flat Wave"; p.edgeWidth = 4.6f; p.glow = 0; p.craft = Craft::Flat;
    look(p, {Pattern::Plain}, 6, 2, Silhouette::None, {});
    p.sections = {
        {0,  pal(0xc85a80, 0x8c3458, {0xff7a9c, 0xff98b8, 0xffecf8, 0xffb0c8, 0xff7a9c, 0xe87ca0, 0xd0648c, 0xfff060, 0xb84c74, 0xa03c64, 0xd8688e, 0x0a0408, 0xffecf8, 0x0a0408, 0xe07898})},
        {50, pal(0x3c78a8, 0x1c4870, {0x50c0d8, 0x7cdcec, 0xf0ffff, 0xa0ecff, 0x50c0d8, 0x64acd0, 0x4c94bc, 0xff7c5c, 0x306a98, 0x245884, 0x4888b4, 0x040810, 0xf0ffff, 0x040810, 0x5898c0})},
    };
    p.sections[0].colors.slots[Shade] = p.sections[0].colors.slots[Fill]; p.sections[1].colors.slots[Shade] = p.sections[1].colors.slots[Fill];
    p.modules = {
        M("chips", Sky, 150, .5f, {P("diamond", 0, 0, .4f, 0, Frame), P("diamond", 0, 0, .2f, 0, Edge)}),
    };
    return p;
}

// Real perspective, see Stage.hpp. Matt bodies in one light, no glowing lines: the shades of the sides make the depth.
// Fill: fronts, top lines: tops, main: left sides, detail: right sides, frame: undersides, accent, far, near: spikes and roofs, texture: shadows.
Plan diorama() {
    Plan p; p.title = "Diorama 3D"; p.edgeWidth = 1.2f; p.glow = .12f; p.depth = true; p.craft = Craft::Diorama;
    look(p, {Pattern::Plain}, 0, 1, Silhouette::None, {});
    p.sections = {
        {0,  pal(0xf4b48c, 0xb85560, {0xe9785f, 0x9c5668, 0xfff1d4, 0xffd090, 0x8c3450, 0xb5485c, 0x7a3354, 0x2b98a0, 0x1b6f80, 0x124c60, 0xffe0b0, 0x54264a, 0xffd9a6, 0xe58f76, 0xee9d84})},
        {50, pal(0x4a78a8, 0x22466e, {0x4f8fb8, 0x2c4c78, 0xf0fbff, 0x90d0ff, 0x1c3460, 0x376a9c, 0x274c7c, 0xffa04c, 0xd4683c, 0x94403c, 0xa8d8ff, 0x1a2c54, 0xcaf2f2, 0x70a8c8, 0x6a9cc4})},
    };
    return p;
}

// Structure styles: one quiet material each. fill, sunken parts, lines, second lines, highlights, growth, its outline, background.
template <Build B> Plan structure() {
    struct Look { char const* title; float line; std::array<unsigned, 8> c; };
    static constexpr Look LOOKS[] {
        {"", 2, {}},
        {"Steps",     2.2f, {0x1c2434, 0x2a3650, 0xffffff, 0x4c6088, 0x8ca8d8, 0x1e2a44, 0x5c78a8, 0x34507c}},
        {"Pillars",   2.4f, {0x28222c, 0x3c3442, 0xfff4e4, 0x6c5e70, 0xb8a4a8, 0x34293c, 0x8c7488, 0x6a5470}},
        {"Girders",   2.6f, {0x1c2628, 0x121a1c, 0xf0ffff, 0x527076, 0x94b8bc, 0x16282c, 0x5c9098, 0x2c5860}},
        {"Rock",      2.4f, {0x24222a, 0x36333f, 0xf4f0ff, 0x4a4656, 0x8880a0, 0x2c2838, 0x544c68, 0x4c5678}},
        {"Chains",    2.2f, {0x262222, 0x383030, 0xffeee0, 0x6a5650, 0xc09c84, 0x2c2424, 0x94786c, 0x5c4844}},
        {"Angles",    2.8f, {0x1a2030, 0x2e3a58, 0xffffff, 0x50648c, 0x7c98d0, 0x24304c, 0x5c78b4, 0x3c5890}},
        {"Chunks",    2.0f, {0x1e2a28, 0x2c403c, 0xf0fff8, 0x4c6c64, 0x88b8a8, 0x1e3430, 0x5c9484, 0x34645c}},
        {"Masonry",   2.4f, {0x342824, 0x443430, 0xfff0e0, 0x1e1614, 0x8c7060, 0x4a342c, 0x6c4c3e, 0x7c6858}},
        {"Arches",    2.4f, {0x2c2a24, 0x1a1814, 0xfffae8, 0x5e5846, 0xb0a47c, 0x343024, 0x94886a, 0x6c7460}},
        {"Wireframe", 1.8f, {0x10141e, 0x181e2c, 0xffffff, 0x4c5c80, 0xa0b4e0, 0x38486c, 0x7c94c8, 0x283858}},
        {"Pipes",     2.4f, {0x1a2428, 0x304448, 0xf0fcff, 0x4c6c74, 0x90b8c0, 0x243c44, 0x6c9ca8, 0x34606c}},
        {"Crystals",  2.0f, {0x221e36, 0x322c50, 0xf8f4ff, 0x4a4274, 0x8c80c8, 0x342c5c, 0x6c60a8, 0x403c74}},
        {"Drops",     2.4f, {0x1c2a34, 0x2c4454, 0xf0faff, 0x3c5c70, 0x88bcd8, 0x244458, 0x74acc8, 0x346884}},
        {"Hexagons",  2.2f, {0x2a261c, 0x40382a, 0xfff8e0, 0x6c6044, 0xb8a064, 0x362e1e, 0x94804c, 0x605838}},
    };
    auto& l = LOOKS[int(B)]; auto& c = l.c;
    Plan p; p.title = l.title; p.build = B; p.edgeWidth = l.line; p.glow = 0; p.textureOpacity = 1; p.background = false;
    look(p, {Pattern::Plain}, 0, 1, Silhouette::None, {});
    if (B == Build::Wire) p.contour = Contour::Wire;
    p.sections = {{0, pal(c[7], c[5], {c[0], c[1], c[2], c[4], c[0], c[4], c[3], c[4], c[5], c[6], c[4], c[0]})}};
    return p;
}

struct Entry { char const* name; Plan (*make)(); Support support; Category category; SpikeForm spike; Gate gate; };
std::vector<Entry> const& entries() {
    static std::vector<Entry> const e {
        {"foundry", foundry, Support::None, Category::Detailed, SpikeForm::Grate, Gate::Press},
        {"basilica", basilica, Support::None, Category::Detailed, SpikeForm::Window, Gate::Rosette},
        {"mainframe", mainframe, Support::None, Category::Detailed, SpikeForm::Split, Gate::Bracket},
        {"ninecircles", nineCircles, Support::None, Category::Famous, SpikeForm::Circles, Gate::Cog},
        {"bloodbath", bloodbath, Support::None, Category::Famous, SpikeForm::Blood, Gate::Blood},
        {"sonicwave", sonicWave, Support::None, Category::Famous, SpikeForm::Sonic, Gate::Zigzag},
        {"tartarus", tartarus, Support::Chains, Category::Famous, SpikeForm::Tartar, Gate::Hexagon},
        {"deadlocked", deadlocked, Support::Pillars, Category::Famous, SpikeForm::Dead, Gate::Beams},
        {"nightmare", nightmare, Support::None, Category::Famous, SpikeForm::Dream, Gate::Spokes},
        {"windy", windyLandscape, Support::None, Category::Famous, SpikeForm::Wind, Gate::Notched},
        {"fingerdash", fingerdash, Support::Chains, Category::Famous, SpikeForm::Dash, Gate::Dashes},
        {"diorama", diorama, Support::None, Category::Experimental, SpikeForm::Prism, Gate::Tunnel},
        {"islands", islands, Support::None, Category::Nature, SpikeForm::Stake, Gate::Posts},
        {"harbor", harbor, Support::Pillars, Category::Places, SpikeForm::Harpoon, Gate::Helm},
        {"dragon", dragon2, Support::Chains, Category::Fantasy, SpikeForm::Claw, Gate::Maw},
        {"aurora", aurora, Support::None, Category::Nature, SpikeForm::Peak, Gate::Frost},
        {"reactor", reactor, Support::Truss, Category::Places, SpikeForm::Coil, Gate::Arc},
        {"pop", pop, Support::None, Category::Modern, SpikeForm::Halftone, Gate::Boom},
        {"pixel", pixel, Support::None, Category::Fantasy, SpikeForm::Steps, Gate::Blocks},
        {"cathedral", cathedral, Support::Pillars, Category::Places, SpikeForm::Spire, Gate::Gable},
        {"orbit", orbit, Support::Pillars, Category::Modern, SpikeForm::Ringed, Gate::Saturn},
        {"glass", glass, Support::None, Category::Modern, SpikeForm::Tiles, Gate::Panes},
        {"bay", bay, Support::Pillars, Category::Nature, SpikeForm::Shell, Gate::Shell},
        {"jungle", jungle2, Support::Pillars, Category::Nature, SpikeForm::Bamboo, Gate::Fronds},
        {"relic", relic2, Support::Pillars, Category::Fantasy, SpikeForm::Obelisk, Gate::Rune},
        {"tide", tide2, Support::Truss, Category::Nature, SpikeForm::Fin, Gate::Splash},
        {"circuit", circuit2, Support::Truss, Category::Glow, SpikeForm::Trace, Gate::Chip},
        {"midnight", midnight2, Support::Pillars, Category::Modern, SpikeForm::Blade, Gate::Shuriken},
        {"mono", mono, Support::Pillars, Category::Modern, SpikeForm::Duo, Gate::Halves},
        {"cave", cave2, Support::Chains, Category::Nature, SpikeForm::Dripstone, Gate::Geode},
        {"neon", neon, Support::Pillars, Category::Glow, SpikeForm::Holo, Gate::Neon},
        {"forest", forest, Support::None, Category::Nature, SpikeForm::Thorn, Gate::Wreath},
        {"ice", ice2, Support::None, Category::Nature, SpikeForm::Shard, Gate::Crystal},
        {"lava", lava2, Support::Chains, Category::Fantasy, SpikeForm::Flame, Gate::Vent},
        {"space", space2, Support::None, Category::Fantasy, SpikeForm::Burst, Gate::Orbit},
        {"temple", temple, Support::Pillars, Category::Places, SpikeForm::Trident, Gate::Pylon},
        {"machine", machine2, Support::Truss, Category::Places, SpikeForm::Drill, Gate::Machine},
        {"candy", candy, Support::Pillars, Category::Fantasy, SpikeForm::Cone, Gate::Stripes},
        {"eclipse", eclipse2, Support::Pillars, Category::Glow, SpikeForm::Eclipse, Gate::Corona},
        {"nightcity", nightcity2, Support::Pillars, Category::Places, SpikeForm::Tower, Gate::Sign},
        {"blueprint", blueprint, Support::Truss, Category::Modern, SpikeForm::Frame, Gate::Draft},
        {"core", core, Support::None, Category::Glow, SpikeForm::Nested, Gate::Nested},
        {"lowpoly", lowpoly2, Support::None, Category::Modern, SpikeForm::Facets, Gate::Facets},
        {"moonlit", moonlit, Support::Chains, Category::Fantasy, SpikeForm::Lotus, Gate::Moon},
        {"golden", golden, Support::Pillars, Category::Nature, SpikeForm::Wheat, Gate::Rays},
        {"abyss", abyss2, Support::None, Category::Nature, SpikeForm::Tentacle, Gate::Tentacles},
        {"hive", hive, Support::None, Category::Fantasy, SpikeForm::Sting, Gate::Cells},
        {"castle", castle, Support::Pillars, Category::Places, SpikeForm::Lance, Gate::Arch},
        {"toxiclab", toxiclab, Support::Truss, Category::Places, SpikeForm::Flask, Gate::Tank},
        {"rosegarden", rosegarden, Support::Truss, Category::Nature, SpikeForm::Rose, Gate::Roses},
        {"storm", storm2, Support::Chains, Category::Modern, SpikeForm::Bolt, Gate::Bolts},
        {"retro", retro, Support::Pillars, Category::Glow, SpikeForm::Slats, Gate::Sun},
        {"desert", desert, Support::None, Category::Nature, SpikeForm::Rock, Gate::Canyon},
        {"flatwave", flatwave, Support::None, Category::Modern, SpikeForm::Kite, Gate::Octagram},
        {"tide-classic", tide, Support::Truss, Category::Classic, SpikeForm::Fin, Gate::Splash},
        {"abyss-classic", abyss, Support::None, Category::Classic, SpikeForm::Tentacle, Gate::Tentacles},
        {"cave-classic", cave, Support::Chains, Category::Classic, SpikeForm::Dripstone, Gate::Geode},
        {"dragon-classic", dragon, Support::Chains, Category::Classic, SpikeForm::Claw, Gate::Maw},
        {"jungle-classic", jungle, Support::Pillars, Category::Classic, SpikeForm::Bamboo, Gate::Fronds},
        {"eclipse-classic", eclipse, Support::Pillars, Category::Classic, SpikeForm::Eclipse, Gate::Corona},
        {"lava-classic", lava, Support::Chains, Category::Classic, SpikeForm::Flame, Gate::Vent},
        {"build-steps", structure<Build::Steps>, Support::None, Category::Structure, SpikeForm::Steps, Gate::Auto},
        {"build-pillars", structure<Build::Pillars>, Support::None, Category::Structure, SpikeForm::Obelisk, Gate::Auto},
        {"build-girders", structure<Build::Girders>, Support::None, Category::Structure, SpikeForm::Frame, Gate::Auto},
        {"build-rock", structure<Build::Rock>, Support::None, Category::Structure, SpikeForm::Rock, Gate::Auto},
        {"build-chains", structure<Build::Chains>, Support::None, Category::Structure, SpikeForm::Lance, Gate::Auto},
        {"build-angles", structure<Build::Angles>, Support::None, Category::Structure, SpikeForm::Blade, Gate::Auto},
        {"build-chunks", structure<Build::Chunks>, Support::None, Category::Structure, SpikeForm::Tiles, Gate::Auto},
        {"build-bricks", structure<Build::Bricks>, Support::None, Category::Structure, SpikeForm::Slats, Gate::Auto},
        {"build-arches", structure<Build::Arches>, Support::None, Category::Structure, SpikeForm::Window, Gate::Auto},
        {"build-wire", structure<Build::Wire>, Support::None, Category::Structure, SpikeForm::Nested, Gate::Auto},
        {"build-pipes", structure<Build::Pipes>, Support::None, Category::Structure, SpikeForm::Drill, Gate::Auto},
        {"build-crystals", structure<Build::Crystals>, Support::None, Category::Structure, SpikeForm::Facets, Gate::Auto},
        {"build-drops", structure<Build::Drops>, Support::None, Category::Structure, SpikeForm::Fin, Gate::Auto},
        {"build-hexes", structure<Build::Hexes>, Support::None, Category::Structure, SpikeForm::Duo, Gate::Auto},
        {"ice-classic", ice, Support::None, Category::Classic, SpikeForm::Shard, Gate::Crystal},
        {"storm-classic", storm, Support::Chains, Category::Classic, SpikeForm::Bolt, Gate::Bolts},
        {"relic-classic", relic, Support::Pillars, Category::Classic, SpikeForm::Obelisk, Gate::Rune},
        {"space-classic", space, Support::None, Category::Classic, SpikeForm::Burst, Gate::Orbit},
        {"nightcity-classic", nightcity, Support::Pillars, Category::Classic, SpikeForm::Tower, Gate::Sign},
        {"machine-classic", machine, Support::Truss, Category::Classic, SpikeForm::Drill, Gate::Machine},
        {"circuit-classic", circuit, Support::Truss, Category::Classic, SpikeForm::Trace, Gate::Chip},
        {"lowpoly-classic", lowpoly, Support::None, Category::Classic, SpikeForm::Facets, Gate::Facets},
        {"midnight-classic", slaughter, Support::Pillars, Category::Classic, SpikeForm::Blade, Gate::Shuriken},
    };
    return e;
}

void rgbToHsv(RGB c, float& h, float& s, float& v) {
    float r = c.r / 255.f, g = c.g / 255.f, b = c.b / 255.f, mx = std::max({r, g, b}), d = mx - std::min({r, g, b});
    v = mx; s = mx > 0 ? d / mx : 0; h = 0;
    if (d > 0) h = mx == r ? (g - b) / d : mx == g ? 2 + (b - r) / d : 4 + (r - g) / d;
    h *= 60; if (h < 0) h += 360;
}
RGB hsvToRgb(float h, float s, float v) {
    auto f = [&](float n) { float k = n + h / 60; while (k >= 6) k -= 6; return int(255 * (v - v * s * std::max(0.f, std::min({k, 4 - k, 1.f}))) + .5f); };
    return {f(5), f(3), f(1)};
}

} // namespace

std::vector<std::string> presetNames() { std::vector<std::string> r; for (auto& e : entries()) r.push_back(e.name); return r; }

Category presetCategory(std::string const& name) {
    for (auto& e : entries()) if (name == e.name) return e.category;
    return Category::Fantasy;
}

std::vector<Theme> const& themes() {
    // Hue and saturation for the surroundings, the light and the accent. Brightness stays that of the style.
    static std::vector<Theme> const list {
        {"Original"},
        {"Ruby", {355, .85f}, {2, .9f}, {42, .85f}},
        {"Sunset", {325, .65f}, {24, .9f}, {50, .85f}},
        {"Gold", {30, .7f}, {44, .85f}, {188, .75f}},
        {"Toxic", {130, .7f}, {92, .9f}, {58, .9f}},
        {"Emerald", {168, .8f}, {152, .85f}, {45, .8f}},
        {"Ocean", {212, .85f}, {192, .9f}, {38, .85f}},
        {"Royal", {232, .8f}, {218, .85f}, {46, .9f}},
        {"Galaxy", {258, .75f}, {282, .8f}, {186, .85f}},
        {"Vapor", {282, .7f}, {318, .8f}, {182, .85f}},
        {"Sakura", {338, .5f}, {342, .6f}, {155, .5f}},
        {"Blood Moon", {350, .12f}, {356, .95f}, {20, .85f}},
        {"Mono", {220, .03f}, {220, .03f}, {196, .8f}},
    };
    return list;
}

RGB Theme::swatch(int role) const {
    return role == 0 ? hsvToRgb(base.hue, base.sat, .45f) : role == 1 ? hsvToRgb(glow.hue, glow.sat, 1) : hsvToRgb(accent.hue, accent.sat, 1);
}

namespace {
void paint(Palette& c, Tone base, Tone glow, Tone accent) {
    auto set = [](RGB& x, Tone t, float least) {
        float h, s, v;
        rgbToHsv(x, h, s, v);
        // What is almost white in the style stays almost white.
        s = s < .2f && v > .7f ? t.sat * .12f : std::clamp(s, .4f, 1.f) * t.sat;
        x = hsvToRgb(t.hue, s, std::max(v, least));
    };
    for (auto x : {&c.bg, &c.ground}) set(*x, base, 0);
    for (int i : {Fill, Texture, Shade, Main, Detail, Far, Near, Frame, CapDark, Haze}) set(c.slots[i], base, 0);
    for (int i : {Edge, Glow, Light, CapTop}) set(c.slots[i], glow, 0);
    set(c.slots[Accent], accent, .8f);
}
}

Plan preset(std::string const& name, size_t theme) {
    auto& all = entries();
    auto e = std::find_if(all.begin(), all.end(), [&](auto& e) { return name == e.name; });
    if (e == all.end()) e = all.begin();
    Plan p = e->make();
    p.support = e->support; p.spikeForm = e->spike; p.gate = e->gate;
    p.cycleAtPortals = true;
    if (theme == 0 || theme >= themes().size()) return p;
    auto& t = themes()[theme];
    // Every second section swaps the roles, so the mood changes but the colours still belong together.
    for (size_t i = 0; i < p.sections.size(); i++) {
        auto& c = p.sections[i].colors;
        if (i % 2) paint(c, {t.glow.hue, std::max(t.base.sat, t.glow.sat * .75f)}, t.accent, t.glow);
        else paint(c, t.base, t.glow, t.accent);
    }
    return p;
}

RGB& ownColor(Palette& c, int role) {
    switch (role) {
        case 0: return c.bg;
        case 1: return c.slots[Fill];
        case 2: return c.slots[Edge];
        case 3: return c.slots[Accent];
        default: return c.slots[Glow];
    }
}

void setOwnColor(Plan& p, int role, RGB color) {
    float th, ts, tv;
    rgbToHsv(color, th, ts, tv);
    for (auto& section : p.sections) {
        auto& c = section.colors;
        float h0, s0, v0;
        rgbToHsv(ownColor(c, role), h0, s0, v0);
        // The colours that belong to it move along and keep their distance in brightness.
        auto follow = [&](RGB& x) {
            float h, s, v;
            rgbToHsv(x, h, s, v);
            x = hsvToRgb(th, std::clamp(ts + (s - s0) * .5f, 0.f, 1.f), std::clamp(v + tv - v0, .02f, 1.f));
        };
        if (role == 0) { follow(c.ground); follow(c.slots[Far]); follow(c.slots[Near]); follow(c.slots[Frame]); follow(c.slots[Haze]); }
        if (role == 1) { follow(c.slots[Texture]); follow(c.slots[Shade]); }
        if (role == 2) { follow(c.slots[CapTop]); follow(c.slots[CapDark]); }
        if (role == 4) follow(c.slots[Light]);
        ownColor(c, role) = color;
    }
}

} // namespace deco
