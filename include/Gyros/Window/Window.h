//GLFW window wrapper and various window event implementation. 
//Any rendering code should be between StartFrame, EndFrame calls.

#pragma once

#include "Gyros/Event/Event.h"
#include "Gyros/Window/Layer/Layer.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace Gyros {

	constexpr glm::vec2 INVALID_CURSOR_POSITION = glm::vec2(9999999, 9999999);

	class Window : public std::enable_shared_from_this<Window> {
		friend static void ResizeCallback(GLFWwindow*,int,int);
	private:
		GLFWwindow* m_handle;
		LayerStack m_layers;
		EventDispatcher m_dispatcher;

		glm::uvec2 m_size;
	public:
		Window(unsigned int width, unsigned int height, const std::string& title);
		~Window();

		GLFWwindow* GetHandle() const {
			return m_handle;
		}

		LayerStack& GetLayerStack() {
			return m_layers;
		}

		EventDispatcher& GetEventDispatcher() {
			return m_dispatcher;
		}

		glm::uvec2 GetSize() const {
			return m_size;
		}

		std::string GetTitle() const;
		void SetTitle(const std::string& title) const;

		bool ShouldClose() const;
		bool IsKeyPressed(int keyCode) const;
		bool IsMouseButtonPressed(int keyCode) const;

		glm::vec2 GetCursorPosition() const;

		void StartFrame();
		void EndFrame();

		bool DispatchEvent(Event& event);

		static Window& GetFromHandle(GLFWwindow* handle);
		static Window& GetCurrent();
	};

	//WINDOW EVENTS --------------------------------------------------------------------------------------------------------------------------------------

	class WindowEvent : public Event {
	protected:
		Window* m_window;
	public:
		WindowEvent(std::type_index eventType, const std::string& debugName, Window* window, bool handled = false)
			: Event(eventType, debugName, handled), m_window(window) {}

		Window& GetWindow() {
			return *m_window;
		}
	};

	class WindowResizeEvent : public WindowEvent {
	public:
		glm::uvec2 size;

		WindowResizeEvent(Window* window, glm::uvec2 size, bool handled = false)
			: WindowEvent(std::type_index(typeid(WindowResizeEvent)), "WindowResizeEvent", window, handled), size(size) { }

		std::string ToString() const override {
			return std::format("{}:[{},{}]", m_debugName, size.x, size.y);
		}
	};

	class KeyUseEvent : public WindowEvent {
	public:
		int keyCode;
		int action;

		KeyUseEvent(Window* window, int keyCode, int action, bool handled = false)
			: WindowEvent(std::type_index(typeid(KeyUseEvent)), "KeyUseEvent", window, handled), keyCode(keyCode), action(action) {}

		std::string ToString() const override {
			return std::format("{}:[{},{}]", m_debugName,keyCode,action);
		}
	};

	class MouseButtonUseEvent : public WindowEvent {
	public:
		int button;
		int action;

		MouseButtonUseEvent(Window* window, int button, int action, bool handled = false)
			: WindowEvent(std::type_index(typeid(MouseButtonUseEvent)), "MouseButtonUseEvent", window, handled), button(button), action(action) {
		}

		std::string ToString() const override {
			return std::format("{}:[{},{}]", m_debugName, button, action);
		}
	};

	class MouseMoveEvent : public WindowEvent {
	public:
		glm::vec2 position;

		MouseMoveEvent(Window* window, glm::vec2 position, bool handled = false)
			: WindowEvent(std::type_index(typeid(MouseMoveEvent)), "MouseMoveEvent", window, handled), position(position) {
		}

		std::string ToString() const override {
			return std::format("{}:[{:1f},{:1f}]", m_debugName, position.x, position.y);
		}
	};

	class MouseScrollEvent : public WindowEvent {
	public:
		glm::vec2 scroll;

		MouseScrollEvent(Window* window, glm::vec2 scroll, bool handled = false)
			: WindowEvent(std::type_index(typeid(MouseScrollEvent)), "MouseScrollEvent", window, handled), scroll(scroll) {
		}

		std::string ToString() const override {
			return std::format("{}:[{:1f},{:1f}]", m_debugName, scroll.x, scroll.y);
		}
	};

	inline const std::type_index WINDOW_RESIZE_EVENT_TYPE = std::type_index(typeid(WindowResizeEvent));
	inline const std::type_index KEY_USE_EVENT_TYPE = std::type_index(typeid(KeyUseEvent));
	inline const std::type_index MOUSE_BUTTON_EVENT_TYPE = std::type_index(typeid(MouseButtonUseEvent));
	inline const std::type_index MOUSE_MOVE_EVENT_TYPE = std::type_index(typeid(MouseMoveEvent));
	inline const std::type_index MOUSE_SCROLL_EVENT_TYPE = std::type_index(typeid(MouseScrollEvent));
}