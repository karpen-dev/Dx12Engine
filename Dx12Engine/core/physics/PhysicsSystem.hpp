#pragma once

#include <string>
#include <vector>

#include <DirectXMath.h>

namespace DX12 {
    class Scene;

    struct DebugBoxCollider {
        DirectX::XMFLOAT3 center;
        DirectX::XMFLOAT3 halfExtents;
        bool isStatic;
        std::string objectName;
    };

    class PhysicsSystem {
    public:
        void update(Scene& scene);

        void setEnabled(bool enabled) noexcept { m_enabled = enabled; }
        bool isEnabled() const noexcept { return m_enabled; }

        void setDebugDrawEnabled(bool enabled) noexcept { m_debugDrawEnabled = enabled; }
        bool isDebugDrawEnabled() const noexcept { return m_debugDrawEnabled; }

        const std::vector<DebugBoxCollider>& getDebugColliders() const noexcept {
            return m_debugColliders;
        }

    private:
        bool m_enabled = true;
        bool m_debugDrawEnabled = false;
        std::vector<DebugBoxCollider> m_debugColliders;
    };
}
