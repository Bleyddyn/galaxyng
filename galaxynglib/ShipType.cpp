#include "ShipType.h"

#include <iostream>

namespace GalaxyNG
{
ShipType::ShipType() {}

double ShipType::mass() const
{
    double res;
    res = drive + weaponMass() + shields + cargo;
    return res;
}

double ShipType::weaponMass() const
{
    double res;

    res = (attacks ? weapons : 0) +
          ((attacks > 1) ? ((attacks - 1) * 0.5 * weapons) : 0);
    return res;

}

bool ShipType::saveGame(std::ostream &os)
{
    auto write = [&os](auto val) { os << val << std::endl; };

    write( name );
    write( drive );
    write( attacks );
    write( weapons );
    write( shields );
    write( cargo );

    return true;
}

}
