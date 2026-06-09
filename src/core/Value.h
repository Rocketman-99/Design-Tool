#pragma once

#include <string>
#include <variant>

namespace dt {

// A parameter value carried by a Command. Kept deliberately small so the core
// has no external dependencies; richer types (vectors, references) can be added
// as alternatives later.
using Value = std::variant<std::monostate, bool, long long, double, std::string>;

} // namespace dt
