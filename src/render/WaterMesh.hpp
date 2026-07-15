#pragma once

#include <glad/gl.h>

#include <memory>

class Shader;
class Texture2D;

// The 3D water surface: a grid mesh displaced in the vertex shader by the
// wave height field, shaded with refraction of the table pass, Fresnel and a
// GGX highlight.
class WaterMesh
{
public:
    explicit WaterMesh(int resolution);
    ~WaterMesh();

    WaterMesh(const WaterMesh&) = delete;
    WaterMesh& operator=(const WaterMesh&) = delete;

    void render(const Texture2D& heightField,
                int simSize,
                const Texture2D& tableColor,
                const float* viewProj,
                float camX, float camY, float camZ,
                int screenWidth, int screenHeight,
                float baseHeight,
                float heightScale,
                float time) const;

private:
    std::unique_ptr<Shader> m_shader;
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ibo = 0;
    GLsizei m_indexCount = 0;
};
