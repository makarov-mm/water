#include "gl/GlslUtil.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

#ifndef SHADER_DIR
#define SHADER_DIR "shaders"
#endif

namespace glsl
{
    std::string readFile(const std::string& path)
    {
        std::ifstream file(path, std::ios::in | std::ios::binary);
        if (!file)
        {
            std::fprintf(stderr, "Failed to open shader file: %s\n", path.c_str());
            std::exit(EXIT_FAILURE);
        }
        std::stringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }

    GLuint compile(GLenum stage,
                   const std::string& relativePath,
                   const std::vector<std::string>& defines)
    {
        const std::string fullPath = std::string(SHADER_DIR) + "/" + relativePath;
        const std::string body = readFile(fullPath);

        std::string source = "#version 450 core\n";
        for (const std::string& def : defines)
        {
            source += "#define " + def + "\n";
        }
        source += body;

        const char* cstr = source.c_str();
        GLuint shader = glCreateShader(stage);
        glShaderSource(shader, 1, &cstr, nullptr);
        glCompileShader(shader);

        GLint status = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
        if (status != GL_TRUE)
        {
            GLint length = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
            std::string log(static_cast<size_t>(length), '\0');
            glGetShaderInfoLog(shader, length, nullptr, log.data());
            std::fprintf(stderr, "Compile error in %s:\n%s\n",
                         relativePath.c_str(), log.c_str());
            std::exit(EXIT_FAILURE);
        }
        return shader;
    }

    GLuint link(const std::vector<GLuint>& shaders)
    {
        GLuint program = glCreateProgram();
        for (GLuint s : shaders)
        {
            glAttachShader(program, s);
        }
        glLinkProgram(program);

        GLint status = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &status);
        if (status != GL_TRUE)
        {
            GLint length = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
            std::string log(static_cast<size_t>(length), '\0');
            glGetProgramInfoLog(program, length, nullptr, log.data());
            std::fprintf(stderr, "Link error:\n%s\n", log.c_str());
            std::exit(EXIT_FAILURE);
        }

        for (GLuint s : shaders)
        {
            glDetachShader(program, s);
            glDeleteShader(s);
        }
        return program;
    }
}
