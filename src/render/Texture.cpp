#include "render/Texture.h"

#include "core/GL.h"

#include <stb_image.h>

#include <iostream>
#include <vector>

namespace
{
    unsigned int g_white = 0;
    unsigned int g_specular = 0;
    unsigned int g_checker = 0;
}

namespace Texture
{
    unsigned int CreateFromPixels(const unsigned char* rgba, int width, int height, bool repeat, bool mipmaps)
    {
        if (!rgba || width <= 0 || height <= 0) return 0;

        unsigned int id = 0;
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
        if (mipmaps) glGenerateMipmap(GL_TEXTURE_2D);

        const GLint wrap = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glBindTexture(GL_TEXTURE_2D, 0);
        return id;
    }

    unsigned int LoadFromFile(const std::string& fullPath)
    {
        // Assimp flips the UVs (aiProcess_FlipUVs), so images are NOT flipped here.
        stbi_set_flip_vertically_on_load(0);
        int w = 0, h = 0, channels = 0;
        unsigned char* data = stbi_load(fullPath.c_str(), &w, &h, &channels, 4);
        if (!data)
        {
            std::cerr << "[Texture] failed to load " << fullPath << " (" << stbi_failure_reason() << ")\n";
            return 0;
        }
        const unsigned int id = CreateFromPixels(data, w, h, true, true);
        stbi_image_free(data);
        return id;
    }

    unsigned int LoadFromMemory(const unsigned char* bytes, int sizeBytes)
    {
        stbi_set_flip_vertically_on_load(0);
        int w = 0, h = 0, channels = 0;
        unsigned char* data = stbi_load_from_memory(bytes, sizeBytes, &w, &h, &channels, 4);
        if (!data)
        {
            std::cerr << "[Texture] failed to decode embedded texture (" << stbi_failure_reason() << ")\n";
            return 0;
        }
        const unsigned int id = CreateFromPixels(data, w, h, true, true);
        stbi_image_free(data);
        return id;
    }

    unsigned int CreateSolid(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    {
        const unsigned char px[4] = { r, g, b, a };
        return CreateFromPixels(px, 1, 1, true, false);
    }

    unsigned int White()
    {
        if (!g_white) g_white = CreateSolid(255, 255, 255);
        return g_white;
    }

    unsigned int DefaultSpecular()
    {
        if (!g_specular) g_specular = CreateSolid(60, 60, 60);
        return g_specular;
    }

    unsigned int Checker()
    {
        if (!g_checker)
        {
            const int size = 64, cell = 8;
            std::vector<unsigned char> px(size * size * 4);
            for (int y = 0; y < size; ++y)
                for (int x = 0; x < size; ++x)
                {
                    const bool on = ((x / cell) + (y / cell)) % 2 == 0;
                    unsigned char* p = &px[(y * size + x) * 4];
                    p[0] = on ? 255 : 20;
                    p[1] = on ? 0 : 20;
                    p[2] = on ? 255 : 20;
                    p[3] = 255;
                }
            g_checker = CreateFromPixels(px.data(), size, size, true, true);
        }
        return g_checker;
    }

    void Delete(unsigned int id)
    {
        if (id) glDeleteTextures(1, &id);
    }

    void ReleaseDefaults()
    {
        Delete(g_white);
        Delete(g_specular);
        Delete(g_checker);
        g_white = g_specular = g_checker = 0;
    }
}
