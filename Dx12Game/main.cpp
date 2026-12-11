#include <core/engine/Engine.hpp>
#include <core/ConsoleLogger.hpp>
#include <core/preloader/Preloader.hpp>
#include <core/guiAPI/GuiAPI.hpp>

#include "game/GameScene.hpp"

#include <comdef.h>
#include <iostream>
#include <string>
#include <Windows.h>

#include "imgui.h"

LONG WINAPI unhandledExceptionHandler(EXCEPTION_POINTERS* exceptionInfo) {
    ConsoleLogger::error("Unhandled exception occurred!");

    switch (exceptionInfo->ExceptionRecord->ExceptionCode) {
        case EXCEPTION_ACCESS_VIOLATION:
            ConsoleLogger::error("  Access violation (memory read/write error)");
            ConsoleLogger::error("  Address: 0x" +
            std::to_string(reinterpret_cast<uintptr_t>(exceptionInfo->ExceptionRecord->ExceptionAddress)));
            break;
        case EXCEPTION_ILLEGAL_INSTRUCTION:
            ConsoleLogger::error("  Illegal instruction");
            break;
        case EXCEPTION_INT_DIVIDE_BY_ZERO:
            ConsoleLogger::error("  Integer division by zero");
            break;
        default:
            ConsoleLogger::error("  Exception code: 0x" +
            std::to_string(exceptionInfo->ExceptionRecord->ExceptionCode));
            break;
    }

    return EXCEPTION_EXECUTE_HANDLER;
}

void drawColliderDebug(const DX12::Engine& engine) {
    const auto& colliders = engine.getPhysics().getDebugColliders();
    const auto view = engine.getCamera().getViewMatrix();
    const auto& projectionMatrix = engine.getCamera().getProjectionMatrix();

    const DirectX::XMMATRIX world = DirectX::XMMatrixIdentity();
    const ImVec2 viewport = ImGui::GetIO().DisplaySize;

    const ImU32 staticColor = IM_COL32(80, 255, 140, 220);
    const ImU32 dynamicColor = IM_COL32(255, 100, 80, 230);

    constexpr int edges[12][2] = {
        {0, 1}, {0, 2}, {0, 4}, {1, 3}, {1, 5}, {2, 3},
        {2, 6}, {3, 7}, {4, 5}, {4, 6}, {5, 7}, {6, 7}
    };

    for (const auto& collider : colliders) {
        DirectX::XMFLOAT3 corners[8];
        for (int i = 0; i < 8; ++i) {
            const DirectX::XMFLOAT3 point = {
                collider.center.x + ((i & 1) ? collider.halfExtents.x : -collider.halfExtents.x),
                collider.center.y + ((i & 2) ? collider.halfExtents.y : -collider.halfExtents.y),
                collider.center.z + ((i & 4) ? collider.halfExtents.z : -collider.halfExtents.z)
            };
            const DirectX::XMVECTOR projected = DirectX::XMVector3Project(
                DirectX::XMLoadFloat3(&point), 0.0f, 0.0f, viewport.x, viewport.y,
                0.0f, 1.0f, DirectX::XMLoadFloat4x4(&projectionMatrix), view, world);
            DirectX::XMStoreFloat3(&corners[i], projected);
        }

        const ImU32 color = collider.isStatic ? staticColor : dynamicColor;
        auto* drawList = ImGui::GetForegroundDrawList();
        for (const auto& edge : edges) {
            const auto& a = corners[edge[0]];
            const auto& b = corners[edge[1]];
            if (a.z < 0.0f || a.z > 1.0f || b.z < 0.0f || b.z > 1.0f) {
                continue;
            }
            drawList->AddLine(ImVec2(a.x, a.y), ImVec2(b.x, b.y), color, 2.0f);
        }
    }
}

