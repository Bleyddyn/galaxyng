#include "Planet.h"
#include "Player.h"
#include "ShipType.h"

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
    routes.resize( static_cast<int>(CG::MAXCARGO) );
}

std::string toString( GalaxyNG::ProductType prod )
{
    switch(prod)
    {
    case PR::CAP: return "Cap"; break;
    case PR::MAT: return "Mat"; break;
    case PR::SHIP: return "Ship"; break;
    case PR::DRIVE: return "Drive"; break;
    case PR::WEAPONS: return "Weapons"; break;
    case PR::SHIELDS: return "Shields"; break;
    case PR::CARGO: return "Cargo"; break;
    default: break;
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

bool Planet::saveGame(std::ostream &os)
{
    auto write = [&os](auto val) { os << val << std::endl; };

    write( name );
    if( owner )
        write( owner->getName() );
    else
        write( "" );
    write( x );
    write( y );
    write( size );
    write( resources );
    write( pop );
    write( ind );
    write( static_cast<int>(producing) );
    if( producingshiptype )
        write( producingshiptype->getName() );
    else
        write( "" );
    write( cap );
    write( mat );
    write( col );
    write( inprogress );
    write( spent );

    return true;
}

bool Planet::saveRoutes(std::ostream &os)
{
    auto write = [&os](auto val) { os << val << std::endl; };

    for( size_t i=0; i < static_cast<int>(CG::MAXCARGO); i++ )
    {
        if( routes[i] )
            write( routes[i]->getName() );
        else
            write( "" );
    }
    return true;
}

}
