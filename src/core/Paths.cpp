#include "core/Paths.h"

#include <filesystem>
#include <iostream>
#include <system_error>
#include <vector>

namespace fs = std::filesystem;

namespace
{
    std::string g_root = ".";

    bool LooksLikeRoot(const fs::path& dir)
    {
        std::error_code ec;
        return fs::exists(dir / "shaders" / "scene.vert", ec);
    }

    // Walks up from `start` (max 6 levels) looking for the project root.
    bool SearchUpwards(fs::path start, fs::path& found)
    {
        std::error_code ec;
        start = fs::absolute(start, ec);
        for (int i = 0; i < 6 && !start.empty(); ++i)
        {
            if (LooksLikeRoot(start)) { found = start; return true; }
            const fs::path parent = start.parent_path();
            if (parent == start) break;
            start = parent;
        }
        return false;
    }
}

namespace Paths
{
    bool Init(const char* argv0)
    {
        std::vector<fs::path> starts;
        std::error_code ec;
        starts.push_back(fs::current_path(ec));
        if (argv0 && *argv0)
            starts.push_back(fs::absolute(fs::path(argv0), ec).parent_path());

        for (const fs::path& s : starts)
        {
            fs::path found;
            if (SearchUpwards(s, found))
            {
                g_root = found.generic_string();
                std::cout << "[Paths] project root: " << g_root << "\n";
                return true;
            }
        }
        std::cerr << "[Paths] could not find shaders/scene.vert near the exe or the working directory.\n"
                  << "        Run the program from the project folder.\n";
        return false;
    }

    std::string Resolve(const std::string& relativePath)
    {
        if (relativePath.empty()) return relativePath;
        fs::path p(relativePath);
        if (p.is_absolute()) return p.generic_string();
        return (fs::path(g_root) / p).generic_string();
    }

    bool Exists(const std::string& relativePath)
    {
        std::error_code ec;
        return fs::exists(fs::path(Resolve(relativePath)), ec);
    }

    const std::string& Root() { return g_root; }
}
