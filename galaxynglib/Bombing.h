#ifndef BOMBING_H
#define BOMBING_H

#include <list>
#include <memory>
#include <string>

namespace GalaxyNG
{

class Planet;
class Player;
class ShipType;
class Alliance;

/****s* Battle/bombing
 * NAME
 *   bombing -- bombing structure
 * PURPOSE
 *   Structure to keep track of which planets were bombed.
 * SOURCE
 */
class Bombing
{
public:
    Bombing();
protected:
    std::string name;
    std::shared_ptr<Planet> where;
    std::shared_ptr<Player> owner;
    double          pop;
    double          ind;
    int             producing;
    std::shared_ptr<ShipType> producingshiptype;
    double          cap;
    double          mat;
    double          col;
    std::shared_ptr<Player> who;
    std::list<std::shared_ptr<Alliance>> viewers;
};

}
#endif // BOMBING_H
