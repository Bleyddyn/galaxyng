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

    std::string getName() const { return name; }
    double getDrive() const { return drive; }
    double getShields() const { return shields; }
    double getWeapons() const { return weapons; }
    double getCargo() const { return cargo; }

    double mass() const; // doesn't include cargo
    double weaponMass() const;

    bool saveGame(std::ostream &os);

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
