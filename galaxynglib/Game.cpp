#include "Game.h"
#include "Battle.h"
#include "Group.h"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>
#include <filesystem>
namespace fs = std::filesystem;

#include "GameSpecification.h"
#include "Player.h"
#include "Planet.h"
#include "Alliance.h"

namespace GalaxyNG
{
const std::string Game::version = "GalaxyNG release-7-0, December 2026.";

bool Game::createGameDirectories( const std::string &gameName )
{
    std::vector<std::string> subs{"data", "reports", "orders", "statistics", "forecasts"};
    std::filesystem::perms new_perms = std::filesystem::perms::owner_read |
                                       std::filesystem::perms::owner_write |
                                       std::filesystem::perms::owner_exec;

    fs::path base( "./" + gameName );

    if( fs::exists(base/subs[0]) )
        return false;

    for( auto &sub: subs )
    {
        fs::create_directories(base/sub);
        std::filesystem::permissions(base/sub, new_perms);
    }

    return true;
}

Game::Game() {}

Game::Game(const std::string &name , const GameOpt &options) :
    name(name),
    gameOptions(options),
    turn(0)
{

}

bool Game::createGame( const GameSpecification &gameSpec )
{
    bool created_ok = false;

    galaxysize = gameSpec.getGalaxySize();

    if( gameSpec.getTeamGame() )
    {
        created_ok = createCheckeredLayout( gameSpec );
    }
    else
    {
        created_ok = createStandardLayout( gameSpec );
    }
    if( created_ok )
    {
        if( gameOptions.galactic_peace )
        {
            for( auto &player: players )
            {
                for( auto &player2: players )
                {
                    auto all = std::make_shared<Alliance>("", player2);
                    player->addAlliance(all);
                }
            }
        }
        RandomizePlanetNumbers();
        preComputeGroupData();
        raceStatus();
    }
    return created_ok;
}

bool Game::checkIntegrity() const
{
    bool check = true;
    for( auto &player: players )
    {
        check = check && player->checkIntegrity();
    }

    for( auto &battle: battles )
    {
        check = check && battle->checkIntegrity();
    }
    return check;
}

// Convert os + write to a function template?
// Or pass a function into all the saveGame methods? std::function<bool(const T&)> predicate
bool Game::saveGame(std::ostream &os)
{
    auto write = [&os](auto val) { os << val << std::endl; };
    write(version);
    write(turn);
    write(galaxysize);
    if( !gameOptions.saveGame(os) )
        return false;

    write( "@Players" );
    for( auto &player: players )
        player->saveGame(os);
    write( "@EPlayers" );

    for( auto &player: players )
    {
        write( "@Allies" );
        player->saveAlliances(os);
        write( "@EAllies" );
    }

    write( "@Planets" );
    for( auto &planet: planets )
        planet->saveGame(os);
    write( "@EPlanets" );

    write( "@Routes" );
    for( auto &planet: planets )
    {
        planet->saveRoutes(os);
    }
    write( "@ERoutes" );

    for( auto &player: players )
    {
        write( "@PGroups" );
        player->saveGroups(os);
        write( "@EPGroups" );
    }

    // saveRanTab( turnFile ); // Save random number seed table

    return true;
}

/*
    // Source - https://stackoverflow.com/a/20646320
    // Posted by Brent Bradburn, modified by community. See post 'Timeline' for change history
    // Retrieved 2026-12-27, License - CC BY-SA 3.0

    std::istream& my::getline( std::istream& is, std::streamsize n, std::string& str, char delim )
{
    try
    {
        str.resize(n);
        is.getline(&str[0],n,delim);
        str.resize(is.gcount());
        return is;
    }
    catch(...) { str.resize(0); throw; }
}
*/
double Game::distance(std::shared_ptr<Planet> p1, std::shared_ptr<Planet> p2)
{
    double dx, dy;
    double x1, x2, y1, y2, s1, s2;

    x1 = p1->getX();
    x2 = p2->getX();
    y1 = p1->getY();
    y2 = p2->getY();

    dx = fabs(x1 - x2);
    dy = fabs(y1 - y2);

    if( gameOptions.sphericalGalaxy )
    {
        s1 = galaxysize;
        s2 = galaxysize / 2.0;

        dx = (dx < s2) ? dx : s1 - dx;
        dy = (dy < s2) ? dy : s1 - dy;
    }

    return sqrt(dx * dx + dy * dy);
}

bool Game::createCheckeredLayout(const GameSpecification &gameSpec)
{
    const GameOpt &options(gameSpec.getGameOptions());
    for( auto &newPlayer: gameSpec.getPlayers() )
    {
        auto aPlayer = std::make_shared<Player>(newPlayer->name, newPlayer->pswd, newPlayer->addr, newPlayer->team,
            options.initial_drive, options.initial_weapons, options.initial_shields, options.initial_cargo, gameSpec.getGalaxySize());
        players.push_back(aPlayer);
    }
    return true;
}

bool Game::createStandardLayout(const GameSpecification &gameSpec)
{
    const GameOpt &options(gameSpec.getGameOptions());
    for( auto &newPlayer: gameSpec.getPlayers() )
    {
        auto aPlayer = std::make_shared<Player>(newPlayer->name, newPlayer->pswd, newPlayer->addr, newPlayer->team,
                                                options.initial_drive, options.initial_weapons, options.initial_shields, options.initial_cargo, gameSpec.getGalaxySize());
        players.push_back(aPlayer);

        std::shared_ptr<Planet> corePlanet;
        for( int i = 0; i < newPlayer->numberOfHomePlanets; i++ )
        {
            if( 0 == i )
            {
                corePlanet = AddCoreHomePlanet( gameSpec.getMinDist(),
                                                aPlayer,
                                                newPlayer->coreSizes[i],
                                                newPlayer->coreXOffset[i],
                                                newPlayer->coreYOffset[i] );
                if( !corePlanet )
                {
                    std::cout << "Can't space homeworlds at least " << gameSpec.getMinDist() << " light years apart." << std::endl;
                    std::cout << "Please try again with a larger sized galaxy." << std::endl;
                    return false;
                }

            }
            else
            {
                AddExtraHomePlanet(corePlanet->getX(), corePlanet->getY(),
                                    newPlayer->coreSizes[i],
                                    gameSpec.getRadiusSecondaryPlanets(),
                                    aPlayer,
                                    newPlayer->coreXOffset[i],
                                    newPlayer->coreYOffset[i] );
            }

            if( gameSpec.getNumberOfEmptyPlanets() > 0 )
            {
                AddEmptyPlanets( gameSpec.getNumberOfEmptyPlanets(),
                                   gameSpec.getRadiusEmptyPlanets(), corePlanet->getX(), corePlanet->getY(),
                                   600.0, 700.0 );
            }

            if( gameSpec.getNumberOfStuffPlanets() > 0 )
            {
                AddStuffPlanets( gameSpec.getNumberOfStuffPlanets() );
            }

        }
    }
    return true;
}

float frand( double rmax )
{
    static std::default_random_engine e;
    std::uniform_real_distribution<> dis(0, rmax); // range [0, rmax)
    return dis(e);
}

/****f* Util/frand2
 * NAME
 *   frand2 -- generate a random float, range [-1,1]
 * SYNOPSIS
 *   double frand2(void)
 * FUNCTION
 *   Generate a random float in the range [-1,1]
 * BUGS
 *   Has a non descriptive name.
 * SEE ALSO
 *   frand(), frand3(), krandom()
 * SOURCE
 */
double
frand2(void)
{
    static std::default_random_engine e;
    static std::uniform_real_distribution<> dis(-1, 1);
    return dis(e);
}


/****f* Util/frand3
 * NAME
 *   frand3 -- generate a random integer
 * SYNOPSIS
 *   int frand3(int r)
 * FUNCTION
 *   Generate a random integer in the range [0,r-1]
 * BUGS
 *   This function has a stupid name.
 * SEE ALSO
 *   frand2(), krandom()
 * SOURCE
 */
int frand3( int r )
{
// from: https://www.geeksforgeeks.org/cpp/how-to-generate-random-number-in-range-in-cpp/
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, r-1);

