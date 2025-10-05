#pragma once

#include "Gyros/Event/Event.h"

namespace Gyros {

	class Layer {
	public:
		virtual ~Layer() = default;

		virtual void OnAttach() {}

		virtual void OnFrameStart() {}
		virtual void OnFrameEnd() {}

		virtual bool HandleEvent(Event& event) {
			return false;
		}
	};

	class LayerStack {
	public:
		using LayerList = std::list<std::unique_ptr<Layer>>;
	private:
		LayerList m_layers;

	public:
		bool DispatchEvent(Event& event) {
			for (std::unique_ptr<Layer>& handler : m_layers)
				event.handled = handler->HandleEvent(event) || event.handled;
			return event.handled;
		}

		void OnFrameStart() {
			for (LayerList::reverse_iterator iterator = m_layers.rbegin(); iterator != m_layers.rend(); iterator++)
				(*iterator)->OnFrameStart();
		}

		void OnFrameEnd() {
			for (LayerList::reverse_iterator iterator = m_layers.rbegin(); iterator != m_layers.rend(); iterator++)
				(*iterator)->OnFrameEnd();
		}

		void PushLayerFront(std::unique_ptr<Layer> layer) { layer->OnAttach(); m_layers.push_front(std::move(layer)); }
		void PushLayerBack(std::unique_ptr<Layer> layer) { layer->OnAttach(); m_layers.push_back(std::move(layer)); }
	};
}