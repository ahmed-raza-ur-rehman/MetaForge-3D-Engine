#include "Renderer/GBuffer.hpp"
#include "Utils/Logger.hpp"

namespace MetaForge {

GBuffer::GBuffer() = default;

GBuffer::~GBuffer() {
    cleanup();
}

bool GBuffer::initialize(i32 width, i32 height) {
    m_width = width;
    m_height = height;

    createTextures(width, height);
    createFramebuffer();

    if (!checkCompleteness()) {
        Logger::error("G-Buffer framebuffer is not complete");
        return false;
    }

    unbind();
    Logger::info("G-Buffer initialized: {}x{}", width, height);
    return true;
}

void GBuffer::resize(i32 width, i32 height) {
    if (width == m_width && height == m_height) return;

    m_width = width;
    m_height = height;

    // Delete existing textures
    for (GLuint tex : m_textures) {
        if (tex != 0) {
            glDeleteTextures(1, &tex);
        }
    }
    if (m_depthTexture != 0) {
        glDeleteTextures(1, &m_depthTexture);
    }
    if (m_rbo != 0) {
        glDeleteRenderbuffers(1, &m_rbo);
    }

    createTextures(width, height);
    createFramebuffer();
    checkCompleteness();
}

void GBuffer::cleanup() {
    if (m_fbo != 0) {
        glDeleteFramebuffers(1, &m_fbo);
        m_fbo = 0;
    }

    for (GLuint& tex : m_textures) {
        if (tex != 0) {
            glDeleteTextures(1, &tex);
            tex = 0;
        }
    }

    if (m_depthTexture != 0) {
        glDeleteTextures(1, &m_depthTexture);
        m_depthTexture = 0;
    }

    if (m_rbo != 0) {
        glDeleteRenderbuffers(1, &m_rbo);
        m_rbo = 0;
    }
}

void GBuffer::bindForWriting() {
    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);
    glViewport(0, 0, m_width, m_height);

    // Set draw buffers
    std::array<GLenum, 4> drawBuffers = {
        GL_COLOR_ATTACHMENT0,  // Position
        GL_COLOR_ATTACHMENT1,  // Normal
        GL_COLOR_ATTACHMENT2,  // Albedo
        GL_COLOR_ATTACHMENT3   // MetallicRoughness
    };
    glDrawBuffers(static_cast<GLsizei>(drawBuffers.size()), drawBuffers.data());

    // Clear buffers
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void GBuffer::bindForReading(u32 startSlot) {
    for (u32 i = 0; i < GBUFFER_TEXTURE_COUNT; ++i) {
        glActiveTexture(GL_TEXTURE0 + startSlot + i);
        glBindTexture(GL_TEXTURE_2D, m_textures[i]);
    }
}

void GBuffer::unbind() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, m_width, m_height);
}

void GBuffer::createTextures(i32 width, i32 height) {
    glGenTextures(1, &m_textures[static_cast<u32>(GBufferTexture::Position)]);
    glBindTexture(GL_TEXTURE_2D, m_textures[static_cast<u32>(GBufferTexture::Position)]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glGenTextures(1, &m_textures[static_cast<u32>(GBufferTexture::Normal)]);
    glBindTexture(GL_TEXTURE_2D, m_textures[static_cast<u32>(GBufferTexture::Normal)]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glGenTextures(1, &m_textures[static_cast<u32>(GBufferTexture::Albedo)]);
    glBindTexture(GL_TEXTURE_2D, m_textures[static_cast<u32>(GBufferTexture::Albedo)]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glGenTextures(1, &m_textures[static_cast<u32>(GBufferTexture::MetallicRoughness)]);
    glBindTexture(GL_TEXTURE_2D, m_textures[static_cast<u32>(GBufferTexture::MetallicRoughness)]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Depth texture
    glGenTextures(1, &m_depthTexture);
    glBindTexture(GL_TEXTURE_2D, m_depthTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
}

void GBuffer::createFramebuffer() {
    glGenFramebuffers(1, &m_fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);

    // Attach textures
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 
        m_textures[static_cast<u32>(GBufferTexture::Position)], 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D,
        m_textures[static_cast<u32>(GBufferTexture::Normal)], 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D,
        m_textures[static_cast<u32>(GBufferTexture::Albedo)], 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT3, GL_TEXTURE_2D,
        m_textures[static_cast<u32>(GBufferTexture::MetallicRoughness)], 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,
        m_depthTexture, 0);
}

bool GBuffer::checkCompleteness() {
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        Logger::error("Framebuffer incomplete: {}", status);
        return false;
    }
    return true;
}

} // namespace MetaForge
