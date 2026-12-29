#ifndef GAME_H
#define GAME_H

#include <list>
#include <string>
#include <memory>
#include <set>

#include "GameOpt.h"

namespace GalaxyNG
{

class Player;
class Planet;
class Battle;
class Bombing;
class GameSpecification;

/****s* GameElements/game
 * NAME
 *   game -- game structure
 * PURPOSE
 *   Entry point to all data for one game.
 * SOURCE
 */
class Game
{
public:
    static bool createGameDirectories( const std::string &gameName );
    constexpr static const double maxpop = 1000.0;
    constexpr static const int maxTries = 4000; // How many times to try finding a valid location for a new planet
    static const std::string version;

public:
    Game();
    Game( const std::string &name, const GameOpt &options );

    bool createGame( const GameSpecification &gameSpec );
    bool checkIntegrity() const;
    bool saveGame( std::ostream &os );

    std::list<std::shared_ptr<Player>> getPlayers() const { return players; }
    std::list<std::shared_ptr<Planet>> getPlanets() const { return planets; }

    double distance( std::shared_ptr<Planet> p1, std::shared_ptr<Planet> p2 );

protected:
    std::string name;
    //server          serverOptions;
    GameOpt         gameOptions;

    std::string starttime; // the time at which a turn is started, used for sanity check.
    int             turn;
    double          galaxysize;   // CB-20010408
    std::list<std::shared_ptr<Player>> players;      // list with races
    std::list<std::shared_ptr<Planet>> planets;      // list with planets
    std::list<std::shared_ptr<Battle>> battles;      // list with battles
    std::list<std::shared_ptr<Bombing>> bombings;     // list with bombings
    std::list<std::string> messages;     // list with messages

private:
    std::set<std::pair<int,int>> unique; // prevent two planets from being in the same place

    bool createCheckeredLayout(const GameSpecification &gameSpec);
    bool createStandardLayout(const GameSpecification &gameSpec);
    std::shared_ptr<Planet> AddCoreHomePlanet(double min_dist, std::shared_ptr<Player> aPlayer, double size, double px, double py );
    void AddExtraHomePlanet( double x, double y, double size, double max_radius,
                              std::shared_ptr<Player> aPlayer, double px, double py );
    void AddEmptyPlanets( int nplanets, double empty_dist, double x, double y, double low_range, double up_range );
    void AddStuffPlanets( int stuff_planets );
    void RandomizePlanetNumbers();
    void preComputeGroupData();
    void raceStatus();
};
}
#endif // GAME_H
