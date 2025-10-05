#include "Gyros/Event/Event.h"

namespace Gyros {

	bool EventDispatcher::DispatchEvent(Event& event) {
		for (Ref<EventHandler> handler : m_handlers)
			event.handled = handler->HandleEvent(event) || event.handled;
		return event.handled;
	}

	void EventDispatcher::PushHandlerFront(Ref<EventHandler> handler) {
		m_handlers.push_front(handler);
	}

	void EventDispatcher::PushHandlerBack(Ref<EventHandler> handler) {
		m_handlers.push_back(handler);
	}
}