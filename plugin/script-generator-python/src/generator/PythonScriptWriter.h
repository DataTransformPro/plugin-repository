#ifndef DTP_PYTHONSCRIPTWRITER_H
#define DTP_PYTHONSCRIPTWRITER_H

#include <string>
#include <string_view>

namespace plg::pyscript {

/**
 * accumulates Python source text line by line, tracking block indentation
 */
class PythonScriptWriter {
   public:
    PythonScriptWriter() = default;

    void comment(std::string_view text);

    void line(std::string_view text);

    void blank();

    void assign(std::string_view name, std::string_view expr);

    void beginBlock(std::string_view opener);

    void endBlock(std::string_view closer = {});

    const std::string& text() const;

    static std::string quote(std::string_view text);

    static std::string makeName(std::string_view text);

   private:
    std::string _text;
    unsigned _indent{0};
};

}  // namespace plg::pyscript

#endif  // DTP_PYTHONSCRIPTWRITER_H
