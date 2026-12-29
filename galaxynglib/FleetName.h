#ifndef FLEETNAME_H
#define FLEETNAME_H

#include <string>

namespace GalaxyNG
{

/****s* GameElements/fleetname
 * NAME
 *   fleetname -- name of a fleet and its speed.
 * PURPOSE
 *   Structure to keep track of all fleet names of a race.
 * NOTES
 *   fleetspeed is computed in the fleetphase(), it is not stored
 *   in the turn file. So fleetspeed is incorrect for most of the
 *   time.
 * SOURCE
 */
class FleetName
{
public:
    FleetName();

    std::string getName() const { return name; }
    double getSpeed() const { return fleetspeed; }

    bool saveGame(std::ostream &os);

protected:
    std::string name;
    double fleetspeed;
};
}
#endif // FLEETNAME_H
