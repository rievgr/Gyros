#include "Gyros/Window/Window.h"
#include "Gyros/Render/FrameBuffer/FrameBuffer.h"
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <glad/glad.h>
#include <ImGuizmo.h>

namespace Gyros {

	Window& Window::GetFromHandle(GLFWwindow* window) {
		void* userData = glfwGetWindowUserPointer(window);
		THROW_IF(userData == nullptr);

		return *static_cast<Window*>(userData);
	}

	Window& Window::GetCurrent() {
		return GetFromHandle(glfwGetCurrentContext());
	}

	static void ResizeCallback(GLFWwindow* windowHandle, int width, int height) {
		Window& window = Window::GetFromHandle(windowHandle);
		window.m_size = glm::uvec2(width, height);

		WindowResizeEvent event = WindowResizeEvent(&window, glm::uvec2(width, height));
		window.DispatchEvent(event);
	}

	static void KeyUseCallback(GLFWwindow* windowHandle, int keyCode, int scanCode, int action, int mods) {
		Window& window = Window::GetFromHandle(windowHandle);

		KeyUseEvent event = KeyUseEvent(&window, keyCode, action, ImGui::GetIO().WantCaptureKeyboard);
		window.DispatchEvent(event);
	}

	static void MouseButtonCallback(GLFWwindow* windowHandle, int button, int action, int mods) {
		Window& window = Window::GetFromHandle(windowHandle);

		MouseButtonUseEvent event = MouseButtonUseEvent(&window, button, action, ImGui::GetIO().WantCaptureMouse);
		window.DispatchEvent(event);
	}

	static void CursorPositionCallback(GLFWwindow* windowHandle, double x, double y) {
		Window& window = Window::GetFromHandle(windowHandle);

		MouseMoveEvent event = MouseMoveEvent(&window, glm::vec2(x,y), ImGui::GetIO().WantCaptureMouse);
		window.DispatchEvent(event);
	}

	static void MouseScrollCallback(GLFWwindow* windowHandle, double x, double y) {
		Window& window = Window::GetFromHandle(windowHandle);

		MouseScrollEvent event = MouseScrollEvent(&window, glm::vec2(x, y), ImGui::GetIO().WantCaptureMouse);
		window.DispatchEvent(event);
	}

	Window::Window(unsigned int width, unsigned int height, const std::string& title) : m_size(width, height) {
		GLFWwindow* windowHandle = glfwCreateWindow(m_size.x, m_size.y, title.c_str(), nullptr, nullptr);
		THROW_IF(windowHandle == nullptr);

		glfwMakeContextCurrent(windowHandle);
		m_handle = windowHandle;

		glfwSetWindowUserPointer(windowHandle, this);
		glfwSetWindowSizeCallback(windowHandle, ResizeCallback);
		glfwSetKeyCallback(windowHandle, KeyUseCallback);
		glfwSetMouseButtonCallback(windowHandle, MouseButtonCallback);
		glfwSetCursorPosCallback(windowHandle, CursorPositionCallback);
		glfwSetScrollCallback(windowHandle, MouseScrollCallback);
	}

	Window::~Window() {
		glfwDestroyWindow(m_handle);
	}

	std::string Window::GetTitle() const {
		return glfwGetWindowTitle(m_handle);
	}

	void Window::SetTitle(const std::string& title) const {
		return glfwSetWindowTitle(m_handle, title.c_str());
	}

	bool Window::ShouldClose() const {
		return glfwWindowShouldClose(m_handle);
	}

	bool Window::IsKeyPressed(int keyCode) const {
		return glfwGetKey(m_handle, keyCode) == GLFW_PRESS;
	}

	bool Window::IsMouseButtonPressed(int keyCode) const {
		return glfwGetMouseButton(m_handle, keyCode) == GLFW_PRESS;
	}

	glm::vec2 Window::GetCursorPosition() const {
		glm::dvec2 cursorPosition;
		glfwGetCursorPos(m_handle, &cursorPosition.x, &cursorPosition.y);

		return cursorPosition;
	}

	void Window::StartFrame() {
		FrameBuffer::GetDefault()->Bind(true);
		
		FrameBuffer::GetDefault()->ClearAttachment(FBAttachment::COLOR_0, glm::vec4(1,0,1,1));
		FrameBuffer::GetDefault()->ClearAttachment(FBAttachment::STENCIL, 0xFF);
		FrameBuffer::GetDefault()->ClearAttachment(FBAttachment::DEPTH, 1.0f);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		ImGuizmo::BeginFrame();

		m_layers.OnFrameStart();
	}

	void Window::EndFrame() {
		m_layers.OnFrameEnd();

		FrameBuffer::GetDefault()->Bind(true);

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwPollEvents();
		glfwSwapBuffers(m_handle);
	}

	bool Window::DispatchEvent(Event& event) {
		m_dispatcher.DispatchEvent(event);
		m_layers.DispatchEvent(event);
		return event.handled;
	}
}