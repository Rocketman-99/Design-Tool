// Self-contained tests for the command/registry/journal core.
// No external test framework so the core builds with just a C++17 compiler.

#include "command/BuiltinCommands.h"
#include "core/CommandRegistry.h"
#include "core/Document.h"

#include <iostream>
#include <string>

using namespace dt;

static int g_failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::cerr << "FAIL: " #cond " (line " << __LINE__ << ")\n";      \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

int main() {
    registerBuiltinCommands();
    auto& reg = CommandRegistry::instance();

    // Registry knows the built-in commands.
    CHECK(reg.has("create_rectangle_sketch"));
    CHECK(reg.has("extrude_profile"));
    CHECK(!reg.has("does_not_exist"));

    Document doc;

    // Both the GUI and the AI copilot drive the model the same way:
    // registry.create(name, params) -> document.execute(cmd).
    Params rect{{"width", 50.0}, {"height", 30.0}, {"plane", std::string("XY")}};
    doc.execute(reg.create("create_rectangle_sketch", rect));
    CHECK(doc.features().size() == 1);

    Params ext{{"sketch_id", static_cast<long long>(0)}, {"distance", 10.0}};
    doc.execute(reg.create("extrude_profile", ext));
    CHECK(doc.features().size() == 2);
    CHECK(doc.features().back().type == "extrude_profile");

    // Journal-based undo / redo.
    CHECK(doc.undo());
    CHECK(doc.features().size() == 1);
    CHECK(doc.redo());
    CHECK(doc.features().size() == 2);

    // Undo past the beginning is a no-op that returns false.
    CHECK(doc.undo());
    CHECK(doc.undo());
    CHECK(!doc.undo());
    CHECK(doc.features().empty());

    // AI tool schemas are generated from the very same registry.
    const std::string schema = reg.toolSchemasJson();
    CHECK(schema.find("\"extrude_profile\"") != std::string::npos);
    CHECK(schema.find("\"distance\"") != std::string::npos);
    CHECK(schema.find("\"input_schema\"") != std::string::npos);
    CHECK(schema.find("\"required\"") != std::string::npos);

    if (g_failures == 0) {
        std::cout << "All core tests passed.\n";
        return 0;
    }
    std::cerr << g_failures << " test(s) failed.\n";
    return 1;
}
