#pragma once
#include "core/Deco.hpp"
#include "core/Picture.hpp"
#include <Geode/Geode.hpp>
#include <optional>

namespace editor {
    struct Report { size_t placed = 0; bool truncated = false, decorated = false, played = false; };    // played: the path comes from a playtest
    struct Stripped { size_t removed = 0, kept = 0, hidden = 0; std::string backup; };
    struct Range { float from, to; };

    std::string describe(LevelEditorLayer* lel);
    // With a range only that part of the level gets a still picture in the first colours, for the preview.
    geode::Result<Report> apply(LevelEditorLayer* lel, deco::Plan const& plan, uint32_t seed, std::optional<Range> only = std::nullopt);
    void recolor(LevelEditorLayer* lel, deco::Plan const& plan);    // only the colours of what apply placed last
    enum class Made { Nothing, Structure, Deco };                    // what Claudium has placed, deco goes over a structure
    Made made(LevelEditorLayer* lel);
    size_t remove(LevelEditorLayer* lel);                           // the deco, or the structure if there is no deco. Returns how many objects were deleted
    Range visibleRange(LevelEditorLayer* lel);
    // Deletes all decoration of a finished level. A copy of the level is saved first.
    geode::Result<Stripped> makeLayout(LevelEditorLayer* lel, bool showHidden);

    // Puts a picture or an animation into the middle of the screen, height in units, and selects it. Returns the number of objects.
    geode::Result<size_t> placePicture(LevelEditorLayer* lel, deco::Mosaic const& picture, float height, float seconds, bool loop);
    size_t removePictures(LevelEditorLayer* lel);                   // all of them

    // Everything a preview replaces.
    struct Color { int channel; cocos2d::ccColor3B color; float opacity; bool blending; int copy, player; };
    struct Colors { geode::Ref<GJGameLevel> level; std::vector<Color> list; };
    struct Before { std::string deco, structure; std::vector<geode::Ref<GameObject>> hidden, built; int version = 0; std::vector<Color> colors; Colors original; };
    Before remember(LevelEditorLayer* lel);
    void restoreStructure(LevelEditorLayer* lel, Before const& before);     // only if a preview has changed it
    void restoreColors(LevelEditorLayer* lel, Before const& before);
    void restore(LevelEditorLayer* lel, Before const& before);
}
