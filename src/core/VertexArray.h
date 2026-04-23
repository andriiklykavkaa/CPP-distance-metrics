#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <vector>

#include "VertexBuffer.h"
 
struct VAElement 
{
    GLuint type = 0;
    unsigned int count = 0;
    unsigned int normalized = 0;

    static unsigned int GetSizeOfType(unsigned int type) 
    {
        switch (type) {
            case GL_FLOAT: return sizeof(float);
            case GL_UNSIGNED_INT: return sizeof(unsigned int);
        }
        return 0;
    }
};

class VALayout
{

private:

    std::vector<VAElement> m_Elements{};
    unsigned int m_Stride = 0;

public:
    template <typename T>
    void Push(unsigned int count);

    template <>
    void Push<float>(unsigned int count) 
    {
        m_Elements.push_back({GL_FLOAT, count, GL_FALSE});
        m_Stride += count * VAElement::GetSizeOfType(GL_FLOAT);
    }

    template<>
    void Push<unsigned int>(unsigned int count) 
    {
        m_Elements.push_back({GL_UNSIGNED_INT, count, GL_FALSE});
        m_Stride += count * VAElement::GetSizeOfType(GL_UNSIGNED_INT);
    }

    const std::vector<VAElement>& GetElements() const { return m_Elements; }
    unsigned int GetStride() const { return m_Stride; }
};


class VertexArray 
{
private:
    GLuint m_RendererID = 0;
    VALayout layout{};
public:

    VertexArray() 
    {
        glGenVertexArrays(1, &m_RendererID);
    }

    ~VertexArray() 
    {
        glDeleteVertexArrays(1, &m_RendererID);
    }

    void Bind() const
    {
        glBindVertexArray(m_RendererID);
    }

    void Unbind() const
    {
        glBindVertexArray(0);
    }

    void AddVertexBuffer(const VertexBuffer& buffer, const VALayout& layout) {
        Bind();
        buffer.Bind();

        const auto& elements = layout.GetElements();

        uint64_t offset = 0;
        for(unsigned int i = 0; i < elements.size(); ++i) 
        {
            const VAElement& e = elements[i];

            glEnableVertexAttribArray(i);
            glVertexAttribPointer(
                i, 
                e.count, 
                e.type, 
                e.normalized, 
                layout.GetStride(), 
                (const void*)offset
            );

            offset += e.count * VAElement::GetSizeOfType(e.type);
        }
    }
};