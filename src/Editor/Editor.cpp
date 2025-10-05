#include "Gyros/Editor/EditorLayer.h"
#include "Gyros/Entity/Component/ModelComponent.h"
#include "Gyros/Entity/Component/TransformationComponent.h"
#include "Gyros/Entity/Component/FlagsComponent.h"
#include <imgui.h>
#include <imgui_stdlib.h>
#include "Gyros/FileUtil.h"

namespace Gyros {

	Transformation CalculateTransformationRecursively(EntityID entity, EntityRegistry& ecs) {
		Transformation transformation = ecs.GetComponentOrDefault<TransformationComponent>(entity).transformation;
		while (true) {
			EntityID parent = ecs.GetHierarchy().GetParent(entity);
			if (!ecs.HasComponents<TransformationComponent>(parent))
				break;

			transformation = Transformation::CombineWithParent(ecs.GetComponent<TransformationComponent>(parent).transformation, transformation);
			entity = parent;
		}

		return transformation;
	}

	uint64_t CalculateFlagsRecursively(EntityID entity, EntityRegistry& ecs, EntityID selectedEntity) {
		uint64_t flags = ecs.GetComponentOrDefault<FlagsComponent>(entity).flags;
		if (entity == selectedEntity)
			flags |= OUTLINE_FLAG;

		while (true) {
			EntityID parent = ecs.GetHierarchy().GetParent(entity);
			if (parent == selectedEntity)
				flags |= OUTLINE_FLAG;
			
			if (!ecs.HasComponents<FlagsComponent>(parent))
				break;

			flags |= ecs.GetComponent<FlagsComponent>(parent).flags;
			entity = parent;
		}

		return flags;
	}

	void EditorLayer::OnFrameStart() {
		Window::GetCurrent().SetTitle(std::format("{} | Gyros v{}", m_context->GetSceneName(), "1.0"));
		if (m_pipeline == nullptr) 
			return;

		m_pipeline->Reset();

		for (const auto& entry : m_context->GetECS()->GetComponentPool<ModelComponent>()) {
			EntityID entity = entry.first;
			const ModelComponent& modelComponent = entry.second;
			
			Transformation transformation = CalculateTransformationRecursively(entity, *m_context->GetECS());
			uint64_t flags = CalculateFlagsRecursively(entity, *m_context->GetECS(), m_selectedEntity);
			
			for (const auto& [index, material] : modelComponent.materials) {
				RenderUnit unit;
				unit.uuid = entity;
				unit.vertexContainer = modelComponent.geometry->vertexContainers[index];
				unit.material = material;
				unit.transformation = transformation;
				unit.flags = flags;

				m_pipeline->GetPipelineData()->Get(RENDER_LIST).push_back(unit);
			}
		}

		m_editorCamera->UpdateCamera(Window::GetCurrent());
	}

	void EditorLayer::RenderAssetManagerPanel() {
		if (ImGui::Begin("Asset Manager", nullptr, ImGuiWindowFlags_NoCollapse)) {			
			if (ImGui::BeginTable("asset_registry_table", 3, ImGuiTableFlags_BordersInnerV)) {
				ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthFixed);
				ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthFixed);
				ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthStretch);

