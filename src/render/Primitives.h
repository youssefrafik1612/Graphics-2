#pragma once

#include "render/Mesh.h"

namespace Primitives
{

    Mesh CreatePlane(float sizeX, float sizeZ, float metresPerTile, unsigned int diffuseTexture);

    Mesh CreateBox(const glm::vec3& size, unsigned int diffuseTexture, float metresPerTile = 1.0f);
}
