#include "Planet.h"
#include "Player.h"

namespace GalaxyNG
{

Planet::Planet() {}

Planet::Planet(const std::string &name, double x, double y, std::shared_ptr<Player> player, double size, double res, double pop, double ind, ProductType prod ) :
    name(name),
    owner(player),
    x(x),
    y(y),
    size(size),
    resources(res),
    pop(pop),
    ind(ind),
    producing(prod)
{

}

std::string toString( GalaxyNG::ProductType prod )
{
    switch(prod)
    {
    case PR_CAP: return "Cap"; break;
    case PR_MAT: return "Mat"; break;
    case PR_SHIP: return "Ship"; break;
    case PR_DRIVE: return "Drive"; break;
    case PR_WEAPONS: return "Weapons"; break;
    case PR_SHIELDS: return "Shields"; break;
    case PR_CARGO: return "Cargo"; break;
        break;
    }
    return "InvalidProductType";
}

std::ostream& operator<<(std::ostream &os, const GalaxyNG::Planet &planet)
{
    os << "Planet " << planet.name << std::endl;
    if( planet.owner )
        os << "   Owner: " << planet.owner->getName() << std::endl;
    os << "   Loc: " << planet.x << "/" << planet.y << std::endl;
    os << "   Size: " << planet.size << std::endl;
    os << "   Res/Pop/Ind/Prod: " << planet.resources << "/" << planet.pop << "/" << planet.ind << "/" << toString(planet.producing) << std::endl;

    return os;
}

}
