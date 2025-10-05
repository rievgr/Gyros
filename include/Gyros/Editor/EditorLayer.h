#pragma once

#include "Gyros/Scene/Scene.h"
#include "Gyros/Entity/Component/NameComponent.h"
#include "Gyros/Render/Pipeline/Pipeline.h"
#include "Gyros/Render/Pipeline/LDRConversionPass.h"
#include <imgui.h>
#include <ImGuizmo.h>
#include <unordered_set>

#include "Gyros/Render/Pipeline/PixelPickingPass.h"

namespace Gyros {

	class AssetInterface;
	class ComponentInterface;

	inline constexpr ImGuizmo::OPERATION INVALID_GIZMO_OPERATION = static_cast<ImGuizmo::OPERATION>(-1);

	class EditorLayer : public Layer {
	private:
		std::unordered_map<AssetType, UniqueRef<AssetInterface>> m_assetInterfaces;
		std::unordered_map<ComponentType, UniqueRef<ComponentInterface>> m_componentInterfaces;

		Ref<Scene> m_context;
		Ref<Camera> m_editorCamera;
		Ref<RenderingPipeline> m_pipeline;

		EntityID m_selectedEntity = INVALID_ENTITY;
		Ref<EntityRegistry> m_entityClipboard;

		ImGuizmo::OPERATION m_gizmoOperation = INVALID_GIZMO_OPERATION;
	public:
		EditorLayer(const Ref<Scene>& context, const Ref<Camera>& editorCamera, const Ref<RenderingPipeline>& pipeline) 
			: m_context(context), m_editorCamera(editorCamera), m_pipeline(pipeline) {
			pipeline->PushPassBack(MakeUniqueRef<PixelPickingPass>());
		}

		const Ref<Scene>& GetContext() { return m_context; }
		const Ref<Camera>& GetEditorCamera() { return m_editorCamera; }

		void SetContext(const Ref<Scene>& context) { m_context = context; }
		void SetEditorCamera(const Ref<Camera>& editorCamera) { m_editorCamera = editorCamera; }
		void SetPipeline(const Ref<RenderingPipeline>& pipeline) { m_pipeline = pipeline; }

		void SelectEntity(EntityID entity = INVALID_ENTITY) { m_selectedEntity = entity; }

		void RegisterAssetInterface(AssetType type, UniqueRef<AssetInterface> interface) { m_assetInterfaces.insert(std::make_pair(type, std::move(interface))); }
		void RegisterComponentInterface(ComponentType type, UniqueRef<ComponentInterface> interface) { m_componentInterfaces.insert(std::make_pair(type, std::move(interface))); }

		void OnFrameStart() override;
		void OnFrameEnd() override;

		bool HandleEvent(Event& event) override;
	private:
		UUID PixelPick();

		void RenderAssetManagerPanel();
		void RenderSceneGraphPanel();
		void RenderSceneGraphChildren(EntityID parent);

		void RenderEntityPanel(EntityID entity);

		void RenderTransformationGizmo(EntityID entity);
	};

	class AssetInterface {
	protected:
		std::string m_displayName;
		bool m_supportsImporting;
	public:
		AssetInterface(const std::string displayName, bool supportsImporting) : m_displayName(displayName), m_supportsImporting(supportsImporting) {}

		const std::string& GetDisplayName() const { 
			return m_displayName; 
		}

		bool IsImportingSupported() const {
			return m_supportsImporting;
		}

		virtual void UpdateImporter(EditorLayer& layer) const {}
		virtual void OpenImporter(EditorLayer& layer) const {}

		virtual void ShowDisplay(AssetHandle handle, EditorLayer& layer) const {}
	};

	class ComponentInterface {
	protected:
		std::string m_displayName;
		bool m_hasEditor;
	public:
		ComponentInterface(const std::string displayName, bool hasEditor) : m_displayName(displayName), m_hasEditor(hasEditor) {}

		const std::string& GetDisplayName() const {
			return m_displayName;
		}

		bool HasEditor() const {
			return m_hasEditor;
		}

		virtual void ShowEditor(EntityID entity, EditorLayer& layer) const = 0;
	};
}