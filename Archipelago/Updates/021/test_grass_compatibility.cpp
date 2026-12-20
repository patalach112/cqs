#include <GL/glew.h>
#include <SDL3/SDL.h>

#include "Game/World/Vegetation/GrassRenderer.hpp"

#include <type_traits>

static_assert(
    std::is_class_v<Archipelago::GrassRenderer>
);

#include "Game/World/Environment/Geology/StoneRenderer.hpp"

static_assert(
    std::is_class_v<Archipelago::GrassRenderer>
);

static_assert(
    std::is_class_v<Archipelago::StoneRenderer>
);

int main()
{
    return 0;
}
