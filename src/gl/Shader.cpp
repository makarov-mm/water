#include "gl/Shader.hpp"

#include "gl/GlslUtil.hpp"

Shader::Shader(const std::string& vertPath,
               const std::string& fragPath,
               const std::vector<std::string>& defines)
{
    GLuint vert = glsl::compile(GL_VERTEX_SHADER, vertPath, defines);
    GLuint frag = glsl::compile(GL_FRAGMENT_SHADER, fragPath, defines);
    m_program = glsl::link({vert, frag});
}

Shader::~Shader()
{
    if (m_program != 0)
    {
        glDeleteProgram(m_program);
    }
}

void Shader::use() const
{
    glUseProgram(m_program);
}

void Shader::setInt(const char* name, int value) const
{
    glUniform1i(glGetUniformLocation(m_program, name), value);
}

void Shader::setFloat(const char* name, float value) const
{
    glUniform1f(glGetUniformLocation(m_program, name), value);
}

void Shader::setVec2(const char* name, float x, float y) const
{
    glUniform2f(glGetUniformLocation(m_program, name), x, y);
}

void Shader::setVec3(const char* name, float x, float y, float z) const
{
    glUniform3f(glGetUniformLocation(m_program, name), x, y, z);
}

void Shader::setVec4(const char* name, float x, float y, float z, float w) const
{
    glUniform4f(glGetUniformLocation(m_program, name), x, y, z, w);
}

void Shader::setMat4(const char* name, const float* columnMajor16) const
{
    glUniformMatrix4fv(glGetUniformLocation(m_program, name), 1, GL_FALSE, columnMajor16);
}
