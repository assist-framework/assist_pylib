#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/TextFile.h>
#include <fstream>
#include <sstream>
#include <iostream>

namespace assist::pylib {

/**
 * @class PyExecuteFile
 * @brief Executes a Python script when a file is specified and updated.
 *
 * This class extends assist::core::TaskNode and enables automatic execution
 * of a Python script whenever the file path parameter (`filename`) changes.
 *
 * When a new file path is assigned to `d_filename`, the class reads the file content
 * and executes it using the AssistPython interpreter.
 */
class PyExecuteFile : public assist::core::TaskNode {
public:

    /**
     * @brief Parameter representing the Python script file to execute.
     *
     * This parameter holds a filename (core::Filename) and is monitored for changes.
     * When modified, the specified Python file is read and executed.
     */
    Params<core::Filename> d_filename;

    /**
     * @brief Constructor.
     *
     * Initializes the `filename` parameter and attaches a callback function
     * that triggers the execution of the Python script whenever the parameter changes.
     */
    PyExecuteFile()
        : d_filename(_init("filename", "Python File"))
    {
        // Callback executed whenever the filename parameter is updated
        d_filename.add_callback([this]() {
            const std::string & path = d_filename.getValue().getFullPath();

            if (path.empty()) {
                std::cerr << "[PyExecuteFile] No file specified." << std::endl;
                return;
            }

            // Read the Python file content
            std::ifstream file(path);
            if (!file.is_open()) {
                std::cerr << "[PyExecuteFile] Failed to open file: " << path << std::endl;
                return;
            }

            std::stringstream buffer;
            buffer << file.rdbuf();
            std::string script = buffer.str();
            file.close();

            if (script.empty()) {
                std::cerr << "[PyExecuteFile] The file is empty: " << path << std::endl;
                return;
            }

            // Execute the Python script using the embedded interpreter
            assist::pylib::AssistPython::executeCommand(script);
        });
    }


    const char * getHelp() const override {
        return R"md(
    # PyExecuteFile

    Executes a Python script from a specified file whenever the **filename** parameter changes.
    Reads the file content and runs it using the embedded `AssistPython` interpreter.

    **Parameter:**
    - `filename` (`core::Filename`) - Path to the Python script to execute.

    Ideal for integrating simple Python logic directly into Assist workflows.
    )md";
    }

};

} // namespace assist::pylib
