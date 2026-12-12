#include "EditorScene.hpp"

#include <core/ConsoleLogger.hpp>
#include <core/engine/Engine.hpp>
#include <core/scene/meshRenderer/MeshRenderer.hpp>

namespace Dx12Editor {
	EditorScene::EditorScene(DX12::Engine& engine)
		: m_engine(engine) {}

	void EditorScene::load() {
		auto* cube = createPrimitive(DX12::MeshType::Cube, "Cube");
		auto* pyramid = createPrimitive(DX12::MeshType::Pyramid, "Pyramid");
		auto* sphere = createPrimitive(DX12::MeshType::Sphere, "Sphere");

		if (cube) {
			cube->getTransform().setPosition(0.0f, 0.0f, 0.0f);
		}
		if (pyramid) {
			pyramid->getTransform().setPosition(2.0f, 0.0f, 0.0f);
		}
		if (sphere) {
			sphere->getTransform().setPosition(-2.0f, 0.0f, 0.0f);
		}
	}

	DX12::MeshRenderer* EditorScene::createPrimitive(const DX12::MeshType type, const std::string& label) {
		const std::string name = label + " " + std::to_string(m_nextObjectNumber++);
		auto* object = addMeshRenderer(name);
		float firstParameter = 1.0f;
		float secondParameter = 1.0f;
		if (type == DX12::MeshType::Sphere) {
			firstParameter = 0.5f;
			secondParameter = 16.0f;
		} else if (type == DX12::MeshType::Plane) {
			firstParameter = 2.0f;
			secondParameter = 2.0f;
		}

		if (!object || !object->createMesh(m_engine.getGraphicsDevice(), type, firstParameter, secondParameter)) {
			removeObject(name);
			ConsoleLogger::error("Failed to create editor object: " + name);
			return nullptr;
		}

		return object;
	}
}
