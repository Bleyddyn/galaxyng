#include "Battle.h"
#include "Participant.h"

namespace GalaxyNG
{
Shot::Shot()
{

}

Battle::Battle() {}

bool Battle::checkIntegrity() const
{
    for( const std::shared_ptr<Participant> &part: participants ) // Can't use auto here or the compiler warns about Participant.h being unused.
    {
        if( !part->checkIntegrity() )
            return false;
    }
    return true;
}
}
