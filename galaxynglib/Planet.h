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
enum class ProductType
{
    // PR_CAP,
    // PR_MAT,
    // PR_SHIP,
    // PR_DRIVE,
    // PR_WEAPONS,
    // PR_SHIELDS,
    // PR_CARGO
    CAP,
    MAT,
    SHIP,
    DRIVE,
    WEAPONS,
    SHIELDS,
    CARGO
};
typedef ProductType PR;

/****d* GameElements/CargoTypes
 * NAME
 *   CargoTypes
 * SOURCE
 */
enum class CargoType
{
    // CG_CAP,
    // CG_MAT,
    // CG_COL,
    // CG_EMPTY,
    CAP,
    MAT,
    COL,
    EMPTY,
    MAXCARGO
};
typedef CargoType CG;

class Planet
{
public:
    Planet();
    Planet(const std::string &name, double x, double y, std::shared_ptr<Player> player,
           double size, double res=10.0, double pop=0.0, double ind=0.0, ProductType prod=PR::DRIVE);

    std::string getName() const { return name; }
    void setName( const std::string &newName ) { name = newName; } // Currently only used when randomizing planet names during game creation

    std::shared_ptr<Player> getOwner() const { return owner; }
    double getX() const { return x; }
    double getY() const { return y; }
    double getSize() const { return size; }
    double getResources() const { return resources; }
    ProductType getProducing() const { return producing; }

    double getCap() const { return cap; }
    double getMat() const { return mat; }
    double getCol() const { return col; }
    double getPop() const { return pop; }
    double getInd() const { return ind; }

    friend std::ostream& operator<<(std::ostream&, const GalaxyNG::Planet&);

    bool saveGame(std::ostream &os);
    bool saveRoutes(std::ostream &os);

protected:
    std::string name;
    std::shared_ptr<Player> owner;
    double          x, y;
    double          size;
    double          resources;
    double          pop;
    double          ind;
    ProductType     producing;
    std::shared_ptr<ShipType> producingshiptype;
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
