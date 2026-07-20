#pragma once

#include "Core/Types.hpp"
#include "ECS/ECS.hpp"
#include <glm/glm.hpp>

namespace MetaForge {

// Transform component - stores position, rotation, and scale
struct TransformComponent : public Component {
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);  // Euler angles in radians
    glm::vec3 scale = glm::vec3(1.0f);

    [[nodiscard]] glm::mat4 getMatrix() const;
    [[nodiscard]] glm::mat4 getRotationMatrix() const;
};

// Camera component - defines view and projection matrices
struct CameraComponent : public Component {
    f32 fov = 90.0f;
    f32 nearPlane = 0.1f;
    f32 farPlane = 1000.0f;
    f32 aspectRatio = 16.0f / 9.0f;
    bool isOrthographic = false;
    f32 orthoSize = 10.0f;

    [[nodiscard]] glm::mat4 getProjectionMatrix() const;
    [[nodiscard]] glm::mat4 getViewMatrix(const glm::mat4& transform) const;
};

// Mesh component - references a mesh resource
struct MeshComponent : public Component {
    u32 meshID = 0;
    bool castShadows = true;
    bool receiveShadows = true;
};

// Material component - PBR material properties
struct MaterialComponent : public Component {
    glm::vec3 albedo = glm::vec3(1.0f);
    f32 metallic = 0.0f;
    f32 roughness = 1.0f;
    f32 ao = 1.0f;
    f32 emissiveStrength = 0.0f;
    glm::vec3 emissiveColor = glm::vec3(0.0f);

    // Texture IDs (0 means no texture)
    u32 albedoMap = 0;
    u32 normalMap = 0;
    u32 metallicRoughnessMap = 0;
    u32 aoMap = 0;
    u32 emissiveMap = 0;
};

// Light component - defines light properties
enum class LightType {
    Directional,
    Point,
    Spot
};

struct LightComponent : public Component {
    LightType type = LightType::Directional;
    glm::vec3 color = glm::vec3(1.0f);
    f32 intensity = 1.0f;
    f32 range = 10.0f;
    f32 spotAngle = 45.0f;
    f32 spotOuterAngle = 50.0f;
    
    // Shadow properties
    bool castShadows = true;
    i32 shadowMapResolution = 2048;
};

// Rigidbody component - physics body
struct RigidbodyComponent : public Component {
    f32 mass = 1.0f;
    glm::vec3 velocity = glm::vec3(0.0f);
    glm::vec3 angularVelocity = glm::vec3(0.0f);
    bool isKinematic = false;
    bool useGravity = true;
};

// Tag component - for entity identification
struct TagComponent : public Component {
    std::string tag;
};

// Name component - display name for editor
struct NameComponent : public Component {
    std::string name;
};

// Skybox component
struct SkyboxComponent : public Component {
    u32 cubemapID = 0;
    f32 exposure = 1.0f;
};

} // namespace MetaForge
