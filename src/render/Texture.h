#pragma once

#include <string>

namespace Texture
{

    unsigned int LoadFromFile(const std::string& fullPath);

    unsigned int LoadFromMemory(const unsigned char* data, int sizeBytes);

    unsigned int CreateFromPixels(const unsigned char* rgba, int width, int height,
                                  bool repeat = true, bool mipmaps = true);

    unsigned int CreateSolid(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255);

    unsigned int White();
    unsigned int DefaultSpecular();
    unsigned int Checker();

    void Delete(unsigned int id);
    void ReleaseDefaults();
}
