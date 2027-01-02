#pragma once
#include "core/Picture.hpp"
#include <span>

// Reads a PNG, JPG, WebP and whatever else the system knows. The result is empty if that fails.
deco::Picture readPicture(std::span<uint8_t const> file);
