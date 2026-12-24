#ifndef SHIPTYPE_H
#define SHIPTYPE_H

#include <string>

namespace GalaxyNG
{

/****s* GameElements/shiptype
 * NAME
 *   shiptype -- design of a ship.
 * PURPOSE
 *   Structure to keep track of all shiptypes of a race.
 * SOURCE
 */
class ShipType
{
public:
    ShipType();

protected:
    std::string name;
    double          drive;
    int             attacks;
    double          weapons;
    double          shields;
    double          cargo;
    int             flag;
};

}
#endif // SHIPTYPE_H
