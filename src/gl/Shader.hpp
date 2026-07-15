#pragma once

#include <glad/gl.h>

#include <string>
#include <vector>

// A linked vertex plus fragment program. Shader source files do not carry a
// version directive. This class prepends "#version 450 core" and any caller
// supplied defines, which lets one GLSL file be reused with different formats.
class Shader
{
public:
    Shader(const std::string& vertPath,
           const std::string& fragPath,
           const std::vector<std::string>& defines = {});
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;
    GLuint id() const { return m_program; }

    void setInt(const char* name, int value) const;
    void setFloat(const char* name, float value) const;
    void setVec2(const char* name, float x, float y) const;
    void setVec3(const char* name, float x, float y, float z) const;
    void setVec4(const char* name, float x, float y, float z, float w) const;
    void setMat4(const char* name, const float* columnMajor16) const;

private:
    GLuint m_program = 0;
};
