#include "Alliance.h"

namespace GalaxyNG
{
Alliance::Alliance(const std::string name, std::shared_ptr<Player> p) : name(name)
{
    if( p )
        who.push_back(p);
}
}
