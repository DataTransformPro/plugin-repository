#include <catch2/catch_test_macros.hpp>

#include "../../generator/PythonScriptWriter.h"

using namespace plg::pyscript;

TEST_CASE("a new writer has no text", "[PythonScriptWriter]") {
    const PythonScriptWriter writer;
    REQUIRE(writer.text().empty());
}

TEST_CASE("comment prefixes text with a hash", "[PythonScriptWriter]") {
    PythonScriptWriter writer;
    writer.comment("load data");
    writer.comment("");
    REQUIRE(writer.text() == "# load data\n#\n");
}

TEST_CASE("line and blank append newline terminated lines", "[PythonScriptWriter]") {
    PythonScriptWriter writer;
    writer.line("x = 1");
    writer.blank();
    writer.line("y = x");
    REQUIRE(writer.text() == "x = 1\n\ny = x\n");
}

TEST_CASE("assign writes a Python assignment", "[PythonScriptWriter]") {
    PythonScriptWriter writer;
    writer.assign("total", "sum(x)");
    REQUIRE(writer.text() == "total = sum(x)\n");
}

TEST_CASE("blocks indent their contents by four spaces per level", "[PythonScriptWriter]") {
    PythonScriptWriter writer;
    writer.beginBlock("def f(x):");
    writer.beginBlock("if x:");
    writer.line("return 1");
    writer.endBlock();
    writer.endBlock();
    writer.line("f(True)");
    REQUIRE(writer.text() == "def f(x):\n    if x:\n        return 1\nf(True)\n");
}

TEST_CASE("endBlock writes a closer only when one is given", "[PythonScriptWriter]") {
    PythonScriptWriter writer;
    writer.beginBlock("values = [");
    writer.line("1,");
    writer.endBlock("]");
    REQUIRE(writer.text() == "values = [\n    1,\n]\n");
}

TEST_CASE("empty lines inside a block have no trailing whitespace", "[PythonScriptWriter]") {
    PythonScriptWriter writer;
    writer.beginBlock("if x:");
    writer.line("");
    writer.endBlock();
    REQUIRE(writer.text() == "if x:\n\n");
}

TEST_CASE("an unmatched endBlock does not underflow the indent", "[PythonScriptWriter]") {
    PythonScriptWriter writer;
    writer.endBlock();
    writer.line("x");
    REQUIRE(writer.text() == "x\n");
}

TEST_CASE("quote wraps text in double quotes", "[PythonScriptWriter]") {
    REQUIRE(PythonScriptWriter::quote("abc") == "\"abc\"");
    REQUIRE(PythonScriptWriter::quote("") == "\"\"");
}

TEST_CASE("quote escapes backslashes, quotes and control characters", "[PythonScriptWriter]") {
    REQUIRE(PythonScriptWriter::quote("C:\\data") == R"("C:\\data")");
    REQUIRE(PythonScriptWriter::quote("say \"hi\"") == R"("say \"hi\"")");
    REQUIRE(PythonScriptWriter::quote("a\nb\rc\td") == R"("a\nb\rc\td")");
}

TEST_CASE("makeName keeps valid names unchanged", "[PythonScriptWriter]") {
    REQUIRE(PythonScriptWriter::makeName("age") == "age");
    REQUIRE(PythonScriptWriter::makeName("first_name2") == "first_name2");
    REQUIRE(PythonScriptWriter::makeName("_id") == "_id");
}

TEST_CASE("makeName replaces invalid characters with an underscore", "[PythonScriptWriter]") {
    REQUIRE(PythonScriptWriter::makeName("my-col") == "my_col");
    REQUIRE(PythonScriptWriter::makeName("first name.x") == "first_name_x");
    REQUIRE(PythonScriptWriter::makeName("caf\xC3\xA9") == "caf__");
}

TEST_CASE("makeName prefixes an empty name or a leading digit with x", "[PythonScriptWriter]") {
    REQUIRE(PythonScriptWriter::makeName("1st") == "x1st");
    REQUIRE(PythonScriptWriter::makeName("") == "x");
}

TEST_CASE("makeName suffixes keywords with an underscore", "[PythonScriptWriter]") {
    REQUIRE(PythonScriptWriter::makeName("if") == "if_");
    REQUIRE(PythonScriptWriter::makeName("None") == "None_");
    REQUIRE(PythonScriptWriter::makeName("lambda") == "lambda_");
    REQUIRE(PythonScriptWriter::makeName("iff") == "iff");
}
