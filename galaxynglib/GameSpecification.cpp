#include "GameSpecification.h"

#include <cmath>
#include <string>
#include <sstream>
#include <iostream>
#include <cctype>    // std::tolower
#include <algorithm> // std::equal

// trim from left
inline std::string& ltrim(std::string& s, const char* t = " \t\n\r\f\v")
{
    s.erase(0, s.find_first_not_of(t));
    return s;
}

// trim from right
inline std::string& rtrim(std::string& s, const char* t = " \t\n\r\f\v")
{
    s.erase(s.find_last_not_of(t) + 1);
    return s;
}

// trim from left & right
inline std::string& trim(std::string& s, const char* t = " \t\n\r\f\v")
{
    return ltrim(rtrim(s, t), t);
}

bool ichar_equals(char a, char b)
{
    return std::tolower(static_cast<unsigned char>(a)) ==
           std::tolower(static_cast<unsigned char>(b));
}

bool iequals(const std::string& a, const std::string& b)
{
    return std::equal(a.begin(), a.end(), b.begin(), b.end(), ichar_equals);
}

std::string ReplaceAll(std::string &str, size_t start_pos, size_t end_pos, const std::string& from, const std::string& to)
{
    while((start_pos = str.find(from, start_pos)) != std::string::npos)
    {
        if( start_pos >= end_pos )
            break;

        str.replace(start_pos, from.length(), to);
        start_pos += to.length(); // Handles case where 'to' is a substring of 'from'
    }
    return str;
}


void testReplaceAll()
{
    std::cout << "Running testReplaceAll" << std::endl;
    std::string msg(" name \"Name with spaces\" ");
    std::string valid1("_name_\"Name_with_spaces\"_");
    auto res = ReplaceAll(msg, 0, msg.length(), " ", "_" );
    if( valid1 != res )
        std::cout << "Error testing ReplaceAll 1" << std::endl;

    msg = " name \"Name with spaces\" ";
    std::string valid2(" name_\"Name_with_spaces\" ");
    res = ReplaceAll(msg, 5, msg.length()-1, " ", "_" );
    if( valid2 != res )
    {
        std::cout << "Error testing ReplaceAll 2" << std::endl;
        std::cout << msg << std::endl;
        std::cout << valid2 << std::endl;
    }
}

std::vector<std::string> split( const std::string &str, const std::string &delims )
{
    std::vector<std::string> splits;
    std::string val(str);

    for( auto delim_index = val.find_first_of(delims); delim_index != std::string::npos; delim_index = val.find_first_of(delims) )
    {
        auto key = val.substr(0, delim_index);
        val = val.substr(delim_index+1, val.length()-delim_index);
        splits.push_back(key);
    }
    splits.push_back(val);
    return splits;
}

void testSplit()
{
    std::cout << "Running testSplit" << std::endl;
    std::vector<std::pair<std::string,size_t>> tests{{"OneWord",1},{"Two words",2},{"Three 1000 50",3},{"Four 100 25 10",4} /*,{"Should Fail",1}*/};
    for(std::pair<std::string,size_t> &test: tests)
    {
        auto vals = split(test.first, ", ");
        if( vals.size() != test.second )
        {
            std::cout << "Error in testSplit: " << test.first << " " << test.second << " != " << vals.size() << std::endl;
        }
        else
        {
            //std::for_each(vals.begin(),vals.end(), [](std::string &str) { std::cout << str << "|"; });
            //std::cout << std::endl;
        }
    }
}

