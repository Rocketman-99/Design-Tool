#pragma once

#include "core/Command.h"

#include <string>

namespace dt {

// A generic creation command: it appends a Feature to the document's history
// and removes it on revert. Most "add geometry" operations (sketch, extrude,
// revolve, ...) are recorded this way; the geometry kernel recomputes the solid
// by replaying the feature list. This keeps the journal/undo logic independent
// of the (heavy) BREP kernel so the core stays small and testable.
class FeatureCommand : public Command {
public:
    FeatureCommand(std::string type, Params params)
        : type_(std::move(type)), params_(std::move(params)) {}

    std::string name() const override { return type_; }
    void apply(Document& doc) override;
    void revert(Document& doc) override;

private:
    std::string type_;
    Params params_;
};

} // namespace dt
