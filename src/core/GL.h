#pragma once
// =====================================================================
//  GL.h  -  include OpenGL through THIS header, never glad/glfw directly.
//  GLAD must be included before GLFW, otherwise you get
//  "OpenGL header already included" errors. This file guarantees it.
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <glad/glad.h>
#include <GLFW/glfw3.h>
