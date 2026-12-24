#ifndef PLANETCLAIM_H
#define PLANETCLAIM_H

#include <string>
#include <memory>

namespace GalaxyNG
{

class Planet;

/****s* GameElements/planet_claim
 * NAME
 *   planet_claim
 * PURPOSE
 *   Structure to keep track which planets a race claims.
 * SOURCE
 */
class PlanetClaim
{
public:
    PlanetClaim();
protected:
    std::string name;
    std::shared_ptr<Planet> planet_claimed;

};
}
#endif // PLANETCLAIM_H
