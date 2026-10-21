#include "PythonScriptWriter.h"

#include <algorithm>
#include <array>

namespace plg::pyscript {

namespace {
constexpr std::string_view indentUnit = "    ";

// Python 3.10 keywords, which cannot be used as names
constexpr std::array<std::string_view, 35> reservedWords = {
    "False", "None",     "True",  "and",    "as",   "assert", "async",  "await",    "break", "class", "continue", "def",
    "del",   "elif",     "else",  "except", "finally", "for", "from",   "global",   "if",    "import", "in",      "is",
    "lambda", "nonlocal", "not",  "or",     "pass", "raise",  "return", "try",      "while", "with",  "yield"};

// ASCII-only checks: std::isalpha is locale dependent and undefined for negative chars
bool isLetter(const char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isDigit(const char c) {
    return c >= '0' && c <= '9';
}
}  // namespace

void PythonScriptWriter::comment(std::string_view text) {
    if (text.empty()) {
        line("#");
        return;
    }
    line("# " + std::string(text));
}

void PythonScriptWriter::line(std::string_view text) {
    // no indent on empty lines, to avoid trailing whitespace
    if (!text.empty()) {
        for (unsigned i = 0; i < _indent; ++i) {
            _text += indentUnit;
        }
        _text += text;
    }
    _text += '\n';
}

void PythonScriptWriter::blank() {
    _text += '\n';
}

void PythonScriptWriter::assign(std::string_view name, std::string_view expr) {
    line(std::string(name) + " = " + std::string(expr));
}

void PythonScriptWriter::beginBlock(std::string_view opener) {
    line(opener);
    ++_indent;
}

/**
 * ends the current indented block; Python blocks need no closer, so a line is written only when closer is given
 */
void PythonScriptWriter::endBlock(std::string_view closer) {
    if (_indent > 0) {
        --_indent;
    }
    if (!closer.empty()) {
        line(closer);
    }
}

const std::string& PythonScriptWriter::text() const {
    return _text;
}

/**
 * @return text as a double quoted Python string literal, with backslashes, quotes and control characters escaped
 */
std::string PythonScriptWriter::quote(std::string_view text) {
    std::string result;
    result.reserve(text.size() + 2);
    result += '"';
    for (const char c : text) {
        switch (c) {
            case '\\':
                result += "\\\\";
                break;
            case '"':
                result += "\\\"";
                break;
            case '\n':
                result += "\\n";
                break;
            case '\r':
                result += "\\r";
                break;
            case '\t':
                result += "\\t";
                break;
            default:
                result += c;
        }
    }
    result += '"';
    return result;
}

/**
 * converts text to a valid ASCII Python identifier: invalid characters become "_", an empty name or one
 * starting with a digit is prefixed with "x" and keywords are suffixed with "_"
 */
std::string PythonScriptWriter::makeName(std::string_view text) {
    std::string name;
    name.reserve(text.size() + 1);
    for (const char c : text) {
        name += (isLetter(c) || isDigit(c) || c == '_') ? c : '_';
    }

    if (name.empty() || isDigit(name[0])) {
        name.insert(0, 1, 'x');
    }

    if (std::ranges::find(reservedWords, name) != reservedWords.end()) {
        name += '_';
    }
    return name;
}

}  // namespace plg::pyscript
