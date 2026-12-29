#ifndef GROUP_H
#define GROUP_H

#include <string>
#include <memory>

namespace GalaxyNG
{
constexpr const double BATTLEMAGIC=3.107232506;
constexpr const double DRIVEMAGIC=20.0;

class ShipType;
class Planet;
class FleetName;
class Game;

/****s* GameElements/group
 * NAME
 *   group -- group structure
 * FUNCTION
 *   Structure to keep track of groups.
 * ATTRIBUTES
 *   next
 *   cookie
 *   name      - unused.
 *   number    - group number, used as a name.
 *   type      - ship type of the ships in the group.
 *   drive, weapons, shields, cargo  - techlevels of the group.
 *   loadtype  - type of cargo loaded.
 *   load      - the total amount of cargo loaded.
 *   from      - planet of origin.
 *   where     - destination planet.
 *               To see how these are used see groupLocation()
 *   dist      - distance left to destination planet.
 *   ships     - quantity of ships (before a battle if any)
 *   left      - quantity of ships surviving a battle
 *   flags     - see GroupFlags
 *   thefleet  - the fleet the group is part of, if any
 *   attack    - cached for speed
 *   defense   - cached for speed
 *   location  - cached for speed
 *   canshoot  - array with one element per ship that indicates
 *               if the ship can fire or not.
 *   alive     - array with one element per ship that indicates
 *               if the ship is still alive of not.
 *   numberOfAttackers  --
 *   numberOfAttackersLeft  --
 * SOURCE
 */

class Group
{
public:
    Group();

    void preCompute(std::shared_ptr<Game> game);
    double groupDefense() const;
    double groupAttack() const;
    double shipmass() const;
    std::shared_ptr<Planet> groupLocation( std::shared_ptr<Game> game ) const;

    bool checkIntegrity() const;

    double speed() const;

    bool saveGame(std::ostream &os);

protected:
    std::string name;
    int             number;
    std::shared_ptr<ShipType> type;
    double          drive;
    double          weapons;
    double          shields;
    double          cargo;
    int             loadtype;
    double          load;
    std::shared_ptr<Planet> from;
    std::shared_ptr<Planet> where;
    double          dist;
    int             ships;
    int             left;
    long            flags;
    std::shared_ptr<FleetName> thefleet;
    double          attack;
    double          defense;
    int            *canshoot;
    int            *alive;
    int             numberOfAttackers;
    int             numberOfAttackersLeft;
    std::shared_ptr<Planet> location;
};
}
#endif // GROUP_H
