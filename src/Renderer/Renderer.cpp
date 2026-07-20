#include "Renderer/Renderer.hpp"
#include "ECS/Components.hpp"
#include "Utils/Logger.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace MetaForge {

Renderer::Renderer() = default;

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::initialize(Window& window) {
    m_window = &window;

    if (!m_gBuffer.initialize(window.getWidth(), window.getHeight())) {
        Logger::error("Failed to initialize G-Buffer");
        return false;
    }

    initializeShaders();
    initializeQuad();

    glGenFramebuffers(1, &m_shadowMapFBO);
    
    glGenTextures(1, &m_shadowMapTexture);
    glBindTexture(GL_TEXTURE_2D_ARRAY, m_shadowMapTexture);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_DEPTH_COMPONENT32F,
                 m_shadowMapResolution, m_shadowMapResolution, 4,
                 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    
    GLfloat borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, m_shadowMapFBO);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, m_shadowMapTexture, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    Logger::info("Renderer initialized successfully");
    return true;
}

void Renderer::shutdown() {
    m_gBuffer.cleanup();

    if (m_quadVAO != 0) {
        glDeleteVertexArrays(1, &m_quadVAO);
    }
    if (m_quadVBO != 0) {
        glDeleteBuffers(1, &m_quadVBO);
    }
    if (m_shadowMapFBO != 0) {
        glDeleteFramebuffers(1, &m_shadowMapFBO);
    }
    if (m_shadowMapTexture != 0) {
        glDeleteTextures(1, &m_shadowMapTexture);
    }

    Logger::info("Renderer shutdown complete");
}

void Renderer::render(World& world) {
    renderGeometryPass(world);
    renderLightingPass();
}

void Renderer::resize(i32 width, i32 height) {
    m_gBuffer.resize(width, height);
}

void Renderer::initializeShaders() {
    std::string vertexSrc = R"(
#version 450 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;

out VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} vs_out;

void main() {
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vs_out.FragPos = worldPos.xyz;
    vs_out.Normal = normalize(uNormalMatrix * aNormal);
    vs_out.TexCoords = aTexCoords;
    gl_Position = uProjection * uView * worldPos;
}
)";

    std::string fragSrc = R"(
#version 450 core
in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} fs_in;

layout(location = 0) out vec4 gPosition;
layout(location = 1) out vec4 gNormal;
layout(location = 2) out vec4 gAlbedo;
layout(location = 3) out vec4 gMetallicRoughness;

uniform vec3 uAlbedo;
uniform float uMetallic;
uniform float uRoughness;
uniform float uAO;

void main() {
    gPosition = vec4(fs_in.FragPos, 1.0);
    gNormal = vec4(normalize(fs_in.Normal), 1.0);
    gAlbedo = vec4(uAlbedo, 1.0);
    gMetallicRoughness = vec4(uMetallic, uRoughness, uAO, 1.0);
}
)";

    if (!m_geometryShader.loadFromSource(vertexSrc, fragSrc)) {
        Logger::error("Failed to load geometry shader");
    }

    std::string lightVertSrc = R"(
#version 450 core
layout(location = 0) in vec2 aPos;

out vec2 TexCoords;

void main() {
    TexCoords = aPos * 0.5 + 0.5;
    gl_Position = vec4(aPos, 0.0, 1.0);
}
)";

    std::string lightFragSrc = R"(
#version 450 core
in vec2 TexCoords;

layout(location = 0) out vec4 FragColor;

uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gAlbedo;
uniform sampler2D gMetallicRoughness;

uniform vec3 uViewPos;
uniform vec3 uLightDir;
uniform vec3 uLightColor;
uniform float uLightIntensity;

const float PI = 3.14159265359;

float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;
    float num = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;
    return num / denom;
}

float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = roughness + 1.0;
    float k = r * r / 8.0;
    float num = NdotV;
    float denom = NdotV * (1.0 - k) + k;
    return num / denom;
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);
    return ggx1 * ggx2;
}

vec3 FresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

