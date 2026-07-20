#include "Core/Engine.hpp"
#include "Core/Input.hpp"
#include "Core/Time.hpp"
#include "Renderer/Renderer.hpp"
#include "UI/Editor.hpp"
#include "Utils/Logger.hpp"

namespace MetaForge {

Engine& Engine::getInstance() {
    static Engine instance;
    return instance;
}

bool Engine::initialize(const EngineConfig& config) {
    if (m_initialized) {
        Logger::warn("Engine already initialized");
        return true;
    }

    m_config = config;
    m_config.window.vsync = config.enableVSync;

    // Initialize logging
    Logger::initialize(LogLevel::Info);
    Logger::info("MetaForge Engine initializing...");

    // Initialize window
    if (!m_window.initialize(m_config.window)) {
        Logger::error("Failed to initialize window");
        return false;
    }

    // Initialize time system
    Time::getInstance().initialize();

    // Initialize input system
    Input::getInstance().initialize(m_window.getHandle());

    // Create world
    m_world = std::make_unique<World>();

    // Initialize renderer
    m_renderer = std::make_unique<Renderer>();
    if (!m_renderer->initialize(m_window)) {
        Logger::error("Failed to initialize renderer");
        return false;
    }

    // Initialize editor if enabled
    if (m_config.enableEditor) {
        m_editor = std::make_unique<Editor>();
        if (!m_editor->initialize(m_window, *m_renderer)) {
            Logger::error("Failed to initialize editor");
            return false;
        }
    }

    m_initialized = true;
    m_running = true;

    Logger::info("MetaForge Engine initialized successfully");
    return true;
}

void Engine::shutdown() {
    if (!m_initialized) return;

    Logger::info("MetaForge Engine shutting down...");

    m_running = false;

    // Shutdown editor
    if (m_editor) {
        m_editor->shutdown();
        m_editor.reset();
    }

    // Shutdown renderer
    if (m_renderer) {
        m_renderer->shutdown();
        m_renderer.reset();
    }

    // Cleanup world
    if (m_world) {
        m_world->cleanup();
        m_world.reset();
    }

    // Shutdown window
    m_window.shutdown();

    // Shutdown logger
    Logger::shutdown();

    m_initialized = false;
    Logger::info("MetaForge Engine shutdown complete");
}

void Engine::run() {
    if (!m_initialized) {
        Logger::error("Engine not initialized. Call initialize() first.");
        return;
    }

    while (m_running && !m_window.shouldClose()) {
        // Calculate delta time
        Time::getInstance().update();
        f32 deltaTime = Time::getInstance().getDeltaTime();

        // Process input
        processInput();

        // Update systems
        update(deltaTime);

        // Render frame
        render();

        // End frame
        m_window.endFrame();
    }
}

void Engine::requestShutdown() {
    m_running = false;
}

void Engine::initializeSubsystems() {
    // Subsystems are initialized in initialize()
}

void Engine::processInput() {
    Input::getInstance().update();

    // Global shortcuts
    if (Input::getInstance().isKeyPressed(KeyCode::Escape)) {
        requestShutdown();
    }
}

void Engine::update(f32 deltaTime) {
    // Update world systems
    if (m_world) {
        m_world->update(deltaTime);
    }

    // Update editor
    if (m_editor) {
        m_editor->update(deltaTime);
    }
}

void Engine::render() {
    m_window.beginFrame();

    // Start ImGui frame if editor is enabled
    if (m_editor) {
        m_editor->beginFrame();
    }

    // Render scene
    if (m_renderer) {
        m_renderer->render(*m_world);
    }

    // Render editor UI
    if (m_editor) {
        m_editor->render();
        m_editor->endFrame();
    }
}

} // namespace MetaForge
