#pragma once

#include "TerminalDisplay.h"

#include "FileSystem.h"

#include <filesystem>

class Application {
public:
	Application();
	~Application() = default;

	void run(std::filesystem::path initialPath = {});

private:
	TerminalDisplay terminalDisplay;
	FileSystem fileSystem;
};
