#pragma once

#include "Core/Types.hpp"
#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

namespace MetaForge {

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoords;
};

class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<u32>& indices);
    ~Mesh();

    void render() const;

    [[nodiscard]] GLuint getVAO() const { return m_vao; }
    [[nodiscard]] u32 getIndexCount() const { return static_cast<u32>(m_indices.size()); }

private:
    void setupMesh();

    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;

    std::vector<Vertex> m_vertices;
    std::vector<u32> m_indices;
};

} // namespace MetaForge
