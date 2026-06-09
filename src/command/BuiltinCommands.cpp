#include "command/BuiltinCommands.h"

#include "command/FeatureCommand.h"
#include "core/CommandRegistry.h"

#include <memory>

namespace dt {

void registerBuiltinCommands() {
    auto& reg = CommandRegistry::instance();

    reg.registerCommand(CommandSpec{
        "create_rectangle_sketch",
        "Create a rectangular sketch profile on a plane. Use this to start a "
        "part from a flat rectangular outline before extruding it.",
        {
            {"width",  "number", "Rectangle width in millimeters", true},
            {"height", "number", "Rectangle height in millimeters", true},
            {"plane",  "string", "Sketch plane: XY, XZ, or YZ", false},
        },
        [](const Params& p) -> std::unique_ptr<Command> {
            return std::make_unique<FeatureCommand>("create_rectangle_sketch", p);
        }});

    reg.registerCommand(CommandSpec{
        "extrude_profile",
        "Extrude an existing sketch profile by a distance to create a 3D solid.",
        {
            {"sketch_id", "integer", "Index of the sketch feature to extrude", true},
            {"distance",  "number",  "Extrusion distance in millimeters", true},
        },
        [](const Params& p) -> std::unique_ptr<Command> {
            return std::make_unique<FeatureCommand>("extrude_profile", p);
        }});
}

} // namespace dt
