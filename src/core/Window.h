#pragma once
// =====================================================================
//  Window.h  -  GLFW window + OpenGL 3.3 core context + GLAD.
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include "core/GL.h"
#include <string>

class Window
{
public:
    Window() = default;
    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    // Creates the window, the GL 3.3 core context and loads GL functions.
    bool Create(int width, int height, const std::string& title, bool vsync);
    void Destroy();

    bool ShouldClose() const;
    void RequestClose();
    void SwapBuffers();
    void PollEvents();
    void SetTitle(const std::string& title);

    GLFWwindow* Handle() const { return m_window; }

    // Framebuffer size in pixels: use these for glViewport and the HUD.
    int   FramebufferWidth() const;
    int   FramebufferHeight() const;
    float AspectRatio() const;
    bool  IsMinimized() const;  // framebuffer is 0x0: skip rendering

private:
    GLFWwindow* m_window = nullptr;
    bool        m_glfwReady = false;
};
