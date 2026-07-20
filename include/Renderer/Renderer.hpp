#pragma once

#include "Core/Types.hpp"
#include "Core/Window.hpp"
#include "ECS/ECS.hpp"
#include "Renderer/GBuffer.hpp"
#include "Renderer/Shader.hpp"
#include <glm/glm.hpp>

namespace MetaForge {

struct LightData {
    glm::vec4 position;      // xyz = position, w = type
    glm::vec4 direction;     // xyz = direction, w = spot angle
    glm::vec4 color;         // rgb = color, a = intensity
    glm::vec4 shadowParams;  // x = bias, yz = padding, w = enabled
};

constexpr u32 MAX_LIGHTS = 256;

class Renderer {
public:
    Renderer();
    ~Renderer();

    bool initialize(Window& window);
    void shutdown();

    void render(World& world);
    void resize(i32 width, i32 height);

    [[nodiscard]] GBuffer& getGBuffer() { return m_gBuffer; }
    [[nodiscard]] const GBuffer& getGBuffer() const { return m_gBuffer; }
    [[nodiscard]] Shader& getGeometryShader() { return m_geometryShader; }
    [[nodiscard]] Shader& getLightingShader() { return m_lightingShader; }

private:
    void initializeShaders();
    void initializeQuad();
    void renderGeometryPass(World& world);
    void renderLightingPass();
    void setupCSM(const glm::mat4& viewProj);

    Window* m_window = nullptr;
    GBuffer m_gBuffer;
    Shader m_geometryShader;
    Shader m_lightingShader;

    // Fullscreen quad for deferred pass
    GLuint m_quadVAO = 0;
    GLuint m_quadVBO = 0;

    // Shadow mapping
    GLuint m_shadowMapFBO = 0;
    GLuint m_shadowMapTexture = 0;
    i32 m_shadowMapResolution = 4096;

    // CSM data
    std::array<glm::mat4, 4> m_cascadeMatrices;
    std::array<f32, 5> m_cascadeSplits = {0.0f, 0.1f, 0.3f, 0.6f, 1.0f};

    // Lighting data
    std::array<LightData, MAX_LIGHTS> m_lights;
    u32 m_lightCount = 0;
};

} // namespace MetaForge
