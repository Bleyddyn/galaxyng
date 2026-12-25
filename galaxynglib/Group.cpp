#include "Group.h"
#include "Game.h"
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

double Group::groupDefense()
{
    double res;

    res = type->getShields() * shields * BATTLEMAGIC / std::pow(shipmass(), .333333333333333);
    return res;
}

double Group::groupAttack()
{
    return weapons * type->getWeapons();
}

double Group::shipmass()
{
    double l;
    double res;

    l = load;
    if (cargo)
        l /= cargo;
    res = type->mass() + l;
    return res;
}

std::shared_ptr<Planet> Group::groupLocation( std::shared_ptr<Game> game )
{
    std::shared_ptr<Planet> p;

    if( dist == 0 )
        p = where;
    else if( dist == game->distance(where, from) )
        p = from;

    return p;
}


}
