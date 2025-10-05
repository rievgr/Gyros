#include "Gyros/FileUtil.h"
#include "Gyros/common.h"
#include "Gyros/Window/Window.h"
#include <fstream>

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <Windows.h>

namespace Gyros {

	void WriteFile(std::filesystem::path filePath, const std::string& data) {
		std::ofstream outStream(filePath);
		THROW_IFN_MESSAGE(outStream.is_open(), "Can't write to file {}", filePath.string());

		outStream << data;
		outStream.close();
		return;
	}

	std::string ReadFile(std::filesystem::path filePath) {
		std::string buffer;
		std::ifstream inputStream(filePath, std::ios::in);

		THROW_IFN_MESSAGE(inputStream.is_open(), "Can't read from file {}", filePath.string());
		inputStream.seekg(0, std::ios::end);
		size_t fileSize = inputStream.tellg();

		buffer.resize(fileSize);
		inputStream.seekg(0);
		inputStream.read(&buffer[0], fileSize);
		return std::move(buffer);
	}

	std::optional<std::filesystem::path> OpenFile(const char* filter) {
		OPENFILENAMEA ofn;
		CHAR szFile[512] = { 0 };
		ZeroMemory(&ofn, sizeof(OPENFILENAMEA));

		ofn.lStructSize = sizeof(OPENFILENAMEA);
		ofn.hwndOwner = glfwGetWin32Window(Window::GetCurrent().GetHandle());
		ofn.lpstrFile = szFile;
		ofn.nMaxFile = sizeof(szFile);
		ofn.lpstrFilter = filter;
		ofn.nFilterIndex = 1;
		ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
		if (GetOpenFileNameA(&ofn) == TRUE) {
			return std::filesystem::path(ofn.lpstrFile);
		}

		return std::optional<std::filesystem::path>();
	}

	std::optional<std::filesystem::path> SaveFile(const char* filter) {
		OPENFILENAMEA ofn;
		CHAR szFile[512] = { 0 };
		ZeroMemory(&ofn, sizeof(OPENFILENAMEA));

		ofn.lStructSize = sizeof(OPENFILENAMEA);
		ofn.hwndOwner = glfwGetWin32Window(Window::GetCurrent().GetHandle());
		ofn.lpstrFile = szFile;
		ofn.nMaxFile = sizeof(szFile);
		ofn.lpstrFilter = filter;
		ofn.nFilterIndex = 1;
		ofn.Flags = OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
		if (GetOpenFileNameA(&ofn) == TRUE) {
			return std::filesystem::path(ofn.lpstrFile);
		}

		return std::optional<std::filesystem::path>();
	}
}