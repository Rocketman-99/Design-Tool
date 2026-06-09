#include "command/FeatureCommand.h"

#include "core/Document.h"

namespace dt {

void FeatureCommand::apply(Document& doc) {
    doc.features().push_back(Feature{type_, params_});
}

void FeatureCommand::revert(Document& doc) {
    // FeatureCommand always appends at the end, so revert pops the last feature.
    if (!doc.features().empty()) {
        doc.features().pop_back();
    }
}

} // namespace dt
