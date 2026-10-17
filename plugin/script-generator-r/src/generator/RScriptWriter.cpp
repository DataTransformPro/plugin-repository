#include "RScriptWriter.h"

#include <algorithm>
#include <array>

namespace plg::rscript {

namespace {
constexpr std::string_view indentUnit = "  ";

// R reserved words, which make.names() suffixes with "." to keep them usable as names
constexpr std::array<std::string_view, 19> reservedWords = {
    "if",   "else", "repeat", "while", "function",    "for",      "next",          "break",       "TRUE", "FALSE",
    "NULL", "Inf",  "NaN",    "NA",    "NA_integer_", "NA_real_", "NA_character_", "NA_complex_", "in"};

// ASCII-only checks: std::isalpha is locale dependent and undefined for negative chars
bool isLetter(const char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isDigit(const char c) {
    return c >= '0' && c <= '9';
}
}  // namespace

void RScriptWriter::comment(std::string_view text) {
    if (text.empty()) {
        line("#");
        return;
    }
    line("# " + std::string(text));
}

void RScriptWriter::line(std::string_view text) {
    // no indent on empty lines, to avoid trailing whitespace
    if (!text.empty()) {
        for (unsigned i = 0; i < _indent; ++i) {
            _text += indentUnit;
        }
        _text += text;
    }
    _text += '\n';
}

void RScriptWriter::blank() {
    _text += '\n';
}

void RScriptWriter::assign(std::string_view name, std::string_view expr) {
    line(std::string(name) + " <- " + std::string(expr));
}

void RScriptWriter::beginBlock(std::string_view opener) {
    line(opener);
    ++_indent;
}

void RScriptWriter::endBlock(std::string_view closer) {
    if (_indent > 0) {
        --_indent;
    }
    line(closer);
}

const std::string& RScriptWriter::text() const {
    return _text;
}

/**
 * @return text as a double quoted R string literal, with backslashes, quotes and control characters escaped
 */
std::string RScriptWriter::quote(std::string_view text) {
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
 * converts text to a syntactically valid R name, following the rules of R's make.names():
 * invalid characters become ".", an invalid start is prefixed with "X" and reserved words are suffixed with "."
 */
std::string RScriptWriter::makeName(std::string_view text) {
    std::string name;
    name.reserve(text.size() + 1);
    for (const char c : text) {
        name += (isLetter(c) || isDigit(c) || c == '.' || c == '_') ? c : '.';
    }

    // a name must start with a letter, or a "." not followed by a digit
    const bool validStart = !name.empty() && (isLetter(name[0]) || (name[0] == '.' && !(name.size() > 1 && isDigit(name[1]))));
    if (!validStart) {
        name.insert(0, 1, 'X');
    }

    if (std::ranges::find(reservedWords, name) != reservedWords.end()) {
        name += '.';
    }
    return name;
}

}  // namespace plg::rscript
