#pragma once
// =====================================================================
//  Texture.h  -  image files -> OpenGL textures (stb_image).
//  All functions need a current GL context.
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include <string>

namespace Texture
{
    // Loads PNG/JPG/TGA/BMP from disk (full path, NOT project-relative) with mipmaps
    // and GL_REPEAT wrapping. Always uploaded as RGBA. Returns 0 on failure.
    unsigned int LoadFromFile(const std::string& fullPath);

    // Same, from encoded bytes already in memory (textures embedded in .glb / .fbx).
    unsigned int LoadFromMemory(const unsigned char* data, int sizeBytes);

    // Raw RGBA8 pixels -> texture.
    unsigned int CreateFromPixels(const unsigned char* rgba, int width, int height,
                                  bool repeat = true, bool mipmaps = true);

    // 1x1 texture of one colour.
    unsigned int CreateSolid(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255);

    // Built-in defaults, created on first use.
    unsigned int White();            // "no diffuse map": lets the material colour show
    unsigned int DefaultSpecular();  // "no specular map": dim grey so highlights stay visible
    unsigned int Checker();          // magenta/black checker = missing file placeholder

    void Delete(unsigned int id);
    void ReleaseDefaults();          // call before the GL context is destroyed
}