namespace GalaxyNG
{
GameSpecification::GameSpecification() : GameSpecification("", 0)
{

}

GameSpecification::GameSpecification( const std::string &gname, int numPlayers ) :
    name(gname),
    galaxySize(200),
    minDist(25.0),
    radiusEmptyPlanets(30.0),
    radiusSecondaryPlanets(3.0),
    numberOfHomePlanets(2),
    coreSizes{1000.0, 400.0},
    numberOfEmptyPlanets(6),
    numberOfStuffPlanets(5),
    numberOfPlayers(numPlayers),
    teamGame(false)
{
    if( numPlayers > 0 )
    {
        /* ensure the galaxy size is a multiple of 10 */
        galaxySize = ( int ) ( 42.0 * ceil( std::sqrt( ( double ) numberOfPlayers ) ) );
        galaxySize /= 10;
        galaxySize *= 10;
    }
}

void GameSpecification::parseString(const std::string &spec_str)
{
    std::istringstream iss(spec_str);

    bool in_player = false;
    std::shared_ptr<NewPlayer> currentPlayer;
    int team = 0;

    for (std::string line; std::getline(iss, line); )
    {
        trim( line );
        auto comm = line.find_first_of(";");
        if( comm != std::string::npos )
        {
            line.erase(  ); // remove any comments
        }
        if( line.empty() )
            continue;

        // replace all spaces in between quotes with underscore _
        auto quote_start = line.find("\"");
        if( quote_start != std::string::npos )
        {
            // replace_with_range
            auto quote_end = line.find("\"", quote_start+1 );
            if( quote_end != std::string::npos )
            {
                ReplaceAll(line, quote_start, quote_end, " ", "_" );
            }
        }

        // ;start_player
        //     ;email race_1@their.address.tld
        //     ;homeworld 500 50 50
        //     ;homeworld 100 45 55
        //     ;homeworld 1000 55 45
        //     ;end_player

        if( iequals(line, "start_player") )
        {
            // start player mode
            in_player = true;
            currentPlayer = std::make_shared<NewPlayer>();
            players.push_front( currentPlayer );
            numberOfPlayers++;
            currentPlayer->name = "race_" + std::to_string(numberOfPlayers);
        }
        else if( iequals(line, "end_player") )
        {
            // end player mode
            // If the player doesn't have home planets defined, use the default sizes.
            if( currentPlayer->numberOfHomePlanets == 0 )
            {
                for( size_t i=0; i < coreSizes.size(); i++ )
                {
                    currentPlayer->coreSizes.push_back(coreSizes[i]);
                    currentPlayer->coreXOffset.push_back( 0 );
                    currentPlayer->coreYOffset.push_back( 0 );
                }
                currentPlayer->numberOfHomePlanets = currentPlayer->coreSizes.size();
            }
            in_player = false;
            currentPlayer = nullptr;
        }
        else
        {
            // auto delim_index = line.find_first_of(", ");
            // if( delim_index == std::string::npos )
            // {
            //     std::cerr << "Error parsing game spec file:" << std::endl;
            //     std::cerr << line << std::endl;
            //     return;
            // }
            // // split on space or comma
            // // TODO handle more than one value
            // auto key = line.substr(0, delim_index);
            // auto val = line.substr(delim_index+1, line.length()-delim_index);
            auto vals = split(line, ", ");
            if( in_player )
            {
                // ;start_player
                //     ;email race_1@their.address.tld
                //     ;homeworld 500 50 50
                //     ;homeworld 100 45 55
                //     ;homeworld 1000 55 45
                //     ;end_player
                if( vals.size() < 2 )
                {
                    std::cout << "Invalid entry in player: " << line << std::endl;
                    return;
                }
                if( team == 1 )
                    team = 2;
                //std::cout << "Player: " << key << ": " << val << std::endl;

                std::string &key(vals[0]);
                if( iequals("name", key) )
                    currentPlayer->name = vals[1]; // will override autogenerated value
                if( iequals("password", key) )
                    currentPlayer->pswd = vals[1];
                else if( iequals("email", key) )
                    currentPlayer->addr = vals[1];
                else if( iequals("homeworld", key) )
                {
                    currentPlayer->coreSizes.push_back( stod(vals[1]) );
                    if( vals.size() > 2 )
                    {
                        currentPlayer->coreXOffset.push_back( stod(vals[2]) );
                        currentPlayer->coreYOffset.push_back( stod(vals[3]) );
                    }
                    else
                    {
                        currentPlayer->coreXOffset.push_back( 0 );
                        currentPlayer->coreYOffset.push_back( 0 );
                    }
                    currentPlayer->numberOfHomePlanets++;
                }
                else
                {
                    std::cout << "Invalid key in player: " << line << std::endl;
                    return;
                }
            }
            else
            {
                if( vals.size() >= 2 )
                {
                    std::string &key(vals[0]);
                    if( iequals("name", key) )
                        name = trim(vals[1], "\"");
                    else if( iequals("size", key) )
                        galaxySize = std::stod(vals[1]);
                    else if( iequals("race_spacing", key) )
                        minDist = std::stod(vals[1]);
                    else if( iequals("empty_planets", key) )
                        numberOfEmptyPlanets = std::stoi(vals[1]);
                    else if( iequals("stuff_planets", key) )
                        numberOfStuffPlanets = std::stoi(vals[1]);
                    else if( iequals("rows", key) )
                        numberOfRows = std::stoi(vals[1]);
                    else if( iequals("columns", key) )
                        numberOfColumns = std::stoi(vals[1]);
                    else if( iequals("team", key) )
                        team = std::stoi(vals[1]);
                    else if( iequals("empty_radius", key) )
                        radiusEmptyPlanets = stod(vals[1]);
                    else if( iequals("secondary_radius", key) )
                        radiusSecondaryPlanets = stod(vals[1]);
                    else if( iequals("teamgame", key) )
                        teamGame = true;
                    else if( iequals("fullbombing", key) )
                        gameOptions.nonGBombing = true;
                    else if( iequals("keepproduction", key) )
                        gameOptions.keepProduction = true;
                    else if( iequals("createcircle", key) )
                        gameOptions.createCircle = true;
                    else if( iequals("dontdropdead", key) )
                        gameOptions.noDrop = true;
                    else if( iequals("savereportcopy", key) )
                        gameOptions.saveCopy = true;
                    else if( iequals("sphericalgalaxy", key) )
                        gameOptions.sphericalGalaxy = true;
                    else if( iequals("core_sizes", key) )
                    {
                        coreSizes.clear();
                        for_each( vals.begin()+1, vals.end(), [this](std::string &sz) { coreSizes.push_back( stod(sz) );} );
                    }
                    else if( iequals("initialtechlevels", key) )
                    {
                        if( vals.size() != 5 )
                            std::cerr << "Invalid values for InitialTechLevels: " << line << std::endl;
                        else
                        {
                            gameOptions.initial_drive = std::stod(vals[1]);
                            gameOptions.initial_weapons = std::stod(vals[2]);
                            gameOptions.initial_shields = std::stod(vals[3]);
                            gameOptions.initial_cargo = std::stod(vals[4]);
                            gameOptions.validateTechLevels();
                        }
                    }
                    else
                    {
                        std::cerr << "Unknown key in Game Specifications: " << vals[0] << std::endl;
                    }

                    /*
    int             numberOfHomePlanets;
    std::vector<double> coreSizes;    // Default size of each core home planet
    int             numberOfPlayers;
*/
                    //std::cout << vals[0] << ": " << vals[1] << std::endl;
                }
            }
        }
    }
}

std::ostream& operator<<(std::ostream &os, const GalaxyNG::GameSpecification &spec)
{
    os << "name " << spec.name << std::endl;
    os << "size " << spec.galaxySize << std::endl;
    os << ";number_of_players " << spec.numberOfPlayers << std::endl;
    if( !spec.coreSizes.empty() )
    {
        std::cout << "core_sizes";
        for_each( spec.coreSizes.begin(), spec.coreSizes.end(), [](double sz) { std::cout << " " << sz;} );
        std::cout << std::endl;
    }
    // TODO finish filling this out
    os << "empty_planets " << spec.numberOfEmptyPlanets << std::endl;
    os << "empty_radius " << spec.radiusEmptyPlanets << std::endl;
    os << spec.gameOptions;
    os << std::endl;
    for_each( spec.players.begin(), spec.players.end(), [](std::shared_ptr<NewPlayer> np) { std::cout << *np;} );
    return os;
}

std::ostream& operator<<(std::ostream &os, const GalaxyNG::NewPlayer &player)
{
    // ;start_player
    //     ;email race_1@their.address.tld
    //     ;homeworld 500 50 50
    //     ;homeworld 100 45 55
    //     ;homeworld 1000 55 45
    //     ;end_player

    os << "start_player" << std::endl;
    os << "email " << player.addr << std::endl;
    for( size_t i = 0; i < player.coreSizes.size(); i++ )
        std::cout << "homeworld " << player.coreSizes[i] << " " << player.coreXOffset[i] << " " << player.coreYOffset[i] << std::endl;
    os << "end_player" << std::endl;
    return os;
}
}

