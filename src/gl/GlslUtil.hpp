#pragma once

#include <glad/gl.h>

#include <string>
#include <vector>

// Small helpers shared by Shader and ComputeShader. Reads a GLSL file from the
// SHADER_DIR tree, prepends the version line and defines, and compiles it.
namespace glsl
{
    // Reads a file and returns its full contents. Aborts on failure.
    std::string readFile(const std::string& path);

    // Builds final source as version + defines + body, compiles, and returns
    // the shader object. Aborts with a printed log on error.
    GLuint compile(GLenum stage,
                   const std::string& relativePath,
                   const std::vector<std::string>& defines);

    // Links the given shader objects into a program and returns it.
    GLuint link(const std::vector<GLuint>& shaders);
}
