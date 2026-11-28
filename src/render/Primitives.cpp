#include "render/Primitives.h"

#include <utility>

namespace
{
    std::vector<MeshTexture> DiffuseOnly(unsigned int texture)
    {
        std::vector<MeshTexture> t;
        if (texture)
        {
            MeshTexture mt;
            mt.id = texture;
            mt.type = "texture_diffuse";
            mt.path = "<generated>";
            t.push_back(mt);
        }
        return t;
    }

    // Adds one quad (4 vertices, 2 triangles) with the given corners in counter-clockwise order.
    void AddQuad(std::vector<Vertex>& v, std::vector<unsigned int>& idx,
                 const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d,
                 const glm::vec3& normal, const glm::vec2& uvMax)
    {
        const unsigned int base = static_cast<unsigned int>(v.size());
        Vertex va; va.Position = a; va.Normal = normal; va.TexCoords = glm::vec2(0.0f, 0.0f);
        Vertex vb; vb.Position = b; vb.Normal = normal; vb.TexCoords = glm::vec2(uvMax.x, 0.0f);
        Vertex vc; vc.Position = c; vc.Normal = normal; vc.TexCoords = glm::vec2(uvMax.x, uvMax.y);
        Vertex vd; vd.Position = d; vd.Normal = normal; vd.TexCoords = glm::vec2(0.0f, uvMax.y);
        v.push_back(va); v.push_back(vb); v.push_back(vc); v.push_back(vd);
        idx.push_back(base + 0); idx.push_back(base + 1); idx.push_back(base + 2);
        idx.push_back(base + 0); idx.push_back(base + 2); idx.push_back(base + 3);
    }
}

namespace Primitives
{
    Mesh CreatePlane(float sizeX, float sizeZ, float metresPerTile, unsigned int diffuseTexture)
    {
        const float hx = sizeX * 0.5f;
        const float hz = sizeZ * 0.5f;
        const float tile = metresPerTile > 0.0f ? metresPerTile : 1.0f;
        std::vector<Vertex> v;
        std::vector<unsigned int> idx;
        AddQuad(v, idx,
                glm::vec3(-hx, 0.0f,  hz), glm::vec3( hx, 0.0f,  hz),
                glm::vec3( hx, 0.0f, -hz), glm::vec3(-hx, 0.0f, -hz),
                glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(sizeX / tile, sizeZ / tile));
        return Mesh(std::move(v), std::move(idx), DiffuseOnly(diffuseTexture));
    }

    Mesh CreateBox(const glm::vec3& size, unsigned int diffuseTexture, float metresPerTile)
    {
        const glm::vec3 h = size * 0.5f;
        const bool tiled = metresPerTile > 0.0f;
        auto uv = [&](float w, float hgt) {
            return tiled ? glm::vec2(w / metresPerTile, hgt / metresPerTile) : glm::vec2(1.0f);
        };

        std::vector<Vertex> v;
        std::vector<unsigned int> idx;
        // +Z (front)
        AddQuad(v, idx, {-h.x, -h.y,  h.z}, { h.x, -h.y,  h.z}, { h.x,  h.y,  h.z}, {-h.x,  h.y,  h.z}, {0, 0, 1},  uv(size.x, size.y));
        // -Z (back)
        AddQuad(v, idx, { h.x, -h.y, -h.z}, {-h.x, -h.y, -h.z}, {-h.x,  h.y, -h.z}, { h.x,  h.y, -h.z}, {0, 0, -1}, uv(size.x, size.y));
        // +X (right)
        AddQuad(v, idx, { h.x, -h.y,  h.z}, { h.x, -h.y, -h.z}, { h.x,  h.y, -h.z}, { h.x,  h.y,  h.z}, {1, 0, 0},  uv(size.z, size.y));
        // -X (left)
        AddQuad(v, idx, {-h.x, -h.y, -h.z}, {-h.x, -h.y,  h.z}, {-h.x,  h.y,  h.z}, {-h.x,  h.y, -h.z}, {-1, 0, 0}, uv(size.z, size.y));
        // +Y (top)
        AddQuad(v, idx, {-h.x,  h.y,  h.z}, { h.x,  h.y,  h.z}, { h.x,  h.y, -h.z}, {-h.x,  h.y, -h.z}, {0, 1, 0},  uv(size.x, size.z));
        // -Y (bottom)
        AddQuad(v, idx, {-h.x, -h.y, -h.z}, { h.x, -h.y, -h.z}, { h.x, -h.y,  h.z}, {-h.x, -h.y,  h.z}, {0, -1, 0}, uv(size.x, size.z));

        return Mesh(std::move(v), std::move(idx), DiffuseOnly(diffuseTexture));
    }
}
