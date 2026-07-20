#include "UI/Editor.hpp"
#include "Renderer/Renderer.hpp"
#include "Core/Time.hpp"
#include "Utils/Logger.hpp"

namespace MetaForge {

Editor::Editor() = default;

Editor::~Editor() {
    shutdown();
}

bool Editor::initialize(Window& window, Renderer& renderer) {
    m_window = &window;
    m_renderer = &renderer;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 4.0f;
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    if (!ImGui_ImplGlfw_InitForOpenGL(window.getHandle(), true)) {
        Logger::error("Failed to initialize ImGui GLFW backend");
        return false;
    }

    const char* glslVersion = "#version 450";
    if (!ImGui_ImplOpenGL3_Init(glslVersion)) {
        Logger::error("Failed to initialize ImGui OpenGL3 backend");
        ImGui_ImplGlfw_Shutdown();
        return false;
    }

    m_initialized = true;
    Logger::info("Editor initialized successfully");
    return true;
}

void Editor::shutdown() {
    if (!m_initialized) return;

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    m_initialized = false;
    Logger::info("Editor shutdown complete");
}

void Editor::beginFrame() {
    if (!m_initialized) return;

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void Editor::update(f32 deltaTime) {
    (void)deltaTime;
}

void Editor::render() {
    if (!m_initialized) return;

    renderMenuBar();

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDocking;
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

    ImGui::Begin("MetaForge Workspace", nullptr, flags);
    ImGui::PopStyleVar(3);

    ImGuiID dockspaceId = ImGui::GetID("WorkspaceDockSpace");
    ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);
    ImGui::End();

    if (m_config.showViewport) {
        renderViewport();
    }
    if (m_config.showHierarchy) {
        renderHierarchyPanel();
    }
    if (m_config.showInspector) {
        renderInspectorPanel();
    }
    if (m_config.showMetrics) {
        renderMetricsPanel();
    }
    if (m_config.showDemoWindow) {
        ImGui::ShowDemoWindow(&m_config.showDemoWindow);
    }
}

void Editor::endFrame() {
    if (!m_initialized) return;
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Editor::renderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New Scene", "Ctrl+N")) {}
            if (ImGui::MenuItem("Open Scene", "Ctrl+O")) {}
            if (ImGui::MenuItem("Save Scene", "Ctrl+S")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Alt+F4")) {
                // Request engine shutdown
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Edit")) {
            if (ImGui::MenuItem("Undo", "Ctrl+Z")) {}
            if (ImGui::MenuItem("Redo", "Ctrl+Y")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Cut", "Ctrl+X")) {}
            if (ImGui::MenuItem("Copy", "Ctrl+C")) {}
            if (ImGui::MenuItem("Paste", "Ctrl+V")) {}
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Viewport", nullptr, &m_config.showViewport);
            ImGui::MenuItem("Hierarchy", nullptr, &m_config.showHierarchy);
            ImGui::MenuItem("Inspector", nullptr, &m_config.showInspector);
            ImGui::MenuItem("Metrics", nullptr, &m_config.showMetrics);
            ImGui::Separator();
            ImGui::MenuItem("ImGui Demo", nullptr, &m_config.showDemoWindow);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("Documentation")) {}
            if (ImGui::MenuItem("About MetaForge")) {}
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }
}

void Editor::renderViewport() {
    ImGui::Begin("Viewport", &m_config.showViewport);

    ImVec2 availSize = ImGui::GetContentRegionAvail();
    if (availSize.x > 0 && availSize.y > 0) {
        u32 texId = m_renderer->getGBuffer().getTexture(GBufferTexture::Albedo);
        if (texId != 0) {
            ImGui::Image(reinterpret_cast<ImTextureID>(static_cast<uintptr_t>(texId)), 
                        ImVec2(availSize.x, availSize.y),
                        ImVec2(0, 1), ImVec2(1, 0));
        } else {
            ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "No texture available");
        }
    }

    ImGui::End();
}

void Editor::renderHierarchyPanel() {
    ImGui::Begin("Hierarchy", &m_config.showHierarchy);

    ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "Scene Entities");
    ImGui::Separator();

    ImGui::Text("Entity 1");
    if (ImGui::IsItemClicked()) {}
    ImGui::Text("Entity 2");
    if (ImGui::IsItemClicked()) {}
    ImGui::Text("Camera");
    if (ImGui::IsItemClicked()) {}
    ImGui::Text("Directional Light");
    if (ImGui::IsItemClicked()) {}

    ImGui::End();
}

void Editor::renderInspectorPanel() {
    ImGui::Begin("Inspector", &m_config.showInspector);

    ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "Properties");
    ImGui::Separator();

    static char name[64] = "Selected Entity";
    ImGui::InputText("Name", name, sizeof(name));

    ImGui::Separator();
    ImGui::Text("Transform");
    
    static float position[3] = {0.0f, 0.0f, 0.0f};
    ImGui::DragFloat3("Position", position, 0.1f);

    static float rotation[3] = {0.0f, 0.0f, 0.0f};
    ImGui::DragFloat3("Rotation", rotation, 1.0f);

    static float scale[3] = {1.0f, 1.0f, 1.0f};
    ImGui::DragFloat3("Scale", scale, 0.01f, 0.01f, 100.0f);

    ImGui::End();
}

void Editor::renderMetricsPanel() {
    ImGui::Begin("Performance Metrics", &m_config.showMetrics);

    auto& time = Time::getInstance();
    auto& frameTime = time.getFrameTime();

    ImGui::Text("FPS: %.1f", frameTime.fps);
    ImGui::Text("Delta Time: %.4f ms", frameTime.deltaTime * 1000.0f);
    ImGui::Text("Frame Count: %llu", static_cast<unsigned long long>(frameTime.frameCount));
    ImGui::Text("Total Time: %.2f s", frameTime.totalTime);

    ImGui::Separator();

#ifdef GL_DEBUG_OUTPUT
    ImGui::Text("OpenGL Debug: Enabled");
#else
    ImGui::Text("OpenGL Debug: Disabled");
#endif

    ImGui::End();
}

} // namespace MetaForge
