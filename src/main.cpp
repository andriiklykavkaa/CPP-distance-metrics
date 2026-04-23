#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>
#include <random>
#include <string>
#include <fstream>
#include <sstream>

#include "core/Shader.h"
#include "core/GraphicsContext.h"
#include "core/VertexArray.h"
#include "core/VertexBuffer.h"
#include "core/IndexBuffer.h"



const unsigned int SCR_WIDTH = 500;
const unsigned int SCR_HEIGHT = 500;

namespace Utils
{
std::string readShader(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << path << std::endl;
        return "";
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

std::vector<glm::vec2> extractDots(const std::string& path)
{
    std::vector<glm::vec2> result;
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << path << std::endl;
        return result;
    }
    float width = (float)SCR_WIDTH;
    float height = (float)SCR_HEIGHT;


    std::string line;
    while(std::getline(file, line))
    {
        if (line.empty()) { continue; }
        size_t comma = line.find(",");
        if (comma != std::string::npos)
        {
            float x = std::stof(line.substr(0, comma));
            float y = std::stof(line.substr(comma + 1));
            result.push_back(glm::vec2(x / width, 1.0f - (y / height)));
        }
    }

    return result;
}

}

int main()
{
    GraphicsContext* context = GraphicsContext::CreateContext();
    if (!context->Init(SCR_WIDTH, SCR_HEIGHT, "Voronoi Diagram", false)) {
        return -1;
    }

    float vertices[] = {
         1.0f,  1.0f, 0.0f,
         1.0f, -1.0f, 0.0f,
        -1.0f, -1.0f, 0.0f,
        -1.0f,  1.0f, 0.0f 
    };
    unsigned int indices[] = {
        0, 1, 3,
        1, 2, 3 
    };

    VertexArray VAO;

    VertexBuffer VBO(vertices, sizeof(vertices));
    VALayout layout;
    layout.Push<float>(3);
    VAO.AddVertexBuffer(VBO, layout);

    IndexBuffer IBO(indices, sizeof(indices));

     std::string vsSource = Utils::readShader("assets/shaders/shader.vs");
    std::string fsSource = Utils::readShader("assets/shaders/euclid_shader.fs");
    // std::string fsSource = Utils::readShader("assets/shaders/manhattan_shader.fs");
    // std::string fsSource = Utils::readShader("assets/shaders/chebyshev_shader.fs");
    // std::string fsSource = Utils::readShader("assets/shaders/minkovski_/shader.fs");
    Shader* shader = Shader::FromGLSLText(vsSource, fsSource);

    std::vector<glm::vec2> points = Utils::extractDots("assets/data/dots.txt");
    const int numPoints = points.size();
    std::vector<glm::vec3> colors(numPoints);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> distrib(0.0, 1.0);

    for (int i = 0; i < numPoints; ++i) {
        colors[i] = glm::vec3(distrib(gen), distrib(gen), distrib(gen));
    }

    glm::vec2 resolution = {(float)SCR_WIDTH, (float)SCR_HEIGHT};

    while (!context->ShouldClose())
    {
        context->SetViewport();
        glm::vec2 displaySize = context->GetViewportSize();


        shader->Bind();
        glUniform1i(shader->GetUniform("numPoints"), numPoints);
        for (int i = 0; i < numPoints; ++i) {
            glUniform2fv(shader->GetUniform("points[" + std::to_string(i) + "]"), 1, &points[i][0]);
            glUniform3fv(shader->GetUniform("colors[" + std::to_string(i) + "]"), 1, &colors[i][0]);
        }
        glUniform2fv(shader->GetUniform("resolution"), 1, glm::value_ptr(displaySize));

        VAO.Bind();
        IBO.Bind();
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        context->SwapBuffers();
        context->PollEvents();
    }
    return 0;
}
