//Simple event system, all events implement Event, to handle events: Create an implementation of EventHandler, and push it to the dispatcher for all the event types it handles
//The return value of HandleEvent indicates wheter we handled the event or simply let is pass through. A handled event is still propagated but the handled flag is set to true.

#pragma once

#include "Gyros/common.h"

#include <typeindex>
#include <string>
#include <list>
#include <unordered_map>
#include <vector>

namespace Gyros {

	class Event {
	protected:
		std::type_index m_eventType;
		std::string m_debugName;

	public:
		bool handled;

		Event(std::type_index eventType, const std::string& debugName, bool handled = false)
			: m_eventType(eventType), m_debugName(debugName), handled(handled) {}

		std::type_index GetEventType() const {
			return m_eventType;
		}

		const std::string& GetDebugName() const {
			return m_debugName;
		}

		virtual std::string ToString() const {
			return m_debugName;
		}
	};

	class EventHandler {
	public:
		virtual bool HandleEvent(Event& event) = 0;
	};

	class EventDispatcher {
	private:
		std::list<Ref<EventHandler>> m_handlers;
	public:
		bool DispatchEvent(Event& event);
		void PushHandlerFront(Ref<EventHandler> handler);
		void PushHandlerBack(Ref<EventHandler> handler);
	};
}