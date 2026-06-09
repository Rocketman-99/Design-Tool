#include "core/CommandRegistry.h"

#include <sstream>

namespace dt {

CommandRegistry& CommandRegistry::instance() {
    static CommandRegistry registry;
    return registry;
}

void CommandRegistry::registerCommand(CommandSpec spec) {
    specs_[spec.name] = std::move(spec);
}

bool CommandRegistry::has(const std::string& name) const {
    return specs_.find(name) != specs_.end();
}

std::unique_ptr<Command> CommandRegistry::create(const std::string& name,
                                                 const Params& p) const {
    auto it = specs_.find(name);
    if (it == specs_.end() || !it->second.factory) return nullptr;
    return it->second.factory(p);
}

namespace {

std::string jsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\t': out += "\\t";  break;
            case '\r': out += "\\r";  break;
            default:   out += c;       break;
        }
    }
    return out;
}

} // namespace

std::string CommandRegistry::toolSchemasJson() const {
    std::ostringstream os;
    os << '[';
    bool firstCmd = true;
    for (const auto& [name, spec] : specs_) {
        if (!firstCmd) os << ',';
        firstCmd = false;

        os << "{\"name\":\"" << jsonEscape(spec.name) << "\",";
        os << "\"description\":\"" << jsonEscape(spec.description) << "\",";
        os << "\"input_schema\":{\"type\":\"object\",\"properties\":{";

        bool firstProp = true;
        for (const auto& ps : spec.params) {
            if (!firstProp) os << ',';
            firstProp = false;
            os << '"' << jsonEscape(ps.name) << "\":{"
               << "\"type\":\"" << jsonEscape(ps.type) << "\","
               << "\"description\":\"" << jsonEscape(ps.description) << "\"}";
        }

        os << "},\"required\":[";
        bool firstReq = true;
        for (const auto& ps : spec.params) {
            if (!ps.required) continue;
            if (!firstReq) os << ',';
            firstReq = false;
            os << '"' << jsonEscape(ps.name) << '"';
        }
        os << "]}}";
    }
    os << ']';
    return os.str();
}

} // namespace dt