void main() {
    vec3 position = texture(gPosition, TexCoords).xyz;
    vec3 normal = texture(gNormal, TexCoords).xyz;
    vec4 albedo = texture(gAlbedo, TexCoords);
    vec4 metallicRoughness = texture(gMetallicRoughness, TexCoords);
    
    if (albedo.a < 0.1) discard;
    
    vec3 N = normalize(normal);
    vec3 V = normalize(uViewPos - position);
    vec3 L = normalize(-uLightDir);
    vec3 H = normalize(V + L);
    
    vec3 F0 = vec3(0.04);
    F0 = mix(F0, albedo.rgb, metallicRoughness.r);
    
    float NDF = DistributionGGX(N, H, metallicRoughness.g);
    float G = GeometrySmith(N, V, L, metallicRoughness.g);
    vec3 F = FresnelSchlick(max(dot(H, V), 0.0), F0);
    
    vec3 numerator = NDF * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = numerator / denominator;
    
    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= 1.0 - metallicRoughness.r;
    
    float NdotL = max(dot(N, L), 0.0);
    vec3 diffuse = kD * albedo.rgb / PI;
    
    vec3 radiance = uLightColor * uLightIntensity;
    vec3 color = (diffuse + specular) * radiance * NdotL;
    
    // Ambient
    vec3 ambient = albedo.rgb * 0.03;
    color += ambient;
    
    FragColor = vec4(color, 1.0);
}
)";

    if (!m_lightingShader.loadFromSource(lightVertSrc, lightFragSrc)) {
        Logger::error("Failed to load lighting shader");
    }
}

void Renderer::initializeQuad() {
    float quadVertices[] = {
        -1.0f,  1.0f,  0.0f, 1.0f,
        -1.0f, -1.0f,  0.0f, 0.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
        -1.0f,  1.0f,  0.0f, 1.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f
    };

    glGenVertexArrays(1, &m_quadVAO);
    glGenBuffers(1, &m_quadVBO);
    glBindVertexArray(m_quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glBindVertexArray(0);
}

void Renderer::renderGeometryPass(World& world) {
    m_gBuffer.bindForWriting();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    m_geometryShader.use();

    auto viewPos = glm::vec3(0.0f, 5.0f, 10.0f);
    auto view = glm::lookAt(viewPos, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    auto projection = glm::perspective(glm::radians(45.0f), 
                                        static_cast<float>(m_window->getWidth()) / 
                                        static_cast<float>(m_window->getHeight()),
                                        0.1f, 100.0f);

    m_geometryShader.setMat4("uView", view);
    m_geometryShader.setMat4("uProjection", projection);

    for (size_t i = 0; i < world.getEntityCount(); ++i) {
        Entity entity = world.getEntity(static_cast<EntityID>(i));
        if (!entity.isValid() || !entity.isAlive()) continue;

        if (entity.hasComponent<MeshComponent>() && 
            entity.hasComponent<TransformComponent>()) {
            
            auto& mesh = entity.getComponent<MeshComponent>();
            auto& transform = entity.getComponent<TransformComponent>();

            m_geometryShader.setMat4("uModel", transform.getMatrix());
            
            glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(transform.getMatrix())));
            m_geometryShader.setMat3("uNormalMatrix", normalMatrix);

            if (entity.hasComponent<MaterialComponent>()) {
                auto& material = entity.getComponent<MaterialComponent>();
                m_geometryShader.setVec3("uAlbedo", material.albedo);
                m_geometryShader.setFloat("uMetallic", material.metallic);
                m_geometryShader.setFloat("uRoughness", material.roughness);
                m_geometryShader.setFloat("uAO", material.ao);
            } else {
                m_geometryShader.setVec3("uAlbedo", glm::vec3(1.0f));
                m_geometryShader.setFloat("uMetallic", 0.0f);
                m_geometryShader.setFloat("uRoughness", 1.0f);
                m_geometryShader.setFloat("uAO", 1.0f);
            }

            glBindVertexArray(m_quadVAO);
            glDrawArrays(GL_TRIANGLES, 0, 6);
        }
    }

    m_gBuffer.unbind();
}

void Renderer::renderLightingPass() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);

    m_lightingShader.use();

    for (u32 i = 0; i < 5; ++i) {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_2D, m_gBuffer.getTexture(static_cast<GBufferTexture>(i)));
    }

    m_lightingShader.setInt("gPosition", 0);
    m_lightingShader.setInt("gNormal", 1);
    m_lightingShader.setInt("gAlbedo", 2);
    m_lightingShader.setInt("gMetallicRoughness", 3);

    auto viewPos = glm::vec3(0.0f, 5.0f, 10.0f);
    auto lightDir = glm::normalize(glm::vec3(-0.5f, -1.0f, -0.3f));
    
    m_lightingShader.setVec3("uViewPos", viewPos);
    m_lightingShader.setVec3("uLightDir", lightDir);
    m_lightingShader.setVec3("uLightColor", glm::vec3(1.0f));
    m_lightingShader.setFloat("uLightIntensity", 1.0f);

    glBindVertexArray(m_quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void Renderer::setupCSM(const glm::mat4& viewProj) {
    for (size_t i = 0; i < m_cascadeSplits.size() - 1; ++i) {
        f32 nearZ = m_cascadeSplits[i];
        f32 farZ = m_cascadeSplits[i + 1];
        (void)nearZ;
        (void)farZ;
    }
    (void)viewProj;
}

}
