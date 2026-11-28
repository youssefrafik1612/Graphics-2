#include "core/Window.h"

#include <iostream>

namespace
{
    void GlfwErrorCallback(int code, const char* description)
    {
        std::cerr << "[GLFW] error " << code << ": " << description << "\n";
    }
}

Window::~Window()
{
    Destroy();
}

bool Window::Create(int width, int height, const std::string& title, bool vsync)
{
    glfwSetErrorCallback(GlfwErrorCallback);
    if (!glfwInit())
    {
        std::cerr << "[Window] glfwInit failed\n";
        return false;
    }
    m_glfwReady = true;

    // Spec: OpenGL 3.3 or later, core profile.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    glfwWindowHint(GLFW_SAMPLES, 4);  // MSAA: smoother edges

    m_window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!m_window)
    {
        std::cerr << "[Window] glfwCreateWindow failed (does this GPU support OpenGL 3.3?)\n";
        return false;
    }
    glfwMakeContextCurrent(m_window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "[Window] gladLoadGLLoader failed\n";
        return false;
    }
    glfwSwapInterval(vsync ? 1 : 0);

    std::cout << "[Window] OpenGL " << glGetString(GL_VERSION) << " on " << glGetString(GL_RENDERER) << "\n";

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    return true;
}

void Window::Destroy()
{
    if (m_window)
    {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
    if (m_glfwReady)
    {
        glfwTerminate();
        m_glfwReady = false;
    }
}

bool Window::ShouldClose() const { return !m_window || glfwWindowShouldClose(m_window); }
void Window::RequestClose()      { if (m_window) glfwSetWindowShouldClose(m_window, GLFW_TRUE); }
void Window::SwapBuffers()       { if (m_window) glfwSwapBuffers(m_window); }
void Window::PollEvents()        { glfwPollEvents(); }
void Window::SetTitle(const std::string& title) { if (m_window) glfwSetWindowTitle(m_window, title.c_str()); }

int Window::FramebufferWidth() const
{
    int w = 0, h = 0;
    if (m_window) glfwGetFramebufferSize(m_window, &w, &h);
    return w;
}

int Window::FramebufferHeight() const
{
    int w = 0, h = 0;
    if (m_window) glfwGetFramebufferSize(m_window, &w, &h);
    return h;
}

float Window::AspectRatio() const
{
    const int h = FramebufferHeight();
    return h > 0 ? static_cast<float>(FramebufferWidth()) / static_cast<float>(h) : 1.0f;
}

bool Window::IsMinimized() const
{
    return FramebufferWidth() == 0 || FramebufferHeight() == 0;
}
