#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include <list>
#include <memory>
#include <string>

namespace GalaxyNG
{
class Player;
class Group;

/****s* Battle/participant
 * NAME
 *   participant -- participant in a battle.
 * PURPOSE
 *   Structure to keep track of who took part in a battle.
 * SOURCE
 */
class Participant
{
public:
    Participant();

    bool checkIntegrity() const;

protected:
    std::string name;
    std::shared_ptr<Player> who;
    std::list<std::shared_ptr<Group>> groups;
};

}
#endif // PARTICIPANT_H
