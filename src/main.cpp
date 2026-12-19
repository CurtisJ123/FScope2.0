#include "Application.h"

#include <ftxui/screen/string.hpp>

#include <Windows.h>
#include <filesystem>
#include <iostream>
#include <string_view>
#include <system_error>
#include <utility>

namespace {

void printHelp(std::ostream& out) {
    out << "FScope " << FSCOPE_VERSION << '\n'
        << "Usage: fscope [directory] | --help | --version\n\n"
        << "  fscope                    Choose a drive to scan.\n"
        << "  fscope .                  Scan the current directory.\n"
        << "  fscope \"C:\\My Projects\"   Scan a specific directory.\n";
}

}

int wmain(int argc, wchar_t* argv[]) {
    SetConsoleOutputCP(CP_UTF8);

    if (argc > 2) {
        std::cerr << "Expected one directory. Quote paths containing spaces.\n";
        return 1;
    }

    std::filesystem::path initialPath;
    if (argc == 2) {
        const std::wstring_view argument = argv[1];

        if (argument == L"--version" || argument == L"-v") {
            std::cout << "FScope " << FSCOPE_VERSION << '\n';
            return 0;
        }

        if (argument == L"--help" || argument == L"-h") {
            printHelp(std::cout);
            return 0;
        }

        if (argument.starts_with(L'-')) {
            std::cerr << "Unknown option: " << ftxui::to_string(argument) << "\n\n";
            printHelp(std::cerr);
            return 1;
        }

        if (argument.empty()) {
            std::cerr << "The directory path cannot be empty.\n";
            return 1;
        }

        std::error_code error;
        initialPath = std::filesystem::absolute(argument, error);
        if (error || !std::filesystem::is_directory(initialPath, error)) {
            std::cerr << "Cannot scan \"" << ftxui::to_string(argument) << "\": "
                      << (error ? error.message() : "Expected a directory.") << '\n';
            return 1;
        }

        if (!initialPath.has_filename() && initialPath.has_relative_path()) {
            initialPath = initialPath.parent_path();
        }
    }

    Application app;
    app.run(std::move(initialPath));

    return 0;
}
