#pragma once

#include "Core/Types.hpp"
#include "Core/Window.hpp"
#include "ECS/ECS.hpp"
#include <memory>

namespace MetaForge {

class Renderer;
class Editor;

struct EngineConfig {
    WindowConfig window;
    bool enableEditor = true;
    bool enableVSync = true;
    bool enableDebugOutput = true;
};

class Engine {
public:
    static Engine& getInstance();

    bool initialize(const EngineConfig& config = EngineConfig{});
    void shutdown();
    void run();
    void requestShutdown();

    [[nodiscard]] bool isRunning() const { return m_running; }
    [[nodiscard]] Window& getWindow() { return m_window; }
    [[nodiscard]] const Window& getWindow() const { return m_window; }
    [[nodiscard]] World& getWorld() { return m_world; }
    [[nodiscard]] const World& getWorld() const { return m_world; }
    [[nodiscard]] Renderer* getRenderer() const { return m_renderer.get(); }
    [[nodiscard]] Editor* getEditor() const { return m_editor.get(); }

private:
    Engine() = default;
    ~Engine() = default;
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    void initializeSubsystems();
    void processInput();
    void update(f32 deltaTime);
    void render();

    Window m_window;
    Unique<World> m_world;
    Unique<Renderer> m_renderer;
    Unique<Editor> m_editor;

    EngineConfig m_config;
    bool m_running = false;
    bool m_initialized = false;
};

} // namespace MetaForge
