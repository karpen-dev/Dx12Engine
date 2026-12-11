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