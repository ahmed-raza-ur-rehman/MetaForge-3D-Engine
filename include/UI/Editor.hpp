#pragma once

#include "Core/Types.hpp"
#include "Core/Window.hpp"
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

namespace MetaForge {

class Renderer;

struct EditorConfig {
    bool showDemoWindow = false;
    bool showMetrics = true;
    bool showHierarchy = true;
    bool showInspector = true;
    bool showViewport = true;
};

class Editor {
public:
    Editor();
    ~Editor();

    bool initialize(Window& window, Renderer& renderer);
    void shutdown();

    void beginFrame();
    void update(f32 deltaTime);
    void render();
    void endFrame();

    [[nodiscard]] const EditorConfig& getConfig() const { return m_config; }
    void setConfig(const EditorConfig& config) { m_config = config; }

private:
    void renderMenuBar();
    void renderViewport();
    void renderHierarchyPanel();
    void renderInspectorPanel();
    void renderMetricsPanel();

    Window* m_window = nullptr;
    Renderer* m_renderer = nullptr;
    EditorConfig m_config;
    bool m_initialized = false;
};

} // namespace MetaForge
