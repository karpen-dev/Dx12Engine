#include "PhysicsSystem.hpp"

#include <cmath>
#include <vector>

#include "../scene/Scene.hpp"

namespace DX12 {
    namespace {
        struct ColliderInstance {
            SceneObject* object;
            DirectX::XMFLOAT3 center;
            DirectX::XMFLOAT3 halfExtents;
            DirectX::XMFLOAT3 centerOffset;
            bool isStatic;
        };

        bool overlaps(const ColliderInstance& a, const ColliderInstance& b) {
            return std::abs(a.center.x - b.center.x) < a.halfExtents.x + b.halfExtents.x &&
                   std::abs(a.center.y - b.center.y) < a.halfExtents.y + b.halfExtents.y &&
                   std::abs(a.center.z - b.center.z) < a.halfExtents.z + b.halfExtents.z;
        }
    }

    void PhysicsSystem::update(Scene& scene) {
        m_debugColliders.clear();

        std::vector<ColliderInstance> colliders;
        for (const auto& object : scene.getAllObjects()) {
            if (!object->isActive()) {
                continue;
            }

            const BoxCollider* collider = object->getBoxCollider();
            if (!collider || !collider->enabled) {
                continue;
            }

            const auto& transform = object->getTransform();
            const auto& position = transform.getPosition();
            const auto& scale = transform.getScale();

            const DirectX::XMFLOAT3 center = {
                position.x + collider->centerOffset.x,
                position.y + collider->centerOffset.y,
                position.z + collider->centerOffset.z
            };

            const DirectX::XMFLOAT3 halfExtents = {
                collider->halfExtents.x * std::abs(scale.x),
                collider->halfExtents.y * std::abs(scale.y),
                collider->halfExtents.z * std::abs(scale.z)
            };

            colliders.push_back({
                object.get(), center, halfExtents, collider->centerOffset, collider->isStatic
            });
        }

        if (m_enabled) {
            for (auto& dynamic : colliders) {
                if (dynamic.isStatic) {
                    continue;
                }

                for (const auto& obstacle : colliders) {
                    if (obstacle.isStatic && overlaps(dynamic, obstacle)) {
                        const float overlapX = dynamic.halfExtents.x + obstacle.halfExtents.x -
                                               std::abs(dynamic.center.x - obstacle.center.x);
                        const float overlapY = dynamic.halfExtents.y + obstacle.halfExtents.y -
                                               std::abs(dynamic.center.y - obstacle.center.y);
                        const float overlapZ = dynamic.halfExtents.z + obstacle.halfExtents.z -
                                               std::abs(dynamic.center.z - obstacle.center.z);

                        if (overlapX <= overlapY && overlapX <= overlapZ) {
                            const float direction = dynamic.center.x < obstacle.center.x ? -1.0f : 1.0f;
                            dynamic.center.x += direction * overlapX;
                        } else if (overlapY <= overlapZ) {
                            const float direction = dynamic.center.y < obstacle.center.y ? -1.0f : 1.0f;
                            dynamic.center.y += direction * overlapY;
                        } else {
                            const float direction = dynamic.center.z < obstacle.center.z ? -1.0f : 1.0f;
                            dynamic.center.z += direction * overlapZ;
                        }

                        dynamic.object->getTransform().setPosition(
                            dynamic.center.x - dynamic.centerOffset.x,
                            dynamic.center.y - dynamic.centerOffset.y,
                            dynamic.center.z - dynamic.centerOffset.z);
                    }
                }
            }
        }

        m_debugColliders.reserve(colliders.size());
        for (const auto& collider : colliders) {
            m_debugColliders.push_back({
                collider.center, collider.halfExtents, collider.isStatic, collider.object->getName()
            });
        }
    }
}
