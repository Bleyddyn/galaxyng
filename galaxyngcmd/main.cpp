#include <iostream>
#include <fstream>
#include <filesystem>

// #include <boost/program_options/options_description.hpp>
// #include <boost/program_options/variables_map.hpp>
// #include <boost/program_options/option.hpp>
#include <boost/program_options.hpp>

using namespace std;
namespace po = boost::program_options;

#include "GameSpecification.h"
#include "Game.h"
#include "Planet.h"
#include "Player.h"

/*
Usage: galaxyng <command> <parameters> <options>

                Commands Available:
                                     General Commands
                                     -template   <game name> <number of players>
                                     -create     <specifcation file>
                                     -mail0      <game name>
                                     -check
                                     -run        <game name> <file with all orders> [turn]
                                     -score      <game name> [turn]
                                     -toall      <game name>
                                     -report
                                     -relay
                                     -hall       <game name>
                                     -lastorders <game name> [turn]
                                     -players    <game name> [turn]
                                     -due        <game name>
                                     -immediate  <game name>
                                     -teaminfo   <game name> <turn> <team number>
                                         Debug commands
                                     -dummyrun   <game name> <file with all orders> [turn]
                                     -dummymail0 <game name>
                                     -dummycheck <game name> <file with all orders> [turn]
                                     -test       <game name>
                                         Experimental Commands
                                     -teaminfo   <game name> <turn> <team number>
                                     -graph      <game name> [turn]
                                     -map        <game name> [turn]
                                     -influence  <game name> <type> [turn]
                                     (<type> is all, industry, attack, defend, location, public)
                                     -gnuplot    <game name> [turn]
*/
po::variables_map handleArguments( int argc, char **argv )
{
    po::options_description global("GalaxyNG Game Server");
    global.add_options()
        ("help,h", "Show help and exit")
        ("debug", "Turn on debug output")
        ("command", po::value<std::string>(), "command to execute")
        ("subargs", po::value<std::vector<std::string> >(), "Arguments for command");

    po::positional_options_description pos;
    pos.add("command", 1).
        add("subargs", -1);

    po::variables_map vm;

    po::parsed_options parsed = po::command_line_parser(argc, argv).
                                options(global).
                                positional(pos).
                                allow_unregistered().
                                run();
    po::store(parsed, vm);
    po::notify(vm);

    if( vm.count("help") )
    {
        std::cout << global << std::endl;
        return vm;
    }
    if( !vm.count("command") )
    {
        std::cout << "No command was given" << std::endl;
        std::cout << global << std::endl;
        return vm;
    }

    std::string cmd = vm["command"].as<std::string>();
    if( cmd == "template" )
    {
        po::options_description cmd_desc("template options");
        cmd_desc.add_options()
            ("name", po::value<std::string>(), "Game name")
            ("playerCount", po::value<int>(), "Number of Players");
        po::positional_options_description pos;
        pos.add("name", 1).
            add("playerCount", 1);

        // Collect all the unrecognized options from the first pass. This will include the
        // (positional) command name, so we need to erase that.
        std::vector<std::string> opts = po::collect_unrecognized(parsed.options, po::include_positional);
        opts.erase(opts.begin());

        // Parse again...
        po::store(po::command_line_parser(opts).options(cmd_desc).positional(pos).run(), vm);
        po::notify(vm);
        if( !vm.count("name") || !vm.count("playerCount") )
        {
            std::cout << "Missing options for template command" << std::endl;
            std::cout << cmd_desc << std::endl;
            vm.erase("command");
            return vm;
        }
    }
    else if( cmd == "create" )
    {
        po::options_description cmd_desc("create options");
        cmd_desc.add_options()
            ("path", po::value<std::string>(), "Path to specification file");
        po::positional_options_description pos;
        pos.add("path", 1);

        std::vector<std::string> opts = po::collect_unrecognized(parsed.options, po::include_positional);
        opts.erase(opts.begin());

        po::store(po::command_line_parser(opts).options(cmd_desc).positional(pos).run(), vm);
        po::notify(vm);
        if( !vm.count("path") )
        {
            std::cout << "Missing options for create command" << std::endl;
            std::cout << cmd_desc << std::endl;
            vm.erase("command");
            return vm;
        }
    }
    else if( cmd == "test" )
    {
        return vm;
    }
    else
    {
        std::cout << "Unknown command: " << vm["command"].as<std::string>() << std::endl;
        std::cout << global << std::endl;
    }
    return vm;
}

void report( GalaxyNG::Game &game )
{
    for( auto &player: game.getPlayers() )
    {
        std::cout << *player;
    }
    std::cout << std::endl;
    for( auto &planet: game.getPlanets() )
    {
        std::cout << *planet;
    }
}

int main( int argc, char *argv[] )
{
    auto vm = handleArguments( argc, argv );
    if( vm.count("help") )
        return 0;
    if( !vm.count("command") )
        return 1;

    const auto command = vm["command"].as<std::string>();
    if( command == "test" )
    {
        testReplaceAll();
        testSplit();
        return 0;
    }
    else if( command == "template" )
    {
        GalaxyNG::GameSpecification gameSpec( vm["name"].as<std::string>(), vm["playerCount"].as<int>() );
        std::cout << gameSpec;
        // TODO: write to file
    }
    else if( command == "create" )
    {
        std::filesystem::path config_path("/data/home/bleyddyn/Dev/ExternalProjects/galaxyng/Source/Test Game.glx");
        std::ifstream ifs(config_path);
        const auto fsize = std::filesystem::file_size(config_path);
        std::string config_str(fsize, '\0');
        ifs.read(config_str.data(), fsize);

        GalaxyNG::GameSpecification gameSpec;
        gameSpec.parseString(config_str);
        //std::cout << gameSpec << std::endl;

        if( !GalaxyNG::Game::createGameDirectories( gameSpec.getName() ) )
        {
            std::cout << "Game directories already exist for game " << gameSpec.getName() << std::endl;
            return -1;
        }

        GalaxyNG::Game game( gameSpec.getName(), gameSpec.getGameOptions() );
        if( game.createGame( gameSpec ) )
        {
            // struct fielddef fields;

            // fields.destination = stdout;
            // loadNGConfig( aGame ); // This is only for PBEM
            game.checkIntegrity();
            game.saveGame( std::cout );
            // reportMap( aGame, aGame->players, &fields );
            // printf( "Number of planets: %d\n",
            //        numberOfElements( aGame->planets ) );

            //report(game);
        }
        else
        {
            std::cout << "Couldn't create the game" << std::endl;
        }
    }

    return 0;
}
