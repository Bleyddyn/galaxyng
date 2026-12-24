#ifndef ALLIANCE_H
#define ALLIANCE_H

#include <string>
#include <list>
#include <memory>

namespace GalaxyNG
{

class Player;

/****s* GalaxyNG/alliance
 * NAME
 *   alliance
 * FUNCTION
 *   Structure to keep track of players who are part of an alliance.
 * SOURCE
 */
class Alliance
{
public:
    Alliance();

protected:
    std::string name;
    std::list<std::shared_ptr<Player>> who;
};
}
#endif // ALLIANCE_H
