#pragma once

#include "core/Value.h"

#include <map>
#include <string>

namespace dt {

// Named parameters for a command, e.g. {"distance": 10.0}.
using Params = std::map<std::string, Value>;

class Document;

// Every modeling operation is a Command. The GUI and the AI copilot both create
// and execute commands through the same path, which is what gives us a single
// tool surface, an editable feature history, and undo/redo for free.
class Command {
public:
    virtual ~Command() = default;

    // Stable identifier, also used as the AI tool name.
    virtual std::string name() const = 0;

    // Apply the operation to the document (forward).
    virtual void apply(Document& doc) = 0;

    // Inverse of apply(), used for undo and history edits.
    virtual void revert(Document& doc) = 0;
};

} // namespace dt
