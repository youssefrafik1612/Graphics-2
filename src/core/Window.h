#pragma once

#include "core/GL.h"
#include <string>

class Window
{
public:
    Window() = default;
    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool Create(int width, int height, const std::string& title, bool vsync);
    void Destroy();

    bool ShouldClose() const;
    void RequestClose();
    void SwapBuffers();
    void PollEvents();
    void SetTitle(const std::string& title);

    GLFWwindow* Handle() const { return m_window; }

    int   FramebufferWidth() const;
    int   FramebufferHeight() const;
    float AspectRatio() const;
    bool  IsMinimized() const;

private:
    GLFWwindow* m_window = nullptr;
    bool        m_glfwReady = false;
};
