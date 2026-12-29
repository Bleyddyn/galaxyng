#ifndef PLAYER_H
#define PLAYER_H

#include <memory>
#include <string>
#include <list>

namespace GalaxyNG
{
class ShipType;
class FleetName;
class Alliance;
class Group;
class PlanetClaim;
class Planet;

/****s* GameElements/player
 * NAME
 *   player --
 * PURPOSE
 *   Stores information about a race and the person that plays it.
 * BUGS
 *   This should be called race!
 * ATTRIBUTES
 *    unused3, unused4, unused5
 *                   -- For future expansion.
 *    masslost       -- Total amount of ship mass lost since turn 0.
 *    massproduced   -- Total amount of ship mass produces since turn 0.
 *    rating         -- Used for the high score list.
 *    team           -- for which team does the player play.
 *    realName;      -- For in the Hall of Fame
 * SOURCE
 */
class Player
{
public:
/****d* GameElements/PlayerFlags
 * NAME
 *   PlayerFlags
 * SOURCE
 */

/* Player want to stay anonymous */
#define F_ANONYMOUS          1
#define F_AUTOUNLOAD         2
#define F_PRODTABLE          4
#define F_SORTGROUPS         8
#define F_GROUPFORECAST     16
#define F_PLANETFORECAST    32
#define F_SHIPTYPEFORECAST  64
#define F_ROUTESFORECAST   128
/* used by the rateRace function */
#define F_SORTED           256
/* Compress turn reports before sending then */
#define F_COMPRESS         512
#define F_GPLUS           1024
/* Players ask for a "machine" turn report 19980620 */
#define F_MACHINEREPORT   2048
/* Include a battle protocol */
#define F_BATTLEPROTOCOL  4096
/* Make every /n a cr lf (not used, can be reused) */
#define F_CRLF            8192
/* Players ask for an xml turn report 19990611 */
#define F_XMLREPORT      16384
/* player is no longer active */
#define F_DEAD           32768
/* is a text report wanted? */
#define F_TXTREPORT      65536

public:
    Player();
    Player( const std::string &name, const std::string &pswd, const std::string &addr, int team,
            double init_drive, double init_weapons, double init_shields, double init_cargo, double gsize );

    friend std::ostream& operator<<(std::ostream&, const GalaxyNG::Player&);

    std::string getName() const { return name; }
    std::list<std::shared_ptr<Group>> getGroups() { return groups; }
    void addAlliance( std::shared_ptr<Alliance> all ) { allies.push_back(all); }

    void resetPlanetStats();
    void addPlanetStats( std::shared_ptr<Planet> planet );

    bool checkIntegrity() const;
    bool saveGame(std::ostream &os);
    bool saveAlliances(std::ostream &os);
    bool saveGroups(std::ostream &os);

protected:
    std::string name;
    std::string addr;
    std::string pswd;
    int             pswdstate;
    double          drive;
    double          weapons;
    double          shields;
    double          cargo;
    std::list<std::shared_ptr<FleetName>> fleetnames;
    std::list<std::shared_ptr<ShipType>> shiptypes;
    std::list<std::shared_ptr<Alliance>> allies;
    std::list<std::shared_ptr<Group>> groups;
    double          mx, my, msize;
    std::string realName;     /* For in the Hall of Fame */
    int             team;
    double          masslost;
    double          massproduced;
    int             lastorders;
    long            flags;
    std::list<std::string> orders;
    std::list<std::string> messages;
    std::list<std::string> mistakes;
    std::list<std::shared_ptr<PlanetClaim>> claimed_planets;
    double          totPop;       /* Cache */
    double          totInd;       /* Cache */
    double          totCap;       /* Cache */
    double          totMat;       /* Cache */
    double          totCol;       /* Cache */
    int             numberOfPlanets;      /* Cache */
    int             rating;       /* Used for the high score list */
};
}
#endif // PLAYER_H
