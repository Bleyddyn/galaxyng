#ifndef PLANET_H
#define PLANET_H

#include <memory>
#include <string>
#include <list>
#include <vector>

namespace GalaxyNG
{

class Player;
class ShipType;

/****d* GameElements/ProductTypes
 * NAME
 *   ProductTypes -- things a planet can produce.
 * SOURCE
 */
typedef enum
{
    PR_CAP,
    PR_MAT,
    PR_SHIP,
    PR_DRIVE,
    PR_WEAPONS,
    PR_SHIELDS,
    PR_CARGO
} ProductType;

class Planet
{
public:
    Planet();
    Planet(const std::string &name, double x, double y, std::shared_ptr<Player> player,
           double size, double res=10.0, double pop=0.0, double ind=0.0, ProductType prod=PR_DRIVE);

    std::shared_ptr<Player> getOwner() const { return owner; }
    double getX() const { return x; }
    double getY() const { return y; }
    double getSize() const { return size; }
    double getResources() const { return resources; }
    int getProducing() const { return producing; }

    friend std::ostream& operator<<(std::ostream&, const GalaxyNG::Planet&);

protected:
    std::string name;
    std::shared_ptr<Player> owner; // TODO: smart pointer
    double          x, y;
    double          size;
    double          resources;
    double          pop;
    double          ind;
    ProductType     producing;
    std::list<std::shared_ptr<ShipType>> producingshiptype;
    double          cap;
    double          mat;
    double          col;
    double          inprogress;   /* Production spent in the last turns */
    double          spent;
    //struct planet  *routes[MAXCARGO];
    std::vector<std::shared_ptr<Planet>> routes;
    long            flags;

};

}
#endif // PLANET_H
