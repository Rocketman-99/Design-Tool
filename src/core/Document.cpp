#include "core/Document.h"

namespace dt {

void Document::execute(std::unique_ptr<Command> cmd) {
    if (!cmd) return;
    cmd->apply(*this);
    undo_.push_back(std::move(cmd));
    redo_.clear();
}

bool Document::undo() {
    if (undo_.empty()) return false;
    auto cmd = std::move(undo_.back());
    undo_.pop_back();
    cmd->revert(*this);
    redo_.push_back(std::move(cmd));
    return true;
}

bool Document::redo() {
    if (redo_.empty()) return false;
    auto cmd = std::move(redo_.back());
    redo_.pop_back();
    cmd->apply(*this);
    undo_.push_back(std::move(cmd));
    return true;
}

} // namespace dt
