#ifndef DTP_PYTHONSCRIPTGENERATOR_H
#define DTP_PYTHONSCRIPTGENERATOR_H

#include "dtp/ScriptPluginInterface.h"

#include <QTextDocument>

namespace plg::pyscript {

class PythonScriptWriter;

/**
 * writes a Python script that loads a data file and leaves summary statistics for each column in
 * module level variables, e.g. age_mean, age_median. Uses the standard library only
 */
class PythonScriptGenerator {
   public:
    PythonScriptGenerator(const api::ScriptSpec& spec, const api::FileReport& fileReport);

    void generate(QTextDocument& script) const;

    PythonScriptGenerator(const PythonScriptGenerator&) = delete;

    PythonScriptGenerator(PythonScriptGenerator&&) = delete;

    PythonScriptGenerator& operator=(const PythonScriptGenerator&) = delete;

    PythonScriptGenerator& operator=(PythonScriptGenerator&&) = delete;

   private:
    void writeHeader(PythonScriptWriter& writer) const;

    void writeImports(PythonScriptWriter& writer) const;

    void writeLoad(PythonScriptWriter& writer) const;

    void writeFileSummary(PythonScriptWriter& writer) const;

    void writeHelperFunctions(PythonScriptWriter& writer) const;

    void writeStatsFunctions(PythonScriptWriter& writer) const;

    void writeColumnVariables(PythonScriptWriter& writer) const;

    const api::ScriptSpec& _spec;
    const api::FileReport& _fileReport;
};

}  // namespace plg::pyscript

#endif  // DTP_PYTHONSCRIPTGENERATOR_H
