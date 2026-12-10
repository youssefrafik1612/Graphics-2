#pragma once

#include <string>

namespace Paths
{

    bool Init(const char* argv0);

    std::string Resolve(const std::string& relativePath);

    bool Exists(const std::string& relativePath);

    const std::string& Root();
}
