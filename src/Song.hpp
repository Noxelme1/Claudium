#pragma once
#include "core/Deco.hpp"
#include <Geode/Geode.hpp>

namespace song {
    inline constexpr float CLEAR = 3.4f;    // from this clarity on the tempo can be trusted
    // Tempo and first beat of the level's song. The start counts from where the level starts the song.
    geode::Result<deco::Beat> listen(LevelEditorLayer* lel);
}
