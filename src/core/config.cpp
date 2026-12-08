// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#include "core/config.h"

#include "base/paths.h"

#include <cstdlib>
#include <fstream>
#include <string_view>

namespace fm {

static std::string& overridden()
{
    static std::string path;
    return path;
}

std::string settingsFile()
{
    return overridden().empty() ? cutefish::base::paths::cutefishConfig("filemanager") : overridden();
}

void setSettingsFile(std::string path)
{
    overridden() = std::move(path);
}

// Whether XDG_CURRENT_DESKTOP, a colon-separated list, names Cutefish.
static bool isCutefishSession()
{
    const char* desktops = std::getenv("XDG_CURRENT_DESKTOP");
    if (!desktops)
        return false;
    std::string_view rest(desktops);
    while (!rest.empty()) {
        const auto colon = rest.find(':');
        if (rest.substr(0, colon) == "Cutefish")
            return true;
        if (colon == std::string_view::npos)
            break;
        rest.remove_prefix(colon + 1);
    }
    return false;
}

static bool readIsCutefishSystem()
{
    // Cutefish on another distribution, Fedora say, installs the program
    // running application bundles too, but os-release names that
    // distribution; its session still names Cutefish.
    if (isCutefishSession())
        return true;
    for (const char* path : {"/etc/os-release", "/usr/lib/os-release"}) {
        std::ifstream file(path);
        if (!file)
            continue;
        std::string line;
        while (std::getline(file, line)) {
            if (line == "ID=cutefish" || line == "ID=\"cutefish\"" || line == "ID='cutefish'")
                return true;
        }
        return false;
    }
    return false;
}

static bool& cutefishSystem()
{
    static bool cutefish = readIsCutefishSystem();
    return cutefish;
}

bool isCutefishSystem()
{
    return cutefishSystem();
}

void setCutefishSystem(bool cutefish)
{
    cutefishSystem() = cutefish;
}

} // namespace fm
