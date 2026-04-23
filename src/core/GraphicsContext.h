#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <iostream>
#include <string>

class GraphicsContext;

namespace {
    GraphicsContext* C_Context = nullptr;
    bool IS_Focused = true;
    bool IS_Iconified = false;

    void WindowFocusCallback(GLFWwindow* window, int focused)
    {
        if (!C_Context) { return; }
        IS_Focused = (bool)focused;
        if (focused)
        {
            std::cout << "Focused\n";
        }
        else 
        {
            std::cout << "Not focused\n";
        }
    }

    void WindowIconifyCallback(GLFWwindow* window, int iconified)
    {
        if (!C_Context) { return; }
        IS_Iconified = (bool)iconified;
        if (iconified)
        {
            std::cout << "Iconified\n";
        }
        else 
        {
            std::cout << "Not iconified\n";
        }
    }
}
 
class GraphicsContext {
private:
    GLFWwindow* m_Window = nullptr;
    glm::vec2 viewportSize{};


public:
    GraphicsContext() {};
    
    ~GraphicsContext() 
    {
        glfwTerminate();
    }

    static GraphicsContext* CreateContext()
    {
        GraphicsContext* ctx = new GraphicsContext;
        C_Context = ctx;
        return ctx;
    }

    bool IsFocused()
    {
        return IS_Focused;
    }

    bool IsIconified()
    {
        return IS_Iconified;
    }


    bool Init(int w, int h, const std::string& title, bool isFullScreen) 
    {
        if (!glfwInit()) return false;

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

        glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

        GLFWmonitor* monitor = nullptr;

        if (isFullScreen) {
            monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode* mode = glfwGetVideoMode(monitor);
            w = mode->width;
            h = mode->height;
        }

        m_Window = glfwCreateWindow(w, h, title.c_str(), monitor, nullptr);

        if (!m_Window)
        {
            std::cerr << "[Context]: window initialization failed.\n";
            glfwTerminate();
            return false;
        }

        glfwMakeContextCurrent(m_Window);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cerr << "Failed to initialize OpenGL context." << std::endl;
            return false;
        }

        glfwSetWindowFocusCallback(m_Window, WindowFocusCallback);
        glfwSetWindowIconifyCallback(m_Window, WindowIconifyCallback);

        glEnable(GL_DEPTH_TEST);

        SetViewport();
        return true;
    }

    GLFWwindow* GetWindow() 
    {
        return m_Window;
    }

    void SetViewport()
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        int width, height;
        glfwGetFramebufferSize(m_Window, &width, &height);
        glViewport(0, 0, width, height);
        viewportSize = {(float)width, (float)height};
    }

    const glm::vec2& GetViewportSize()
    {
        return viewportSize;
    }

    bool ShouldClose()
    {
        return glfwWindowShouldClose(m_Window);
    }

    void SwapBuffers() 
    {
        glfwSwapBuffers(m_Window);
    }

    void PollEvents() 
    {
        glfwPollEvents();
    }
};