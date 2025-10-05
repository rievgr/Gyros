//The rendering pipeline abstracts away all the details and various passes needed for rendering a scene
/*

A pipeline is simply a list of RenderingPasses. Each pass defines a Run and Reset method. The pipeline executes these in order when Run & Reset are called respectively. Reset should always be called before
Run. PipelineData is a wrapper around a map which can hold any type. It is passed to every stage and isn't cleared on reset. While holding shared_ptr<void> to each entry 
(which sometimes has double or even triple indirection (think Ref<Environment>)). Allows all passes to communicate indirectly, without needing to be aware of each other. TypedDataKey<T> is just a nice interface
so that the user doesn't have to specify the type when accessing the map (which would be pointless as the key clearly implies the type in most cases). 

Parameters:
 - OUTPUT_FRAMEBUFFER specifies the framebuffer that rendering passes render to, if any postprocessing passes are used this can't be the default FB.
 - POST_OUTPUT_FRAMEBUFFER specifies the framebuffer post processing rendering passes render to.
 - RENDER_LIST a list of all RenderItems to be rendered, cleared on every call of RenderingPipeling::Reset (will consider using a different data structure to speed up).

RenderItem: Contains all the needed data the pipeline needs to render an item
*/

#pragma once

#include "Gyros/UUID.h"
#include "Gyros/common.h"
#include "Gyros/Render/Camera/Camera.h"
#include "Gyros/Render/RenderUnit.h"
#include "Gyros/Render/Lighting.h"
#include <unordered_map>
#include <vector>
#include <list>
#include <any>

namespace Gyros {

	using DataKey = UUID;

	template <typename T>
	class TypedDataKey {
	public:
		DataKey key;

		TypedDataKey() = default;
		TypedDataKey(DataKey key) : key(key) {}

		TypedDataKey(const TypedDataKey& other) = default;
		TypedDataKey& operator=(const TypedDataKey& other) = default;

		operator DataKey() const {
			return key;
		}
	};

	class PipelineData {
	private:
		std::unordered_map<DataKey, std::any> m_data;

	public:
		bool Contains(DataKey key) const {
			return m_data.contains(key);
		}

		template <typename T> 
		T& Get(TypedDataKey<T> key) {
			THROW_IFN(Contains(key));
			return std::any_cast<T&>(m_data.at(key.key));
		}

		template <typename T>
		T& GetOrDefault(TypedDataKey<T> key) {
			return GetOrDefault<T>(key, T());
		}

		template <typename T, typename U>
		T& GetOrDefault(TypedDataKey<T> key, U&& defaultValue) {
			if (!Contains(key))
				Set<T>(key, std::forward<U>(defaultValue));

			return Get<T>(key);
		}

		template <typename T, typename U>
		void Set(TypedDataKey<T> key, U&& value) {
			m_data[key.key] = std::any(std::forward<U>(value));
		}

		void Remove(DataKey key) {
			m_data.erase(key);
		}
	};

	class RenderingPass {
	public:
		virtual void Reset(PipelineData& data) {}
		virtual void Run(PipelineData& data, Ref<Camera> camera) {}
	};

	constexpr unsigned MAX_DIRECTIONAL_LIGHTS = 5;
	constexpr unsigned MAX_POINT_LIGHTS = 50;
	constexpr unsigned MAX_SPOT_LIGHTS = 50;

	extern const TypedDataKey<std::vector<RenderUnit>> RENDER_LIST;
	extern const TypedDataKey<std::vector<DirectionalLight>> DIRECTIONAL_LIGHTS;
	extern const TypedDataKey<std::vector<PointLight>> POINT_LIGHTS;
	extern const TypedDataKey<std::vector<SpotLight>> SPOT_LIGHTS;

	struct IntermediaryFrameBuffers {
		std::array<Ref<FrameBuffer>, 2> framebuffers;
		int lastUsed = 0;
	};

	extern const TypedDataKey<Ref<FrameBuffer>> OUTPUT_FRAMEBUFFER;
	extern const TypedDataKey<IntermediaryFrameBuffers> INTERMEDIARY_FRAMEBUFFERS;

	class RenderingPipeline {
	private:
		Ref<PipelineData> m_pipelineData;
		std::list<std::unique_ptr<RenderingPass>> m_passes;
	public:
		RenderingPipeline() {
			m_pipelineData = MakeRef<PipelineData>();
		}

		void Run(Ref<Camera> camera);
		void Reset();

		Ref<PipelineData> GetPipelineData() { return m_pipelineData; }

		void PushPassFront(std::unique_ptr<RenderingPass> pass);
		void PushPassBack(std::unique_ptr<RenderingPass> pass);
	};
}