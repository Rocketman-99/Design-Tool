#pragma once

#include "core/Command.h"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace dt {

// Declarative description of one command parameter. Mirrors a JSON Schema
// property so the same spec drives both the GUI input form and the AI tool.
struct ParamSpec {
    std::string name;
    std::string type;        // "number" | "integer" | "boolean" | "string"
    std::string description;
    bool required = true;
};

struct CommandSpec {
    std::string name;
    std::string description;
    std::vector<ParamSpec> params;
    std::function<std::unique_ptr<Command>(const Params&)> factory;
};

// Single source of truth for every modeling operation. The GUI builds menus
// from it; the AI copilot builds its tool definitions from it (toolSchemasJson).
// Because both derive from the same registry, they can never drift apart.
class CommandRegistry {
public:
    static CommandRegistry& instance();

    void registerCommand(CommandSpec spec);
    bool has(const std::string& name) const;

    // Construct a command instance from a name + parameters (used by both the
    // GUI and the AI agent when it emits a tool_use block).
    std::unique_ptr<Command> create(const std::string& name, const Params& p) const;

    // Emit Anthropic tool-use definitions as a JSON array, ready to pass as the
    // `tools` field of a Messages API request. Deterministic ordering keeps the
    // request prefix stable for prompt caching.
    std::string toolSchemasJson() const;

private:
    std::map<std::string, CommandSpec> specs_;
};

} // namespace dt
