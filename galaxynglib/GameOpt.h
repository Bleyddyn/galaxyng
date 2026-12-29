#ifndef GAMEOPT_H
#define GAMEOPT_H

#include <iostream>

namespace GalaxyNG
{
class GameOpt
{
public:
    GameOpt();
    void validateTechLevels();
    bool saveGame(std::ostream &os);

    //protected:
    long gameOptions;
    // TODO separate the game options into individual booleans
    bool nonGBombing;
    bool keepProduction;
    bool createCircle;
    bool noDrop;
    bool saveCopy;
    bool sphericalGalaxy;

    bool galactic_peace;
    double initial_drive;
    double initial_weapons;
    double initial_shields;
    double initial_cargo;

    friend std::ostream& operator<<(std::ostream&, const GalaxyNG::GameOpt&);
};
}
#endif // GAMEOPT_H
