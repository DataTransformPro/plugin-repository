#ifndef DTP_RSCRIPTWRITER_H
#define DTP_RSCRIPTWRITER_H

#include <string>
#include <string_view>

namespace plg::rscript {

/**
 * accumulates R source text line by line, tracking block indentation
 */
class RScriptWriter {
   public:
    RScriptWriter() = default;

    void comment(std::string_view text);

    void line(std::string_view text);

    void blank();

    void assign(std::string_view name, std::string_view expr);

    void beginBlock(std::string_view opener);

    void endBlock(std::string_view closer = "}");

    const std::string& text() const;

    static std::string quote(std::string_view text);

    static std::string makeName(std::string_view text);

   private:
    std::string _text;
    unsigned _indent{0};
};

}  // namespace plg::rscript

#endif  // DTP_RSCRIPTWRITER_H
