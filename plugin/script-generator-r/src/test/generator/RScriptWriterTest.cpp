#include <catch2/catch_test_macros.hpp>

#include "../../generator/RScriptWriter.h"

using namespace plg::rscript;

TEST_CASE("a new writer has no text", "[RScriptWriter]") {
    const RScriptWriter writer;
    REQUIRE(writer.text().empty());
}

TEST_CASE("comment prefixes text with a hash", "[RScriptWriter]") {
    RScriptWriter writer;
    writer.comment("load data");
    writer.comment("");
    REQUIRE(writer.text() == "# load data\n#\n");
}

TEST_CASE("line and blank append newline terminated lines", "[RScriptWriter]") {
    RScriptWriter writer;
    writer.line("x <- 1");
    writer.blank();
    writer.line("print(x)");
    REQUIRE(writer.text() == "x <- 1\n\nprint(x)\n");
}

TEST_CASE("assign writes an R assignment", "[RScriptWriter]") {
    RScriptWriter writer;
    writer.assign("total", "sum(x)");
    REQUIRE(writer.text() == "total <- sum(x)\n");
}

TEST_CASE("blocks indent their contents by two spaces per level", "[RScriptWriter]") {
    RScriptWriter writer;
    writer.beginBlock("f <- function(x) {");
    writer.beginBlock("if (x) {");
    writer.line("1");
    writer.endBlock();
    writer.endBlock();
    writer.line("f(TRUE)");
    REQUIRE(writer.text() == "f <- function(x) {\n  if (x) {\n    1\n  }\n}\nf(TRUE)\n");
}

TEST_CASE("endBlock writes a custom closer", "[RScriptWriter]") {
    RScriptWriter writer;
    writer.beginBlock("list(");
    writer.line("a = 1");
    writer.endBlock(")");
    REQUIRE(writer.text() == "list(\n  a = 1\n)\n");
}

TEST_CASE("empty lines inside a block have no trailing whitespace", "[RScriptWriter]") {
    RScriptWriter writer;
    writer.beginBlock("{");
    writer.line("");
    writer.endBlock();
    REQUIRE(writer.text() == "{\n\n}\n");
}

TEST_CASE("an unmatched endBlock does not underflow the indent", "[RScriptWriter]") {
    RScriptWriter writer;
    writer.endBlock();
    writer.line("x");
    REQUIRE(writer.text() == "}\nx\n");
}

TEST_CASE("quote wraps text in double quotes", "[RScriptWriter]") {
    REQUIRE(RScriptWriter::quote("abc") == "\"abc\"");
    REQUIRE(RScriptWriter::quote("") == "\"\"");
}

TEST_CASE("quote escapes backslashes, quotes and control characters", "[RScriptWriter]") {
    REQUIRE(RScriptWriter::quote("C:\\data") == R"("C:\\data")");
    REQUIRE(RScriptWriter::quote("say \"hi\"") == R"("say \"hi\"")");
    REQUIRE(RScriptWriter::quote("a\nb\rc\td") == R"("a\nb\rc\td")");
}

TEST_CASE("makeName keeps valid names unchanged", "[RScriptWriter]") {
    REQUIRE(RScriptWriter::makeName("age") == "age");
    REQUIRE(RScriptWriter::makeName("first_name.2") == "first_name.2");
    REQUIRE(RScriptWriter::makeName(".hidden") == ".hidden");
}

TEST_CASE("makeName replaces invalid characters with a dot", "[RScriptWriter]") {
    REQUIRE(RScriptWriter::makeName("my-col") == "my.col");
    REQUIRE(RScriptWriter::makeName("first name") == "first.name");
    REQUIRE(RScriptWriter::makeName("caf\xC3\xA9") == "caf..");
}

TEST_CASE("makeName prefixes an invalid start with X", "[RScriptWriter]") {
    REQUIRE(RScriptWriter::makeName("1st") == "X1st");
    REQUIRE(RScriptWriter::makeName("_id") == "X_id");
    REQUIRE(RScriptWriter::makeName(".5") == "X.5");
    REQUIRE(RScriptWriter::makeName("") == "X");
}

TEST_CASE("makeName suffixes reserved words with a dot", "[RScriptWriter]") {
    REQUIRE(RScriptWriter::makeName("if") == "if.");
    REQUIRE(RScriptWriter::makeName("TRUE") == "TRUE.");
    REQUIRE(RScriptWriter::makeName("NA_real_") == "NA_real_.");
    REQUIRE(RScriptWriter::makeName("iff") == "iff");
}