int main() {
    AllocConsole();

    FILE* dummy;
    freopen_s(&dummy, "CONOUT$", "w", stdout);
    freopen_s(&dummy, "CONOUT$", "w", stderr);

    std::cout << "=== DirectX 12 Engine Starting ===" << std::endl;
    std::cout << "Press Enter to continue..." << std::endl;
    std::cin.get();

    SetUnhandledExceptionFilter(unhandledExceptionHandler);

    DX12::Preloader::setupConsole();

    std::cout << "\n";
    ConsoleLogger::success("╔══════════════════════════════════════════════════════════════╗");
    ConsoleLogger::success("║         DirectX 12 Engine - Triangle Demo v1.0              ║");
    ConsoleLogger::success("╚══════════════════════════════════════════════════════════════╝");
    std::cout << "\n";

    DX12::Preloader::checkDebugLayer();

    if (!DX12::Preloader::testDirectX12Creation()) {
        ConsoleLogger::error("\nDirectX 12 is not supported on this system!");
        ConsoleLogger::info("Requirements:");
        ConsoleLogger::info("  - Windows 10 version 1709 or later");
        ConsoleLogger::info("  - Graphics card with DirectX 12 support");
        ConsoleLogger::info("  - WDDM 2.0 or later driver");

        std::cout << "\nPress Enter to exit...";
        std::cin.get();
        return 1;
    }

    ConsoleLogger::info("\n=== Initializing Engine ===");

    DX12::Engine engine;

    auto scene = std::make_unique<Dx12Game::GameScene>(engine);
    ConsoleLogger::info("Compiling shaders...");

    if (!scene) {
        ConsoleLogger::error("Failed to create scene");
        return 1;
    }

    engine.setUICallback([&engine, scene = scene.get()]() {
        ImGui::SetNextWindowSize(ImVec2(400.0f, 360.0f), ImGuiCond_Always);

        if (DX12::GuiAPI::beginWindow("Engine information")) {

            const float fps = engine.getFPS();
            DX12::GuiAPI::text("FPS: %.0f", fps);
            DX12::GuiAPI::text("Frame time: %.2f ms", fps > 0.0f ? 1000.0f / fps : 0.0f);
            DX12::GuiAPI::separator();
            DX12::GuiAPI::text("WASD: move | Shift: sprint");
            DX12::GuiAPI::text("Double-click: capture mouse | Esc: release");

            DX12::GuiAPI::separator();

            auto& physics = engine.getPhysics();
            bool physicsEnabled = physics.isEnabled();

            if (DX12::GuiAPI::checkbox("Physics enabled", &physicsEnabled)) {
                physics.setEnabled(physicsEnabled);
            }

            bool showColliders = physics.isDebugDrawEnabled();
            if (DX12::GuiAPI::checkbox("Show colliders", &showColliders)) {
                physics.setDebugDrawEnabled(showColliders);
            }

            DX12::GuiAPI::text("Box colliders: %zu", physics.getDebugColliders().size());

            DX12::GuiAPI::separator();
            DX12::GuiAPI::plotLines(
                " ",
                engine.getFPSHistory(),
                "",
                0.0f,
                120.0f,
                100.0f
            );

            DX12::GuiAPI::separator();

            if (const auto* player = scene->getPlayerObject()) {
                const auto pos = player->getTransform().getPosition();
                const auto rot = player->getTransform().getRotation();

                DX12::GuiAPI::text("Player position: (%.2f, %.2f, %.2f)", pos.x, pos.y, pos.z);
                DX12::GuiAPI::text("Player rotation: (%.2f, %.2f, %.2f)", rot.x, rot.y, rot.z);
            } else {
                DX12::GuiAPI::text("Player: not loaded");
            }

            DX12::GuiAPI::endWindow();
        }

        if (engine.getPhysics().isDebugDrawEnabled()) {
            drawColliderDebug(engine);
        }
    });

    char buffer[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, buffer);
    ConsoleLogger::debug(std::string("Current directory: ") + buffer);

    const std::string vertexPath = std::string(buffer) + "\\shaders\\VertexShader.hlsl";
    const std::string pixelPath = std::string(buffer) + "\\shaders\\PixelShader.hlsl";
    if (!engine.initializeShaders(vertexPath, pixelPath)) {
        ConsoleLogger::error("Failed to initialize shaders system");
        return 1;
    }

    if (!engine.initialize(1024, 768, L"DirectX 12 First-Person Demo", std::move(scene))) {
        ConsoleLogger::error("Failed to initialize engine!");

        ConsoleLogger::info("\nTroubleshooting tips:");
        ConsoleLogger::info("  1. Make sure shader files exist in ../shaders/ directory");
        ConsoleLogger::info("  2. Check if your GPU supports DirectX 12 Feature Level 12.0");
        ConsoleLogger::info("  3. Update your graphics drivers to the latest version");
        ConsoleLogger::info("  4. Enable Graphics Tools in Windows Features for debug layer");

        std::cout << "\nPress Enter to exit...";
        std::cin.get();
        return 1;
    }

    ConsoleLogger::success("Engine initialized successfully!");
    ConsoleLogger::info("\n=== Starting Main Loop ===");
    ConsoleLogger::info("  - WASD to move, Shift to sprint");
    ConsoleLogger::info("  - Double-click to capture the mouse; ESC releases it");
    ConsoleLogger::info("  - Close window to exit");
    std::cout << "\n";

    engine.run();

    std::cout << "\n";
    ConsoleLogger::info("=== Engine Shutdown ===");
    engine.shutdown();
    ConsoleLogger::success("Engine shut down successfully!");

    std::cout << "\n";
    ConsoleLogger::info("Press Enter to exit...");
    std::cin.get();

    return 0;
}