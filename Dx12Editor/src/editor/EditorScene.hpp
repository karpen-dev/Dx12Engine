#pragma once

#include <string>

#include <core/scene/Scene.hpp>

namespace DX12 {
	class Engine;
	class MeshRenderer;
}

namespace Dx12Editor {
	class EditorScene final : public DX12::Scene {
	public:
		explicit EditorScene(DX12::Engine& engine);

		void load() override;
		DX12::MeshRenderer* createPrimitive(DX12::MeshType type, const std::string& label);

	private:
		DX12::Engine& m_engine;
		unsigned int m_nextObjectNumber = 1;
	};
}
