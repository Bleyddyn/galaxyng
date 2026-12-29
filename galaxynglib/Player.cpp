#include "Player.h"
#include "Alliance.h"
#include "FleetName.h"
#include "Group.h"
#include "Planet.h"
#include "ShipType.h"

namespace GalaxyNG
{
Player::Player() : Player("", "", "", 0, 0.0, 0.0, 0.0, 0.0, 0.0)
{

}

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
    team(team),
    totPop(0.0),
    totInd(0.0),
    totCap(0.0),
    totMat(0.0),
    totCol(0.0),
    numberOfPlanets(0)
{
    flags =
        F_ANONYMOUS | F_AUTOUNLOAD | F_PRODTABLE | F_SORTGROUPS |
        F_GROUPFORECAST | F_PLANETFORECAST | F_SHIPTYPEFORECAST |
        F_ROUTESFORECAST /*| F_XMLREPORT */  | F_TXTREPORT;
}

void Player::resetPlanetStats()
{
    totPop = 0.0;
    totInd = 0.0;
    totCap = 0.0;
    totMat = 0.0;
    totCol = 0.0;
    numberOfPlanets = 0;
}

void Player::addPlanetStats( std::shared_ptr<Planet> planet )
{
    if( planet->getOwner().get() != this )
        return;

    totPop += planet->getPop();
    totInd += planet->getInd();
    totCap += planet->getCap();
    totMat += planet->getMat();
    totCol += planet->getCol();
    numberOfPlanets++;
}

std::ostream& operator<<(std::ostream &os, const GalaxyNG::Player &player)
{
    os << "Player " << player.name << std::endl;
    os << "   Addr: " << player.addr << std::endl;
    return os;
}

bool Player::checkIntegrity() const
{
    // This fails to check that the group's fleetname is in the player's list of fleetnames
    for( auto &group: groups )
    {
        if( !group->checkIntegrity() )
            return false;
    }
    return true;
}

bool Player::saveGame(std::ostream &os)
{
    auto write = [&os](auto val) { os << val << std::endl; };

    write( name );
    write( addr );
    write( pswd );
    write( drive );
    write( weapons );
    write( shields );
    write( cargo );
    write( mx );
    write( my );
    write( msize );

    write( realName );
    write( team );
    write( masslost );
    write( massproduced );
    write( lastorders );
    write( flags );

    write( "@ShipTypes" );
    for( std::shared_ptr<ShipType> &aShipType : shiptypes )
    {
        aShipType->saveGame(os);
    }
    write( "@EShipTypes" );

    write( "@Fleets" );
    for( std::shared_ptr<FleetName> &aFleetName : fleetnames )
    {
        aFleetName->saveGame(os);
    }
    write( "@EFleets" );

    return true;
}

bool Player::saveAlliances(std::ostream &os)
{
    auto write = [&os](auto val) { os << val << std::endl; };

    for( auto &alliance: allies )
        write( alliance->getWho()->getName() );
    return true;
}

bool Player::saveGroups(std::ostream &os)
{
    for( auto &group: groups )
        group->saveGame(os);

    return true;
}
}
