#pragma once

#include "Core/Types.hpp"
#include <glad/glad.h>
#include <string>

namespace MetaForge {
namespace Debug {

inline void checkGLError(const char* file, i32 line) {
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) {
        std::string error;
        switch (err) {
            case GL_INVALID_ENUM: error = "GL_INVALID_ENUM"; break;
            case GL_INVALID_VALUE: error = "GL_INVALID_VALUE"; break;
            case GL_INVALID_OPERATION: error = "GL_INVALID_OPERATION"; break;
            case GL_STACK_OVERFLOW: error = "GL_STACK_OVERFLOW"; break;
            case GL_STACK_UNDERFLOW: error = "GL_STACK_UNDERFLOW"; break;
            case GL_OUT_OF_MEMORY: error = "GL_OUT_OF_MEMORY"; break;
            case GL_INVALID_FRAMEBUFFER_OPERATION: error = "GL_INVALID_FRAMEBUFFER_OPERATION"; break;
            default: error = "UNKNOWN"; break;
        }
        // Log error - using printf to avoid circular dependency with Logger
        printf("[OpenGL Error] %s at %s:%d\n", error.c_str(), file, line);
    }
}

#define GL_CHECK() Debug::checkGLError(__FILE__, __LINE__)

class ScopedTimer {
public:
    explicit ScopedTimer(const char* name) 
        : m_name(name), m_start(std::chrono::high_resolution_clock::now()) {}
    
    ~ScopedTimer() {
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - m_start).count();
        printf("[Profile] %s: %lld us\n", m_name, static_cast<long long>(duration));
    }

private:
    const char* m_name;
    std::chrono::time_point<std::chrono::high_resolution_clock> m_start;
};

#define PROFILE_SCOPE(name) Debug::ScopedTimer scopedTimer_##__LINE__(name)

} // namespace Debug
} // namespace MetaForge
