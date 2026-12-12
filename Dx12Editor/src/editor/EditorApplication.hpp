#pragma once

#include <memory>

#include <core/engine/Engine.hpp>

namespace Dx12Editor {
	class EditorScene;

	class EditorApplication final {
	public:
		int run();

	private:
		void drawInterface();
		void drawHierarchy();
		void drawInspector();
		void moveSelectedObject(float xOffset, float yOffset, float zOffset);

		DX12::Engine m_engine;
		EditorScene* m_scene = nullptr;
		DX12::SceneObject* m_selectedObject = nullptr;
		float m_moveStep = 0.25f;
	};
}