				for (const auto& [handle, asset] : *m_context->GetAssetManager()) {
					ImGui::PushID(handle);

					ImGui::TableNextRow();
					ImGui::TableSetColumnIndex(0);
					ImGui::Button("R");

					ImGui::TableNextColumn();

					if (!asset->assetName.has_value()) {
						ImGui::Text("  Name  ");

						ImGui::TableNextColumn();
						ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
						ImGui::InputText("##name_display", &asset->assetName.value(), ImGuiInputTextFlags_ReadOnly);

						ImGui::TableNextRow();
						ImGui::TableSetColumnIndex(1);
					}

					ImGui::Text("  Handle  ");

					ImGui::TableNextColumn();
					std::string handleDisplay = std::to_string(handle);
					ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
					ImGui::InputText("##handle_display", &handleDisplay, ImGuiInputTextFlags_ReadOnly);
					

					ImGui::TableNextRow();
					ImGui::TableNextColumn();
					ImGui::Button("D");

					ImGui::TableNextColumn();
					ImGui::Text("  Asset Type  ");

					ImGui::TableNextColumn();
					std::string assetTypeDisplay = m_assetInterfaces.contains(asset->GetAssetType()) ? m_assetInterfaces.at(asset->GetAssetType())->GetDisplayName() : asset->GetAssetType().name();
					ImGui::SetNextItemWidth(ImGui::GetColumnWidth());

					//if (ImGui::BeginDragDropSource()) {
					//	ImGui::SetDragDropPayload()
						ImGui::InputText("##asset_type_display", &assetTypeDisplay, ImGuiInputTextFlags_ReadOnly);
					//	ImGui::EndDragDropSource();
					//}
					
					if (m_assetInterfaces.contains(asset->GetAssetType())) {
						m_assetInterfaces.at(asset->GetAssetType())->ShowDisplay(asset->GetAssetHandle(), *this);
					}

					ImGui::TableNextRow();
					ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
					ImGui::TableNextColumn();
					ImGui::Separator();
					ImGui::TableNextColumn();
					ImGui::Separator();
					ImGui::TableNextColumn();
					ImGui::Separator();
					ImGui::PopStyleVar();

					ImGui::PopID();
				}
				ImGui::EndTable();
			}
		}

		ImGui::End();
	}

	void EditorLayer::RenderSceneGraphChildren(EntityID parent) {
		if (parent == INVALID_ENTITY) {
			GS_WARN("Invalid entity in RenderSceneGraphChildren, prob a bug");
			return;
		}

		EntityRegistry& registry = *m_context->GetECS();
		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);
		
		ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;

		if(registry.GetHierarchy().GetChildren(parent).empty())
			flags |= ImGuiTreeNodeFlags_Bullet;

		bool open = ImGui::TreeNodeEx(std::to_string(parent).c_str(), flags);
		if (ImGui::IsItemClicked() && (ImGui::GetMousePos().x - ImGui::GetItemRectMin().x) > ImGui::GetTreeNodeToLabelSpacing())
			SelectEntity(parent);

		ImGui::TableSetColumnIndex(1);
		ImGui::Button(std::format("X##{}", (uint64_t)parent).c_str());

		if (open) {
			if (!registry.GetHierarchy().GetChildren(parent).empty()) {
				for (EntityID child : registry.GetHierarchy().GetChildren(parent))
					RenderSceneGraphChildren(child);
			}
			ImGui::TreePop();
		}
	}

	void EditorLayer::RenderSceneGraphPanel() {
		if (ImGui::Begin("Scene Graph", nullptr, ImGuiWindowFlags_NoCollapse)) {			
			if (ImGui::BeginTable("scene_graph_table", 2, ImGuiTableFlags_RowBg)) {
				ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthStretch);
				ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthFixed);

				EntityRegistry& registry = *m_context->GetECS();
				EntityID parent = INVALID_ENTITY;

				for (const auto& [entity, referenceCount] : registry.GetReferenceCounter()) {
					if (registry.GetHierarchy().GetParent(entity) == INVALID_ENTITY)
						RenderSceneGraphChildren(entity);
				}

				ImGui::EndTable();
			}
		}
		ImGui::End();
	}

	void CopyRecursively(EntityRegistry& clipboard, EntityRegistry& source, EntityID entity, EntityID parent = INVALID_ENTITY) {
		for (const auto& [type, pool] : source) {
			if (pool->Contains(entity)) {
				clipboard.RegisterComponent(type, pool->MakeNewInstance(&clipboard.GetReferenceCounter(), &clipboard.GetHierarchy()));
				clipboard.GetComponentPool(type).SetGeneric(entity, pool->GetGeneric(entity));
			}
		}

		if (parent != INVALID_ENTITY)
			clipboard.GetHierarchy().SetParent(entity, parent);

		for (EntityID child : source.GetHierarchy().GetChildren(entity)) {
			CopyRecursively(clipboard, source, child, entity);
		}
	}

	void Paste(EntityRegistry& clipboard, EntityRegistry& target) {
		std::unordered_map<EntityID, EntityID> entityMap;
		for (const auto& [entity, unused] : clipboard.GetReferenceCounter())
			entityMap.insert(std::make_pair(entity, EntityID()));

		for (const auto& [entity, unused] : clipboard.GetReferenceCounter()) {			
			for (const auto& [type, pool] : clipboard) {
				if (!pool->Contains(entity))
					continue;

				target.GetComponentPool(type).SetGeneric(entityMap.at(entity), clipboard.GetComponentPool(type).GetGeneric(entity));
			}

			if (clipboard.GetHierarchy().GetParent(entity) != INVALID_ENTITY)
				target.GetHierarchy().SetParent(entityMap.at(entity), entityMap.at(clipboard.GetHierarchy().GetParent(entity)));
		}
	}

	bool EditorLayer::HandleEvent(Event& _event) {
		if (_event.GetEventType() == KEY_USE_EVENT_TYPE) {
			KeyUseEvent& event = static_cast<KeyUseEvent&>(_event);
			if (event.action != GLFW_PRESS)
				return false;
			
			switch (event.keyCode) {
			case GLFW_KEY_G:
				m_gizmoOperation = ImGuizmo::OPERATION::TRANSLATE;
				break;
			case GLFW_KEY_B:
				m_gizmoOperation = ImGuizmo::OPERATION::SCALE;
				break;
			case GLFW_KEY_R:
				m_gizmoOperation = ImGuizmo::OPERATION::ROTATE;
				break;
			case GLFW_KEY_ESCAPE:
				m_gizmoOperation = INVALID_GIZMO_OPERATION;
				break;
			case GLFW_KEY_C:
				m_entityClipboard = MakeRef<EntityRegistry>();
				CopyRecursively(*m_entityClipboard, *m_context->GetECS(), m_selectedEntity);
				break;
			case GLFW_KEY_V:
				if (m_entityClipboard != nullptr) 
					Paste(*m_entityClipboard, *m_context->GetECS());
				break;
			case GLFW_KEY_X:
				m_context->GetECS()->RemoveEntityRecursively(m_selectedEntity);
				SelectEntity(INVALID_ENTITY);
			};
		}

		return false;
	}

	void EditorLayer::RenderTransformationGizmo(EntityID entity) {
		if (m_gizmoOperation == INVALID_GIZMO_OPERATION)
			return;

		TransformationComponent& component = m_context->GetECS()->GetComponent<TransformationComponent>(entity);
		ImGuizmo::SetOrthographic(false);
		ImGuizmo::AllowAxisFlip(false);
		ImGuizmo::SetDrawlist();
		ImGuizmo::SetRect(ImGui::GetWindowPos().x, ImGui::GetWindowPos().y, ImGui::GetWindowWidth(), ImGui::GetWindowHeight());

		glm::mat4 view = m_editorCamera->GetView();
		glm::mat4 projection = m_editorCamera->GetProjection();

		Transformation parentTransformation = m_context->GetECS()->GetHierarchy().GetParent(entity) != INVALID_ENTITY ?CalculateTransformationRecursively(m_context->GetECS()->GetHierarchy().GetParent(entity), *m_context->GetECS()) : Transformation();
		Transformation combinedTransformation = Transformation::CombineWithParent(parentTransformation, component.transformation);

		glm::mat4 transform = combinedTransformation;
		
		bool snap = Window::GetCurrent().IsKeyPressed(GLFW_KEY_LEFT_CONTROL);
		float snapValues[3] = { 1.0,1.0,1.0 };
		if (m_gizmoOperation == ImGuizmo::OPERATION::ROTATE)
			snapValues[0] = 45.0f;
		
		ImGuizmo::Manipulate(glm::value_ptr(view), glm::value_ptr(projection), m_gizmoOperation, ImGuizmo::MODE::LOCAL, glm::value_ptr(transform), nullptr, snap ? snapValues : nullptr);
		if (ImGuizmo::IsUsing()) {
			component.transformation = Transformation::StripParent(transform, parentTransformation);
		}
	}

	bool IsValidUUID(std::string string) {
		try {
			stoull(string);
			return true;
		} catch (...) {
			return false;
		}
	}

	void EditorLayer::RenderEntityPanel(EntityID entity) {
		if (ImGui::Begin("Entity Editor", nullptr, ImGuiWindowFlags_NoCollapse)) {
			std::string entityName = m_context->GetECS()->HasComponents<NameComponent>(entity) ? m_context->GetECS()->GetComponent<NameComponent>(entity).name : std::to_string(entity);
			
			if (ImGui::InputText("Name", &entityName, ImGuiInputTextFlags_EnterReturnsTrue))
				m_context->GetECS()->AddComponent<NameComponent>(entity, NameComponent{entityName});

			EntityID entityParent = m_context->GetECS()->GetHierarchy().GetParent(entity);
			std::string parentInput = entityParent == INVALID_ENTITY ? "" : std::to_string(entityParent);

			if (ImGui::InputText("Parent", &parentInput, ImGuiInputTextFlags_EnterReturnsTrue)) {
				//TODO
			}

			if (ImGui::BeginTabBar("component_tab_bar")) {
				for (const auto& [type, interface] : m_componentInterfaces) {
					if (!m_context->GetECS()->GetComponentPool(type).Contains(m_selectedEntity))
						continue;

					if (!interface->HasEditor())
						continue;

					if (ImGui::BeginTabItem(interface->GetDisplayName().c_str())) {
						interface->ShowEditor(m_selectedEntity, *this);
						ImGui::EndTabItem();
					}
				}
				ImGui::EndTabBar();
			}
		}
		ImGui::End();
	}

	void EditorLayer::OnFrameEnd() {
		ImGui::DockSpaceOverViewport(ImGui::GetID("dockspace"), ImGui::GetMainViewport());

		if(m_context->GetECS()->IsValidEntity(m_selectedEntity))
			RenderEntityPanel(m_selectedEntity);

		AssetType importerType(typeid(void));
		if (ImGui::BeginMainMenuBar()) {
			if (ImGui::MenuItem("File"))
				ImGui::OpenPopup("file_menu");

			if (ImGui::BeginPopup("file_menu")) {
				if (ImGui::Selectable("Open Scene...")) {
					std::optional<std::filesystem::path> file = OpenFile("Gyros Scene (*.gyros)\0*.gyros\0");
					if (file.has_value()) {
						m_context = MakeRef<Scene>("temporary_name");
						DeserializeScene(*m_context, file.value());
					}
				}
				
				if (ImGui::Selectable("Save Scene...")) {
					std::optional<std::filesystem::path> file = SaveFile("Gyros Scene (*.gyros)\0*.gyros\0");
					if (file.has_value()) {
						SerializeScene(*m_context, file.value());
					}
				}

				ImGui::Separator();

				for (const auto& [type, interface] : m_assetInterfaces) {
					if (!interface->IsImportingSupported())
						continue;

					if (ImGui::Selectable(std::format("Import {}", interface->GetDisplayName()).c_str())) {
						importerType = type;
						ImGui::CloseCurrentPopup();
						break;
					}
				}

				ImGui::EndPopup();
			}

			
			ImGui::EndMainMenuBar();
		}

		RenderAssetManagerPanel();
		RenderSceneGraphPanel();

		if (importerType != AssetType(typeid(void)))
			m_assetInterfaces[importerType]->OpenImporter(*this);

		for (const auto& [type, interface] : m_assetInterfaces)
			interface->UpdateImporter(*this);
		
		if (m_pipeline != nullptr) {
			if (ImGui::Begin("Viewport", nullptr, ImGuiWindowFlags_NoTitleBar)) {
				glm::uvec2 windowSize = glm::uvec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y);
				IntermediaryFrameBuffers& framebuffers = m_pipeline->GetPipelineData()->Get(INTERMEDIARY_FRAMEBUFFERS);
				for (int i = 0; i < 2; i++) {
					if (framebuffers.framebuffers[i]->GetPrefferedViewport() != windowSize) {
						framebuffers.framebuffers[i] = MakeRef<FrameBuffer>();
						framebuffers.framebuffers[i]->Bind();
						framebuffers.framebuffers[i]->AddAttachment(FBAttachment::COLOR_0, MakeRef<Texture2D>(windowSize.x, windowSize.y, RenderTargetFormat::RGBA_32F));

						Ref<Texture2D> depthStencil = MakeRef<Texture2D>(windowSize.x, windowSize.y, RenderTargetFormat::DEPTH24_STENCIL8);
						framebuffers.framebuffers[i]->AddAttachment(FBAttachment::DEPTH, depthStencil);
						framebuffers.framebuffers[i]->AddAttachment(FBAttachment::STENCIL, depthStencil);
					}
				}

				//TODO create fb
				if (m_pipeline->GetPipelineData()->Get(OUTPUT_FRAMEBUFFER)->GetPrefferedViewport() != windowSize) {
					m_pipeline->GetPipelineData()->Set(OUTPUT_FRAMEBUFFER, MakeRef<FrameBuffer>());
					m_pipeline->GetPipelineData()->Get(OUTPUT_FRAMEBUFFER)->Bind();
					m_pipeline->GetPipelineData()->Get(OUTPUT_FRAMEBUFFER)->AddAttachment(FBAttachment::COLOR_0, MakeRef<Texture2D>(windowSize.x, windowSize.y, RenderTargetFormat::RGBA_32F));
				}

				m_editorCamera->aspectRatio = (float)windowSize.x / (float)windowSize.y;
				m_pipeline->Run(m_editorCamera);

				Ref<Texture2D> output = CastRef<Texture2D>(m_pipeline->GetPipelineData()->Get(OUTPUT_FRAMEBUFFER)->GetAttachment(FBAttachment::COLOR_0));
				ImGui::Image(ImTextureID(output->GetID()), ImVec2(output->GetSize().x, output->GetSize().y), ImVec2(0, 1), ImVec2(1, 0));
			}

			if (m_selectedEntity != INVALID_ENTITY && m_context->GetECS()->HasComponents<TransformationComponent>(m_selectedEntity)) {
				RenderTransformationGizmo(m_selectedEntity);
			}

			ImGui::End();
		}
	}

	UUID EditorLayer::PixelPick() {
		Ref<Texture2D> output = CastRef<Texture2D>(m_pipeline->GetPipelineData()->Get(PIXEL_PICKING_FRAMEBUFFER)->GetAttachment(FBAttachment::COLOR_0));
		ImGui::Image(ImTextureID(output->GetID()), ImVec2(output->GetSize().x, output->GetSize().y), ImVec2(0, 1), ImVec2(1, 0));
		ImGui::End();

		glm::vec2 vMin = glm::vec2(ImGui::GetWindowContentRegionMin().x, ImGui::GetWindowContentRegionMin().y) + glm::vec2(ImGui::GetWindowPos().x, ImGui::GetWindowPos().y);
		glm::vec2 vMax = glm::vec2(ImGui::GetWindowContentRegionMax().x, ImGui::GetWindowContentRegionMax().y) + glm::vec2(ImGui::GetWindowPos().x, ImGui::GetWindowPos().y);

		glm::vec2 mousePos = Window::GetCurrent().GetCursorPosition();
		if (mousePos.x < vMin.x || mousePos.y < vMin.y || mousePos.x > vMax.x || mousePos.y > vMax.y) 
			return INVALID_UUID;

		return SamplePixelPickingResults(*m_pipeline->GetPipelineData(), mousePos - vMin);
	}
}