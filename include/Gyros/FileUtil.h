#pragma once

#include <filesystem>
#include <optional>

namespace Gyros {

	void WriteFile(std::filesystem::path filePath, const std::string& data);
	std::string ReadFile(std::filesystem::path filePath);

	std::optional<std::filesystem::path> OpenFile(const char* filter);
	std::optional<std::filesystem::path> SaveFile(const char* filter);
}