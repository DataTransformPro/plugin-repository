#ifndef DTP_RSCRIPTGENERATOR_H
#define DTP_RSCRIPTGENERATOR_H

#include "dtp/ScriptPluginInterface.h"

#include <QTextDocument>

namespace plg {
namespace rscript {

class RScriptWriter;

class RScriptGenerator {
   public:
    RScriptGenerator(const api::ScriptSpec& spec, const api::FileReport& fileReport);

    void generate(QTextDocument& script) const;



    RScriptGenerator(const RScriptGenerator&) = delete;

    RScriptGenerator(RScriptGenerator&&) = delete;

    RScriptGenerator& operator=(const RScriptGenerator&) = delete;

    RScriptGenerator& operator=(RScriptGenerator&&) = delete;

   private:
    void writeHeader(RScriptWriter& writer) const;

    void writeLibraries(RScriptWriter& writer) const;

    void writeLoad(RScriptWriter& writer) const;

    void writeTypeConversion(RScriptWriter& writer) const;

    void writeFileSummary(RScriptWriter& writer) const;

    void writeStatsFunctions(RScriptWriter& writer) const;

    void writeColumnVariables(RScriptWriter& writer) const;

    void writePrintOutputs(RScriptWriter& writer) const;

    const api::ScriptSpec& _spec;
    const api::FileReport& _fileReport;
};

}  // namespace rscript
}  // namespace plg

#endif
