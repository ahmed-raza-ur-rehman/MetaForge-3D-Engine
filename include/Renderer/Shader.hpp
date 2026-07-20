#pragma once

#include "Core/Types.hpp"
#include <string>
#include <unordered_map>
#include <glad/glad.h>

namespace MetaForge {

enum class ShaderType {
    Vertex = GL_VERTEX_SHADER,
    Fragment = GL_FRAGMENT_SHADER,
    Geometry = GL_GEOMETRY_SHADER,
    TessellationControl = GL_TESS_CONTROL_SHADER,
    TessellationEvaluation = GL_TESS_EVALUATION_SHADER,
    Compute = GL_COMPUTE_SHADER
};

class Shader {
public:
    Shader();
    ~Shader();

    bool loadFromFile(const std::string& vertexPath, const std::string& fragmentPath);
    bool loadFromSource(const std::string& vertexSource, const std::string& fragmentSource);
    void use() const;

    [[nodiscard]] GLuint getID() const { return m_programID; }
    [[nodiscard]] bool isValid() const { return m_programID != 0; }

    // Uniform setters
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, i32 value) const;
    void setFloat(const std::string& name, f32 value) const;
    void setVec2(const std::string& name, const glm::vec2& value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setVec4(const std::string& name, const glm::vec4& value) const;
    void setMat3(const std::string& name, const glm::mat3& value) const;
    void setMat4(const std::string& name, const glm::mat4& value) const;

    void setVec2(const std::string& name, f32 x, f32 y) const;
    void setVec3(const std::string& name, f32 x, f32 y, f32 z) const;
    void setVec4(const std::string& name, f32 x, f32 y, f32 z, f32 w) const;

private:
    GLuint compileShader(ShaderType type, const std::string& source);
    bool linkProgram(GLuint vertexShader, GLuint fragmentShader);
    std::string readFile(const std::string& path);
    GLint getUniformLocation(const std::string& name) const;

    GLuint m_programID = 0;
    mutable std::unordered_map<std::string, GLint> m_uniformCache;
};

} // namespace MetaForge
