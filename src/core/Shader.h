#pragma once
#include <glad/glad.h>
#include <OpenGL/OpenGL.h>
#include <unordered_map>

#include <iostream>
#include <cstring>

class Shader {
private:
    GLuint m_RendererID = 0;
    std::unordered_map<std::string, GLint> m_UniformCache{};

    Shader() = default;

    void LoadFromString(const std::string& vertex, const std::string& fragment)
    {
        GLuint vs = Compile(GL_VERTEX_SHADER, vertex);
        GLuint fs = Compile(GL_FRAGMENT_SHADER, fragment);

        GLuint program = glCreateProgram();
        glAttachShader(program, vs);
        glAttachShader(program, fs);
        glLinkProgram(program);

        GLint is_linked = 0;
        glGetProgramiv(program, GL_LINK_STATUS, &is_linked);
        if (!is_linked)
        {
            std::cerr << "Error: Shader linking failed\n";
            glDeleteProgram(program);
            return;
        }

        glDetachShader(program, vs);
        glDetachShader(program, fs);
        glDeleteShader(vs);
        glDeleteShader(fs);

        m_RendererID = program;
    }

    GLuint Compile(GLenum type, const std::string& src)
    {
        GLuint shader = glCreateShader(type);
        const char* c = src.c_str();
        glShaderSource(shader, 1, &c, nullptr);
        glCompileShader(shader);
        return shader;
    }


public:
    static Shader* FromGLSLText(const std::string& vs, const std::string& fs)
    {
        Shader* s = new Shader();
        s->LoadFromString(vs, fs);
        return s;
    }

    ~Shader()
    {
        if (m_RendererID)
        {
            glDeleteProgram(m_RendererID);
        }
    }

    GLuint GetRendererID() { return m_RendererID; }

    GLint GetUniform(const std::string& name)
    {
        if (m_UniformCache.count(name))
        {
            return m_UniformCache[name];
        }

        GLint loc = glGetUniformLocation(m_RendererID, name.c_str());
        m_UniformCache[name] = loc;
        return loc;
    }

    void Bind() { glUseProgram(m_RendererID); }
    void Unbind() { glUseProgram(0); }

    void SetUniformIndex(const std::string& name, unsigned int global_index)
    {
        unsigned int local_index = glGetUniformBlockIndex(m_RendererID, name.c_str());
        glUniformBlockBinding(m_RendererID, local_index, global_index);
    }
};