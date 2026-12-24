#ifndef GAMESPECIFICATION_H
#define GAMESPECIFICATION_H

#include <list>
#include <memory>
#include <string>
#include <vector>

#include "GameOpt.h"

std::string ReplaceAll(std::string &str, size_t start_pos, size_t end_pos, const std::string& from, const std::string& to);
void testReplaceAll();
void testSplit();

namespace GalaxyNG
{

/****s* Create/newplayer
 * NAME
 *   newplayer --
 * SOURCE
 */
class NewPlayer
{
public:
    friend std::ostream& operator<<(std::ostream&, const GalaxyNG::NewPlayer&);

//protected:
    std::string name;
    std::string addr;
    std::string pswd;
    int             numberOfHomePlanets;
    std::vector<double> coreSizes;    /* array of doubles; */
    std::vector<double> coreXOffset;
    std::vector<double> coreYOffset;
    int             team;
    int             done;         /* has been selected in a team game */
};

/**********/


/****s* Create/gamespecification
 * NAME
 *   gamespecification --
 * FUNCTIONS
 *   Defines the layout of a game, and other things too.
 * SOURCE
 */
class GameSpecification
{
public:
    GameSpecification();
    GameSpecification( const std::string &name, int numPlayers );

    void parseString( const std::string &spec_str );

    std::string getName() const { return name; }
    GameOpt getGameOptions() const { return gameOptions; }
    bool getTeamGame() const { return teamGame; }
    int getGalaxySize() const { return galaxySize; }
    std::list<std::shared_ptr<NewPlayer>> getPlayers() const { return players; }
    double getMinDist() const { return minDist; }
    double getRadiusSecondaryPlanets() const { return radiusSecondaryPlanets; }
    double getRadiusEmptyPlanets() const { return radiusEmptyPlanets; }
    int getNumberOfEmptyPlanets() const { return numberOfEmptyPlanets; }
    int getNumberOfStuffPlanets() const { return numberOfStuffPlanets; }

    friend std::ostream& operator<<(std::ostream&, const GalaxyNG::GameSpecification&);

protected:
    std::string name;
    std::list<std::shared_ptr<NewPlayer>> players;
    int          galaxySize;
    double          minDist;
    double          radiusEmptyPlanets;
    double          radiusSecondaryPlanets;
    int             numberOfHomePlanets;
    std::vector<double> coreSizes;    // Default size of each core home planet
    int             numberOfEmptyPlanets;
    int             numberOfStuffPlanets;
    int             numberOfPlayers;
    int             numberOfRows;
    int             numberOfColumns;
    bool            teamGame;
    GameOpt         gameOptions;  // CB 20010425
};
}

//std::ostream& operator<<(std::ostream&, const GalaxyNG::GameSpecification&);
#endif // GAMESPECIFICATION_H