    int randomValue = distrib(gen);

    return randomValue;
}

/****f* Util/round2
 * NAME
 *   round2 -- round a number to 2 decimal places.
 * SYNOPSIS
 *   double round2(double f)
 * NOTES
 *   Has most likely the same effect as ftrunc2(), so one of them
 *   can go.
 * SOURCE
 */

double round2(double f)
{
    int i = f * 100.0;
    f = i / 100.0;
    return f;
}

double round2_new(double f)
{
    return ceil(f * 100) / 100.0;
}

/****f* Create/Add_Core_Home_Planet
 * NAME
 *   Add_Core_Home_Planet -- add a core home planet for a race.
 * FUNCTION
 *   Each race has at least one home planet. This is it's core home
 *   planet. The other home planets are located around it.  This
 *   function allocates a core home planet. It makes sure that there
 *   is a minimum distance between all core home planets.  The core
 *   home planets are all located on a big disc that fits inside the
 *   square galaxy.  The disc is used to prevent races ending up in
 *   one of the corners.
 * INPUTS
 *   min_dist     -- minimum distance between the core planets.
 *   aPlayer      -- race the core planet will belong to.
 * RESULTS
 *   A core plane is added to the game's planet list.  planet_name is
 *   modified, will have the name (number) of this planet.
 *   NULL if something went wrong.
 *****
 */
