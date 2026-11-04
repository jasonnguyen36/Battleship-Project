// util.h — string helpers.
// Staff-provided. Do not modify.

#ifndef EC327_UTIL_H
#define EC327_UTIL_H

#include <string>
#include <vector>

#include "game_types.h"

// Splits on runs of spaces; never produces empty tokens.
// split("FIRE 2  3") -> {"FIRE", "2", "3"}
std::vector<std::string> split(const std::string& line);

// Joins tokens with single spaces.
std::string join(const std::vector<std::string>& tokens);

#endif  // EC327_UTIL_H
