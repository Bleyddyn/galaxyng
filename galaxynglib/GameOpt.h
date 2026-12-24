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

    //protected:
    long gameOptions;
    bool nonGBombing;
    bool keepProduction;
    bool createCircle;
    bool noDrop;
    bool saveCopy;
    bool sphericalGalaxy;

    int    galactic_peace;
    double initial_drive;
    double initial_weapons;
    double initial_shields;
    double initial_cargo;

    friend std::ostream& operator<<(std::ostream&, const GalaxyNG::GameOpt&);
};
}
#endif // GAMEOPT_H