std::shared_ptr<Planet> Game::AddCoreHomePlanet( double min_dist, std::shared_ptr<Player> aPlayer, double size, double px, double py )
{
    double x, y;

    //printf( "o Adding main home planet.\n" );

    /* if x and y are passed, use them */
    if ( px > 0.0 && py > 0.0 )
    {
        x = px;
        y = py;
        auto key = std::make_pair<int,int>( (int)(x * 100), (int(y * 100)) );
        if( !unique.contains(key) )
        {
            unique.insert( key );
        }
        else
        {
            // TODO: Error message? Probably bad data in the game spec
        }
    }
    else
    {
        bool found_location = false;
        double half_galaxy = galaxysize / 2.0;
        for( int attempt = 0; !found_location; attempt++ )
        {
            double angle = frand( 360.0 ) * ( 2.0 * 3.141592654 / 360.0 );
            double radius = frand( half_galaxy - 4.0 );
            double dx, dy;

            x = round2( radius * cos( angle ) + half_galaxy );
            y = round2( radius * sin( angle ) + half_galaxy );

            if ( x < 0 || x >= galaxysize ||
                y < 0 || y >= galaxysize )
            {
                std::cout << "Bad HomePlanet Loc for galaxy size " << galaxysize << std::endl;
                std::cout << "   " << x << "/" << y << std::endl;
                std::cout << "   " << angle << " " << radius << std::endl;
            }

            // assert( ( x < galaxysize ) && ( x > 0 ) );
            // assert( ( y < galaxysize ) && ( y > 0 ) );

            auto key = std::make_pair<int,int>( (int)(x * 100), (int(y * 100)) );
            if( !unique.contains(key) )
            {
                for( auto &p: planets )
                {
                    if( p->getOwner() )
                    {
                        dx = p->getX() - x;
                        dy = p->getY() - y;
                        if( ((dx * dx) + (dy * dy)) <= (min_dist * min_dist) )
                        {
                            if ( attempt >= maxTries )
                                return nullptr;
                            continue; // too close to another homeworld
                        }
                    }
                }

                // All good!
                unique.insert( key );
                break;
            }
            else
            {
                //printf( "x, y: %.2f,%.2f  ;; key: %s\n", x, y, unode->key );
                if ( attempt >= 4000 )
                    return nullptr;
                continue;
            }
        }
    }

    std::shared_ptr<Planet> planet = std::make_shared<Planet>( std::to_string(planets.size()+1), x, y, aPlayer, size, 10.0, size, size );
    planets.push_back(planet);
    //printPlanetStats( p );
    return planet;
}

/****f* Create/Add_Extra_Home_Planets
 * NAME
 *   Add_Extra_Home_Planets
 * FUNCTION
 *   In addition to its core home planet a race can have
 *   a number of additional home planets. This functions adds these.
 *   They are added randomly on a donut shape disk centered around
 *   the core home planet. The donut hole has a radius of 1, and the
 *   donut disk has a radius of max_radius.
 * SOURCE
 */

