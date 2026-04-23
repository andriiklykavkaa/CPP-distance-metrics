#pragma once
#include <glad/glad.h>
#include <OpenGL/OpenGL.h>

class IndexBuffer {
private:
    unsigned int m_Count = 0;
    GLuint m_RendererID = 0;
    
public:

    IndexBuffer(const void* data, unsigned int count) : m_Count(count) {
        glGenBuffers(1, &m_RendererID);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(unsigned int), data, GL_STATIC_DRAW);
    }

    ~IndexBuffer() {
        glDeleteBuffers(1, &m_RendererID);
    }

    void Bind() const {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
    }

    void Unbind() const {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

    unsigned int GetCount() const { return m_Count; }
};
