#ifndef BATTLE_H
#define BATTLE_H

#include <list>
#include <memory>
#include <string>
#include <vector>

namespace GalaxyNG
{
class Planet;
class Player;
class ShipType;
class Participant;

/****s* Battle/shot
 * NAME
 *   shot
 * PURPOSE
 *   Information about a single shot.
 * SOURCE
 */
class Shot
{
public:
    Shot();

protected:
    std::shared_ptr<Player> attacker;
    std::shared_ptr<ShipType> atype;
    std::shared_ptr<Player> target;
    std::shared_ptr<ShipType> ttype;
    int             result;
};

/****s* Battle/bprotocol
 * NAME
 *   bprotocol --
 * PURPOSE
 *   Keep track of who fired on who (shot).
 * SOURCE
 */
class bprotocol
{
public:
    long            size;         /* maximum size */
    long            cur;          /* current size */
    std::vector<Shot> shots;        /* Array of shots */
};


/****s* Battle/battle
 * NAME
 *   battle -- battle structure
 * PURPOSE
 *   Structure to keep track of all battles that took place.
 *   Can be an element in a standard list.
 * SOURCE
 */

class Battle
{
public:
    Battle();

    bool checkIntegrity() const;

protected:
    std::string name;
    std::shared_ptr<Planet> where;
    std::list<std::shared_ptr<Participant>> participants;
    bprotocol      *protocol;
    int             phase;        /* Either GF_INBATTLE1 or GF_INBATTLE2 */
};
}
#endif // BATTLE_H
