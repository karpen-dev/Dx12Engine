#include "EditorApplication.hpp"

#include "EditorScene.hpp"

#include <imgui.h>

#include <core/camera/Camera.hpp>

#include <string>

namespace Dx12Editor {
	int EditorApplication::run() {
		auto scene = std::make_unique<EditorScene>(m_engine);
		m_scene = scene.get();

		auto camera = std::make_unique<DX12::Camera>();
		camera->setAspectRatio(1280.0f / 800.0f);
		m_engine.setCamera(std::move(camera));
		m_engine.setUICallback([this] { drawInterface(); });

		const std::string assetDirectory = DX12_EDITOR_ASSET_DIRECTORY;
		if (!m_engine.initializeShaders(
			assetDirectory + "/shaders/VertexShader.hlsl",
			assetDirectory + "/shaders/PixelShader.hlsl")) {
			return 1;
		}

		if (!m_engine.initialize(1280, 800, L"Dx12 Engine Editor", std::move(scene))) {
			return 1;
		}

		if (!m_scene->getAllObjects().empty()) {
			m_selectedObject = m_scene->getAllObjects().front().get();
		}

		m_engine.run();
		return 0;
	}

	void EditorApplication::drawInterface() {
		if (ImGui::BeginMainMenuBar()) {
			if (ImGui::BeginMenu("Create")) {
				if (ImGui::MenuItem("Cube")) {
					m_selectedObject = m_scene->createPrimitive(DX12::MeshType::Cube, "Cube");
				}
				if (ImGui::MenuItem("Sphere")) {
					m_selectedObject = m_scene->createPrimitive(DX12::MeshType::Sphere, "Sphere");
				}
				if (ImGui::MenuItem("Pyramid")) {
					m_selectedObject = m_scene->createPrimitive(DX12::MeshType::Pyramid, "Pyramid");
				}
				if (ImGui::MenuItem("Plane")) {
					m_selectedObject = m_scene->createPrimitive(DX12::MeshType::Plane, "Plane");
				}
				ImGui::EndMenu();
			}
			ImGui::EndMainMenuBar();
		}

		drawHierarchy();
		drawInspector();

		ImGui::Begin("Performance");
		ImGui::Text("FPS: %.0f", m_engine.getFPS());
		ImGui::Text("Frame time: %.2f ms", m_engine.getFPS() > 0.0f ? 1000.0f / m_engine.getFPS() : 0.0f);
		ImGui::Text("Scene objects: %zu", m_scene->getObjectCount());
		ImGui::End();
	}

	void EditorApplication::drawHierarchy() {
		ImGui::Begin("Hierarchy");
		for (const auto& object : m_scene->getAllObjects()) {
			const bool isSelected = object.get() == m_selectedObject;
			if (ImGui::Selectable(object->getName().c_str(), isSelected)) {
				m_selectedObject = object.get();
			}
		}
		ImGui::End();
	}

	void EditorApplication::drawInspector() {
		ImGui::Begin("Inspector");
		if (!m_selectedObject) {
			ImGui::TextUnformatted("Select an object to inspect.");
			ImGui::End();
			return;
		}

		ImGui::TextUnformatted(m_selectedObject->getName().c_str());
		ImGui::Separator();

		bool isActive = m_selectedObject->isActive();
		if (ImGui::Checkbox("Active", &isActive)) {
			m_selectedObject->setActive(isActive);
		}

		ImGui::SeparatorText("Move along axis");
		ImGui::DragFloat("Step", &m_moveStep, 0.01f, 0.01f, 10.0f, "%.2f");
		if (ImGui::Button("X-")) {
			moveSelectedObject(-m_moveStep, 0.0f, 0.0f);
		}
		ImGui::SameLine();
		if (ImGui::Button("X+")) {
			moveSelectedObject(m_moveStep, 0.0f, 0.0f);
		}
		if (ImGui::Button("Y-")) {
			moveSelectedObject(0.0f, -m_moveStep, 0.0f);
		}
		ImGui::SameLine();
		if (ImGui::Button("Y+")) {
			moveSelectedObject(0.0f, m_moveStep, 0.0f);
		}
		if (ImGui::Button("Z-")) {
			moveSelectedObject(0.0f, 0.0f, -m_moveStep);
		}
		ImGui::SameLine();
		if (ImGui::Button("Z+")) {
			moveSelectedObject(0.0f, 0.0f, m_moveStep);
		}

		auto& transform = m_selectedObject->getTransform();
		auto position = transform.getPosition();
		float positionValues[] = { position.x, position.y, position.z };
		if (ImGui::InputFloat3("Position", positionValues)) {
			transform.setPosition(positionValues[0], positionValues[1], positionValues[2]);
		}

		auto rotation = transform.getRotation();
		float rotationValues[] = { rotation.x, rotation.y, rotation.z };
		if (ImGui::InputFloat3("Rotation", rotationValues)) {
			transform.setRotation(rotationValues[0], rotationValues[1], rotationValues[2]);
		}

		auto scale = transform.getScale();
		float scaleValues[] = { scale.x, scale.y, scale.z };
		if (ImGui::InputFloat3("Scale", scaleValues)) {
			transform.setScale(scaleValues[0], scaleValues[1], scaleValues[2]);
		}

		if (ImGui::Button("Delete object")) {
			const std::string name = m_selectedObject->getName();
			m_scene->removeObject(name);
			m_selectedObject = nullptr;
		}

		ImGui::End();
	}

	void EditorApplication::moveSelectedObject(const float xOffset, const float yOffset, const float zOffset) {
		auto& transform = m_selectedObject->getTransform();
		const auto position = transform.getPosition();
		transform.setPosition(
			position.x + xOffset,
			position.y + yOffset,
			position.z + zOffset);
	}
}