/* Sample game specification file
name Test1

; The following size is only approximately right.
; You probably want to experiment with different sizes to get
; a galaxy that looks right. It should not be too crowded nor
; too sparse. The size should be a multiple of ten.

size 120

; The engine will make sure that distance between the
; primary homeworlds is at least 30 light years.

race_spacing 30

; The sizes of the homeworlds for each race.
; The following would give each race 3 homeworlds of sizes
; 1000 250 350. The first one is the primary homeworld.
; You have to define these before any of the player definitions.

core_sizes 1000 250 350

; Within a radius [2,r] from the primary homeworld the engine
; allocates a number of empty planets, size 200 - 1,000 for the
; race to colonize. The following two parameters define how
; many there are per race and within what radius. A number
; between 4 and 10 and a radius of  race_spacing/2.0 is a
; good guess.

empty_planets 6
empty_radius 15

; It is possible to add a number of 'stuff' planets. These are
; useless planets, all of size 200 or less, that are use to
; fill up the empty space between the home worlds. They make it
; possible for a players to approach (attack) other players by
; different routes. The following parameter specifies how many
; there are per race.

stuff_planets 8

; Initial tech levels:
; In order : Drive Weapons Shields Cargo. They can't be lower
; than 1. In the case below, drive will be forced to 1 by the
; server. Uncomment the next line if you want this option.

;InitialTechLevels 0.42 1 3.21 1.24

; Full bombing:
; Bombed planets are completely bombed and all population,
; industry, capital, colonists, and materials are gone.
; Normally the population and industry is reduced to 25% of
; its original value. Uncomment the next line if you want
; this option.

;FullBombing

; Pax Galactica:
; You can enforce global peace just by putting in the number
; of turns you want to disallow players to declare war
; on each other. For example, Peace 20 means players cannot
; declare war until turn 21. (Note that players can load cargo
; at other players planets. If you do not wish to allow this
; you must make it a house rule. It cannot be prevented by the
; GalaxyNG server program.) Uncomment the next line if you
; want this option.

;Peace 20

; Keep Production:
; If keepproduction is set, the production points spent
; on the previous product are preserved, otherwise all points
; are lost. Uncomment the next line if you want this option.

;KeepProduction

; Don't kill off players:
; Don't remove idle races from a game. Normally if players do
; not send in orders for a couple of turns their race self
; destructs. Uncomment the next line if you want this option.

;DontDropDead

; Make the galaxy a sphere:
; The galaxy can be (roughly) mapped on a sphere
; This way, the gap between x (or y) coordinates of two
; planets is computed with border lines crossing and
; reappearing on the other side. Uncomment the next line
; if you want this option.

;sphericalgalaxy

; Here is the list of players.  You must set the email
; address of each player that enrolled in your game.

; You can also set the size of the homeworlds for each player.
; For instance the following player will get one homeworld
; of size 1600.0

;start_player
;email race_1@their.address.tld
;homeworld 1600
;end_player

; You can also set the coordinates of each homeworld. The
; following player gets 3 home planets of sizes 500.0, 100.0,
; and 1000.0 grouped around coordinate 50,50.

;start_player
;email race_1@their.address.tld
;homeworld 500 50 50
;homeworld 100 45 55
;homeworld 1000 55 45
;end_player

; Note that the server assumes that the first homeworld listed
; is the main world for determining development planet radius
; and distance between races.

start_player
email race_1@their.address.tld
homeworld 1600
end_player

start_player
email race_2@their.address.tld
homeworld 1000 55 45
end_player

start_player
email race_3@their.address.tld
end_player

start_player
email race_4@their.address.tld
end_player

start_player
email race_5@their.address.tld
end_player
*/
