#include "Group.h"
#include "FleetName.h"
#include "Game.h"
#include "Planet.h"
#include "ShipType.h"
#include <cmath>

namespace GalaxyNG
{
Group::Group() {}

void Group::preCompute( std::shared_ptr<Game> game )
{
    attack = groupAttack();
    defense = groupDefense();
    location = groupLocation( game );
}

double Group::groupDefense() const
{
    double res;

    res = type->getShields() * shields * BATTLEMAGIC / std::pow(shipmass(), .333333333333333);
    return res;
}

double Group::groupAttack() const
{
    return weapons * type->getWeapons();
}

double Group::shipmass() const
{
    double l;
    double res;

    l = load;
    if (cargo)
        l /= cargo;
    res = type->mass() + l;
    return res;
}

std::shared_ptr<Planet> Group::groupLocation( std::shared_ptr<Game> game ) const
{
    std::shared_ptr<Planet> p;

    if( dist == 0 )
        p = where;
    else if( dist == game->distance(where, from) )
        p = from;

    return p;
}

/****f* Util/groupSpeed
 * NAME
 *   groupsSpeed -- compute the speed of a ship in a group of ships.
 * SYNOPSIS
 *   double groupSpeed(group *g)
 * FUNCTION
 *   Compute the speed of a ship in a group of ships, based on the
 *   mass of the ship and the drive technology.
 * SOURCE
 */

double Group::speed() const
{
    double res;
    res = type->getDrive() * drive * DRIVEMAGIC / shipmass();
    return res;
}

bool Group::checkIntegrity() const
{
    bool fleet_speed_ok = speed() < thefleet->getSpeed();
    return fleet_speed_ok && (ships > 0) && (left > 0) && (defense > 0) && (attack > 0);
}

bool Group::saveGame(std::ostream &os)
{
    auto write = [&os](auto val) { os << val << std::endl; };

    write( type->getName() );

    write( number );
    write( drive );
    write( weapons );
    write( shields );
    write( cargo );
    write( loadtype );
    write( load );
    if ( from )
        write( from->getName() );
    else
        write( "" );
    if ( where )
        write( where->getName() );
    else
        write( 0 );
    write( dist );
    write( ships );
    if ( thefleet )
        write( thefleet->getName()  );
    else
        write( 0 );

    return true;
}
}
