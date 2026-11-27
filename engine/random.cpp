#include "random.h"
#include "ships.h"
#include <vector>
#include <random>

bool RandomPlace::turnHorizontal (){
   std::uniform_int_distribution<> rotate(0,1); // Generates a 1 or 0 to orient horizontally true or false
   return rotate(gen);
}


std::vector<ShipPlacement> RandomPlace::place_fleet(const GameConfig& config){
    // Generates the x and y cords
    std::uniform_int_distribution<> cordX(0, config.boardWidth - 1);
    std::uniform_int_distribution<> cordY(0, config.boardHeight - 1);

    Ships ships(config);
    std::vector<ShipPlacement> result;

    for (int i = 0; i < config.fleetLengths.size(); i++){ // Gets number of fleets
        while (true){ // repeats until all ships are placed in valid spots
            ShipPlacement p;

            p.length = config.fleetLengths[i];
            p.horizontal = turnHorizontal();

            p.origin.x = cordX(gen);
            p.origin.y = cordY(gen);

            if (ships.place(p) == true){
                result.push_back(p);
                break;
            }
        }
    }
    return result;
}