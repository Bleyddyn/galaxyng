#include "Participant.h"
#include "Group.h"

namespace GalaxyNG
{
Participant::Participant() {}

bool Participant::checkIntegrity() const
{
    for( auto &group: groups )
    {
        if( !group->checkIntegrity() )
            return false;
    }
    return true;
}
}
