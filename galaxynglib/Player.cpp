#include "Player.h"

namespace GalaxyNG
{
Player::Player() {}

Player::Player(const std::string &name, const std::string &pswd, const std::string &addr, int team,
               double init_drive, double init_weapons, double init_shields, double init_cargo, double gsize) :
    name(name),
    addr(addr),
    pswd(pswd),
    pswdstate(1),
    drive(init_drive),
    weapons(init_weapons),
    shields(init_shields),
    cargo(init_cargo),
    msize(gsize),
    realName("none"),
    team(team)
{
    flags =
        F_ANONYMOUS | F_AUTOUNLOAD | F_PRODTABLE | F_SORTGROUPS |
        F_GROUPFORECAST | F_PLANETFORECAST | F_SHIPTYPEFORECAST |
        F_ROUTESFORECAST /*| F_XMLREPORT */  | F_TXTREPORT;
}

std::ostream& operator<<(std::ostream &os, const GalaxyNG::Player &player)
{
    os << "Player " << player.name << std::endl;
    os << "   Addr: " << player.addr << std::endl;
    return os;
}


}
