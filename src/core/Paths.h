#pragma once
// =====================================================================
//  Paths.h  -  finds the project root (the folder that holds shaders/
//  and assets/), so the exe works from anywhere: Visual Studio
//  (x64/Debug), a CMake build/ folder, or a double-click.
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include <string>

namespace Paths
{
    // Call once at startup with argv[0]. Returns false if shaders/ was not found.
    bool Init(const char* argv0);

    // "assets/models/x.obj" -> "<root>/assets/models/x.obj" (forward slashes).
    // Absolute paths are returned unchanged.
    std::string Resolve(const std::string& relativePath);

    // True if the (project-relative or absolute) file exists.
    bool Exists(const std::string& relativePath);

    const std::string& Root();
}
