#pragma once

#include <string>

#include <DirectXMath.h>

#include "transform/Transform.hpp"

namespace DX12 {

    class GraphicsDevice;

    struct BoxCollider {
        DirectX::XMFLOAT3 halfExtents = {0.5f, 0.5f, 0.5f};
        DirectX::XMFLOAT3 centerOffset = {0.0f, 0.0f, 0.0f};
        bool isStatic = false;
        bool enabled = true;
    };

    class SceneObject {
    public:
        virtual ~SceneObject() = default;

        virtual void onAdd() {}
        virtual void onRemove() {}
        virtual void update(float deltaTime) {}

        virtual void render(const GraphicsDevice& device, const DirectX::XMMATRIX& viewProjection) {}
        virtual void draw(const GraphicsDevice& device, const DirectX::XMMATRIX& viewProjection) {}

        const std::string& getName() const { return m_name; }
        void setName(const std::string& name) { m_name = name; }

        Transform& getTransform() { return m_transform; }
        const Transform& getTransform() const { return m_transform; }

        void setTransform(Transform transform) { m_transform = std::move(transform); }

        bool isActive() const { return m_active; }
        void setActive(bool active) { m_active = active; }

        void setBoxCollider(const DirectX::XMFLOAT3& halfExtents,
                            bool isStatic = false,
                            const DirectX::XMFLOAT3& centerOffset = {0.0f, 0.0f, 0.0f}) {
            m_boxCollider.halfExtents = halfExtents;
            m_boxCollider.centerOffset = centerOffset;
            m_boxCollider.isStatic = isStatic;
            m_boxCollider.enabled = true;
            m_hasBoxCollider = true;
        }

        BoxCollider* getBoxCollider() { return m_hasBoxCollider ? &m_boxCollider : nullptr; }
        const BoxCollider* getBoxCollider() const { return m_hasBoxCollider ? &m_boxCollider : nullptr; }
        void removeBoxCollider() { m_hasBoxCollider = false; }

    protected:
        std::string m_name;
        Transform m_transform;
        bool m_active = true;
        BoxCollider m_boxCollider;
        bool m_hasBoxCollider = false;
    };

}