void
Game::AddExtraHomePlanet( double x, double y,
                          double size,
                          double max_radius,
                          std::shared_ptr<Player> aPlayer,
                          double px, double py )
{
    double new_x, new_y;

    if ( px > 0.0 && py > 0.0 )
    {
        new_x = px;
        new_y = py;
        auto key = std::make_pair<int,int>( (int)(new_x * 100), (int(new_y * 100)) );
        if( !unique.contains(key) )
        {
            unique.insert( key );
            std::shared_ptr<Planet> planet = std::make_shared<Planet>( std::to_string(planets.size()+1), round2(new_x), round2( new_y ), aPlayer, size );
            planets.push_back(planet);
        }
        else
        {
            // TODO: Error message? Probably bad data in the game spec
        }
    }
    else
    {
        for( int attempt=0; attempt < maxTries; attempt++ )
        {
            double angle = frand( 360.0 ) * ( 2 * 3.141592654 / 360.0 );
            double radius = 1.0 + frand( max_radius - 1.0 );
            new_x = round2( x + sin( angle ) * radius );
            new_y = round2( y + cos( angle ) * radius );
            if ( new_x < 0 || new_x >= galaxysize ) {
                continue;
            }
            if ( new_y < 0 || new_y >= galaxysize ) {
                continue;
            }

            auto key = std::make_pair<int,int>( (int)(new_x * 100), (int(new_y * 100)) );
            if( !unique.contains(key) )
            {
                unique.insert( key );
                std::shared_ptr<Planet> planet = std::make_shared<Planet>( std::to_string(planets.size()+1), round2(new_x), round2( new_y ), aPlayer, size, 10.0, size, size );
                planets.push_back(planet);
                break;
            }
            else
            {
                //printf( "x, y: %.2f,%.2f  ;; key: %s\n", new_x, new_y, unode->key );
                continue;
            }
        }
    }
}

/****f* Create/Add_Empty_Planets
 * NAME
 *   Add_Empty_Planets -- add some good size empty planets.
 * FUNCTION
 *   This adds a number of good (relatively big sized) planets
 *   around the core home planet of a race.
 *   The sum of the sizes of all these planets is about the
 *   same for each race.
 * SOURCE
 */
void Game::AddEmptyPlanets( int nplanets, double empty_dist, double x, double y, double low_range, double up_range )
{
    std::vector<double> planet_sizes;
    double tot_mass = 0.0;
    double cur_total_size = 0.0;

    //printf( "o Adding empty planets.\n" );

    for( int cur_planet_nr = 0; cur_planet_nr < nplanets; cur_planet_nr++ )
    {
        double rsize = frand( maxpop - 80 ) + 80.0;
        planet_sizes.push_back( rsize );
        cur_total_size += rsize;
    }

    // Adjust the Planet sizes in order to make sure that each players get about the same total amount
    for ( ;
         ( cur_total_size < nplanets * low_range ) ||
          ( cur_total_size > nplanets * up_range ); )
    {
        int pl_sel;
        float adj_factor;

        adj_factor = 7.5 + frand( 5 );
        pl_sel = frand3( nplanets );
        if ( cur_total_size > nplanets * up_range ) {
            ( planet_sizes[pl_sel] ) -= adj_factor;
            cur_total_size -= adj_factor;
        } else {
            ( planet_sizes[pl_sel] ) += adj_factor;
            cur_total_size += adj_factor;
        }

        if ( planet_sizes[pl_sel] < 20.0 ) {
            planet_sizes[pl_sel] += adj_factor;
            cur_total_size += adj_factor;
        }

        if ( planet_sizes[pl_sel] > 980.0 ) {
            planet_sizes[pl_sel] -= adj_factor;
            cur_total_size -= adj_factor;
        }

    }

    for( int cur_planet_nr = 0; cur_planet_nr < nplanets; cur_planet_nr++ )
    {
        double new_x, new_y;

        for( int attempt=0; attempt < maxTries; attempt++ )
        {
            double radius = 0.2 + frand( empty_dist - 0.2 );
            double angle = frand( 360.0 ) * ( 2 * 3.141592654 / 360.0 );
            new_x = round2( x + sin( angle ) * radius );
            new_y = round2( y + cos( angle ) * radius );
            if ( new_x < 0 || new_x >= galaxysize ) {
                continue;
            }
            if ( new_y < 0 || new_y >= galaxysize ) {
                continue;
            }

            auto key = std::make_pair<int,int>( (int)(new_x * 100), (int(new_y * 100)) );
            if( !unique.contains(key) )
            {
                unique.insert( key );
                double resources = round2( 0.3 + pow( 8.0, frand2(  ) ) );
                std::shared_ptr<Planet> planet = std::make_shared<Planet>( std::to_string(planets.size()+1), new_x, new_y,
                                                                          nullptr, planet_sizes[cur_planet_nr], resources, 0.0, 0.0, PR::CAP );
                planets.push_back(planet);
                tot_mass += ( planet->getSize() ) / ( 10.0 + 1.0 / planet->getResources() );
                //        printPlanetStats( p );
                break;
            }
            else
            {
                //printf( "x, y: %.2f,%.2f  ;; key: %s\n", new_x, new_y, unode->key );
                continue;
            }
        }
    }
    //printf( "  Total production mass: %.2f\n", tot_mass );
}

