#include "GameOpt.h"

namespace GalaxyNG
{
GameOpt::GameOpt() :
    gameOptions(0),
    galactic_peace(0),
    initial_drive(1.0),
    initial_weapons(1.0),
    initial_shields(1.0),
    initial_cargo(1.0)
{

}

void GameOpt::validateTechLevels()
{
    initial_drive = std::max(1.0, initial_drive);
    initial_weapons = std::max(1.0, initial_weapons);
    initial_shields = std::max(1.0, initial_shields);
    initial_cargo = std::max(1.0, initial_cargo);
    // Maximums?
}

bool GameOpt::saveGame(std::ostream &os)
{
    auto write = [&os](auto val) { os << val << std::endl; };

    write( "@GameOptions" );
    write( gameOptions );
    write( galactic_peace );
    write( initial_drive );
    write( initial_weapons );
    write( initial_shields );
    write( initial_cargo );
    write( "@EGameOptions" );

    return true;
}

std::ostream& operator<<(std::ostream &os, const GalaxyNG::GameOpt &opt)
{
    // TODO: Output comments (see cmd_template.c)

    // long   gameOptions;
    // bool nonGBombing;
    // bool keepProduction;
    // bool createCircle;
    // bool noDrop;
    // bool saveCopy;
    // bool sphericalGalaxy;

    // int    galactic_peace;
    // double initial_drive;
    // double initial_weapons;
    // double initial_shields;
    // double initial_cargo;
    os << "InitialTechLevels" << opt.initial_drive << " " << opt.initial_weapons << " " << opt.initial_shields << " " << opt.initial_cargo << std::endl;
    if( !opt.nonGBombing )
        os << ";";
    os << "FullBombing" << std::endl;
    return os;
}
}
