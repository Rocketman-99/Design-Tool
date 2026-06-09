#pragma once

namespace dt {

// Register the built-in modeling commands into the global CommandRegistry.
// Call once at startup (GUI and headless/AI entry points both call this).
void registerBuiltinCommands();

} // namespace dt
