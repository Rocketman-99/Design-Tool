#pragma once

#include "core/Command.h"

#include <memory>
#include <string>
#include <vector>

namespace dt {

// A node in the parametric feature tree. The ordered list of features is the
// replayable history and also the basis of the native file format.
struct Feature {
    std::string type;
    Params params;
};

// The in-memory model. Commands mutate it through execute(); the undo/redo
// stacks simply replay/revert recorded commands.
class Document {
public:
    // Run a command forward and record it for undo. Clears the redo stack.
    void execute(std::unique_ptr<Command> cmd);

    bool undo();
    bool redo();

    std::vector<Feature>& features() { return features_; }
    const std::vector<Feature>& features() const { return features_; }

private:
    std::vector<Feature> features_;
    std::vector<std::unique_ptr<Command>> undo_;
    std::vector<std::unique_ptr<Command>> redo_;
};

} // namespace dt
