#include "ShipType.h"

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
}
