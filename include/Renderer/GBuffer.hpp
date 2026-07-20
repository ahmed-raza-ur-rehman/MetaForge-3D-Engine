#pragma once

#include "Core/Types.hpp"
#include <glad/glad.h>
#include <array>

namespace MetaForge {

// G-Buffer texture attachments
enum class GBufferTexture {
    Position = 0,      // World-space position
    Normal,            // World-space normal
    Albedo,            // Albedo/color
    MetallicRoughness, // Metallic (R), Roughness (G), AO (B)
    Depth              // Depth buffer
};

constexpr u32 GBUFFER_TEXTURE_COUNT = 5;

class GBuffer {
public:
    GBuffer();
    ~GBuffer();

    bool initialize(i32 width, i32 height);
    void resize(i32 width, i32 height);
    void cleanup();

    void bindForWriting();
    void bindForReading(u32 startSlot = 0);
    void unbind();

    [[nodiscard]] GLuint getFramebuffer() const { return m_fbo; }
    [[nodiscard]] GLuint getTexture(GBufferTexture texture) const { return m_textures[static_cast<u32>(texture)]; }
    [[nodiscard]] GLuint getDepthTexture() const { return m_depthTexture; }
    [[nodiscard]] i32 getWidth() const { return m_width; }
    [[nodiscard]] i32 getHeight() const { return m_height; }

private:
    void createTextures(i32 width, i32 height);
    void createFramebuffer();
    bool checkCompleteness();

    GLuint m_fbo = 0;
    std::array<GLuint, GBUFFER_TEXTURE_COUNT> m_textures = {};
    GLuint m_depthTexture = 0;
    GLuint m_rbo = 0;  // Renderbuffer for depth/stencil

    i32 m_width = 0;
    i32 m_height = 0;
};

} // namespace MetaForge
