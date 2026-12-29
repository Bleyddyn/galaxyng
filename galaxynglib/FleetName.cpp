#include "FleetName.h"

#include <iostream>

namespace GalaxyNG
{
FleetName::FleetName() {}

bool FleetName::saveGame(std::ostream &os)
{
    auto write = [&os](auto val) { os << val << std::endl; };

    write( name );

    return true;
}

}
