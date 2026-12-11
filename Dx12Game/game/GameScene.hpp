#pragma once

#ifndef DX12ENGINE_BASESCENE_H
#define DX12ENGINE_BASESCENE_H

#include <core/scene/Scene.hpp>
#include <core/ConsoleLogger.hpp>

#include "object/PlayerObject.hpp"

namespace Dx12Game {
    class GameScene : public DX12::Scene {
    public:
        GameScene(const GameScene&) = delete;
        GameScene& operator=(const GameScene&) = delete;

        GameScene(GameScene&&) = default;
        GameScene& operator=(GameScene&&) = default;

        explicit GameScene(DX12::Engine& engine) : m_engine(engine) {}

        void load() override {
            ConsoleLogger::info("Loading first-person demo scene...");

            auto& device = m_engine.getGraphicsDevice();
            m_player_object = addObject<PlayerObject>("Player", m_engine);
            if (!m_player_object) {
                ConsoleLogger::error("Failed to create PlayerObject");
                return;
            }
            m_player_object->getTransform().setPosition(0.0f, 0.0f, 4.0f);
            m_player_object->setBoxCollider({0.3f, 0.9f, 0.3f}, false, {0.0f, 0.9f, 0.0f});

            constexpr float roomWidth = 10.0f;
            constexpr float roomDepth = 14.0f;
            constexpr float roomHeight = 4.0f;
            constexpr float wallY = roomHeight * 0.5f;
            constexpr float halfWidth = roomWidth * 0.5f;
            constexpr float halfDepth = roomDepth * 0.5f;

            if (!addPlane(device, "Floor", roomWidth, roomDepth,
                          0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f) ||
                !addPlane(device, "BackWall", roomWidth, roomHeight,
                          0.0f, wallY, -halfDepth, 90.0f, 0.0f, 0.0f) ||
                !addPlane(device, "FrontWall", roomWidth, roomHeight,
                          0.0f, wallY, halfDepth, 90.0f, 0.0f, 0.0f) ||
                !addPlane(device, "LeftWall", roomHeight, roomDepth,
                          -halfWidth, wallY, 0.0f, 0.0f, 0.0f, 90.0f) ||
                !addPlane(device, "RightWall", roomHeight, roomDepth,
                          halfWidth, wallY, 0.0f, 0.0f, 0.0f, 90.0f)) {
                ConsoleLogger::error("Failed to create demo room geometry");
                return;
            }

            getObject("BackWall")->setBoxCollider({halfWidth, wallY, 0.1f}, true);
            getObject("FrontWall")->setBoxCollider({halfWidth, wallY, 0.1f}, true);
            getObject("LeftWall")->setBoxCollider({0.1f, wallY, halfDepth}, true);
            getObject("RightWall")->setBoxCollider({0.1f, wallY, halfDepth}, true);

            auto* showcase = addMeshRenderer("Showcase");
            if (!showcase || !showcase->createMesh(device, DX12::MeshType::Pyramid)) {
                ConsoleLogger::error("Failed to create showcase object");
                return;
            }

            showcase->getTransform().setPosition(0.0f, 0.5f, -3.0f);
            showcase->setBoxCollider({0.7f, 0.7f, 0.7f}, true);

            ConsoleLogger::success("First-person room loaded with a stationary showcase object");
        }

        PlayerObject* getPlayerObject() noexcept { return m_player_object; }
        const PlayerObject* getPlayerObject() const noexcept { return m_player_object; }

    private:
        bool addPlane(DX12::GraphicsDevice& device,
                      const std::string& name,
                      float width,
                      float depth,
                      float x,
                      float y,
                      float z,
                      float pitch,
                      float yaw,
                      float roll) {
            auto* plane = addMeshRenderer(name);
            if (!plane || !plane->createMesh(device, DX12::MeshType::Plane, width, depth)) {
                return false;
            }

            auto& transform = plane->getTransform();
            transform.setPosition(x, y, z);
            transform.setRotation(pitch, yaw, roll);
            return true;
        }

        DX12::Engine& m_engine;
        PlayerObject* m_player_object = nullptr;
    };
}

#endif // DX12ENGINE_BASESCENE_H
