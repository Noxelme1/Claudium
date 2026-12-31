#pragma once
#include "core/Deco.hpp"
#include <Geode/utils/web.hpp>

namespace claude {
    // Setting first, then ANTHROPIC_API_KEY. Empty if there is none.
    std::string apiKey();
    // previous: the plan that is in the level right now, or nullptr.
    geode::utils::web::WebRequest request(std::string const& prompt, std::string const& levelInfo, deco::Plan const* previous);
    geode::Result<deco::Plan> readResponse(geode::utils::web::WebResponse const& response);
}