/****f* Create/Add_Stuff_Planets
 * NAME
 *   Add_Stuff_Planets -- add a number of stuff planets.
 * SYNOPSIS
 *  void Add_Stuff_Planets(game *, int, int *)
 *       Add_Stuff_Planets(aGame, stuff_planets, planet_name)
 * FUNCTION
 *   Stuff planets are small useless planets that are randomly
 *   scattered accross the galaxy to fill up the empty space
 *   between the empires.
 * INPUTS
 *   aGame         -- game to add the planets to.
 *   stuff_planets -- the number of stuff planets to be added.
 *   planet_name   -- the name (number) of the previous planet.
 * RESULT
 *   A number of planet are added to the game's planet list.
 *   planet_name is modified, will have the name (number) of
 *   the last planet that was added.
 * SOURCE
 */
void
Game::AddStuffPlanets( int stuff_planets )
{
    int cur_planet_nr;

    double new_x, new_y;

    for ( cur_planet_nr = 0; cur_planet_nr < stuff_planets; cur_planet_nr++ )
    {
        for( int attempt=0; attempt < maxTries; attempt++ )
        {
            new_x = round2( frand( galaxysize ) );
            new_y = round2( frand( galaxysize ) );
            if ( new_x < 0 || new_x >= galaxysize ) {
                continue;
            }
            if ( new_y < 0 || new_y >= galaxysize ) {
                continue;
            }
            auto key = std::make_pair<int,int>( (int)(new_x * 100), (int(new_y * 100)) );
            if( !unique.contains(key) )
            {
                unique.insert( key );
                double size = 2.0 + frand( 170.0 );
                double resources = round2( pow( 2.0, frand2(  ) ) );
                std::shared_ptr<Planet> planet = std::make_shared<Planet>( std::to_string(planets.size()+1), new_x, new_y,
                                                                          nullptr, size, resources, 0.0, 0.0, PR::CAP );
                break;
            }
            else
            {
                //printf( "x, y: %.2f,%.2f  ;; key: %s\n", new_x, new_y, unode->key );
                continue;
            }
        }
    }
}

/****f* Create/RandomizePlanetNumbers
 * NAME
 *   RandomizePlanetNumbers -- shuffle planet names.
 * FUNCTION
 *   Randomly shuffle the planet names.
 *   Generate a set of new random number/names each of which is in the range 0 to 10*number_of_planets.
 *   Create a vector from the set then randomly shuffle the vector.
 *   Then set each planet's name to a value from the vector.
 *
 *   The names are randomized to prevent players from guessing
 *   which planets are the good planets and bad
 *   planets around the races' core home planets.
 * NOTES
 *   I *THINK* this will be functionally equivalent to the c version, but
 *   only time and testing will tell.
 * SOURCE
 */
void Game::RandomizePlanetNumbers()
{
    int maxRandName = planets.size() * 10;

    std::set<int> newNameSet;
    while( newNameSet.size() < planets.size() )
        newNameSet.insert( frand3(maxRandName) );
    std::vector<int> newNames(newNameSet.begin(), newNameSet.end());
    std::random_device rd;
    std::mt19937 gen{rd()};
    std::ranges::shuffle(newNames, gen);

    auto nnIter = newNames.begin();
    for( auto &planet: planets )
        planet->setName( std::to_string(*nnIter++) );
}

void Game::preComputeGroupData()
{
    for( auto &player: players )
    {
        for( auto &group: player->getGroups() )
        {
            group->preCompute( std::shared_ptr<Game>(this) );
        }
    }
}

void Game::raceStatus()
{
    for( auto &player: players )
    {
        player->resetPlanetStats();
        for( auto &planet: planets )
        {
            if( planet->getOwner() == player )
                player->addPlanetStats( planet );
        }
    }
}


}
