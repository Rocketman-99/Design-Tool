#pragma once

#include <string>

namespace dt {

class Document;

// Conversational modeling copilot. Wraps a Claude (Anthropic Messages API) call
// loop where the model's tools ARE the CAD command API, generated from
// CommandRegistry::toolSchemasJson().
//
// Design (see docs/ARCHITECTURE.md, "AI 코파일럿 설계"):
//   model            : claude-opus-4-8
//   thinking         : {type: "adaptive"}
//   output_config    : {effort: "high"}
//   tools            : CommandRegistry::instance().toolSchemasJson()
//   loop             : manual agentic loop -- so we can validate/preview/gate
//                      each command, recompute geometry, and feed errors back
//                      via tool_result {is_error: true}.
//   context          : compact serialization of the feature tree + current
//                      selection, sent in the user/tool_result turn.
//   caching          : stable system prompt + tool defs marked cache_control.
//   streaming        : responses streamed to the chat panel.
//
// STATUS: interface only. The HTTP client (libcurl/cpp-httplib) and the loop
// are not built in this environment. handleUserMessage() is the entry point the
// GUI chat panel will call.
class CopilotAgent {
public:
    virtual ~CopilotAgent() = default;

    // Process one natural-language instruction against `doc`. Implementations
    // run the Claude tool-use loop: each tool_use block is turned into a
    // CommandRegistry::create(name, params) + Document::execute(...).
    virtual void handleUserMessage(const std::string& message, Document& doc) = 0;
};

} // namespace dt
