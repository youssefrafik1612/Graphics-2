#pragma once
// =====================================================================
//  Primitives.h  -  simple generated meshes: ground, walls, gizmo cube.
//  (These are NOT "imported models", so they don't count toward the
//   8-models-per-scene rule.)
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include "render/Mesh.h"

namespace Primitives
{
    // Flat XZ plane centred on the origin, normal +Y.
    // The texture repeats every `metresPerTile` metres (e.g. 2 = one tile per 2 m).
    Mesh CreatePlane(float sizeX, float sizeZ, float metresPerTile, unsigned int diffuseTexture);

    // Axis-aligned box centred on the origin (walls, ceiling, placeholders).
    // metresPerTile > 0 tiles the texture by size; <= 0 stretches it 0..1 on every face.
    Mesh CreateBox(const glm::vec3& size, unsigned int diffuseTexture, float metresPerTile = 1.0f);
}
