#include "smart.h"
#include "ships.h"
#include <vector>
#include <random>

bool smartPlace::turnHorizontal (){
   std::uniform_int_distribution<> rotate(0,1); // Generates a 1 or 0 to orient horizontally true or false
   return rotate(gen);
}

std::vector<ShipPlacement> smartPlace::place_fleet(const GameConfig& config){
    // Generates the x and y cords
    std::uniform_int_distribution<> cordX(0, config.boardWidth - 1);
    std::uniform_int_distribution<> cordY(0, config.boardHeight - 1);

    Ships ships(config);
    std::vector<ShipPlacement> smartResult;

    for (int i = 0; i < config.fleetLengths.size(); i++){
        while (true){ // same routine as random but with helpers in ship
            ShipPlacement p;
                p.length = config.fleetLengths[i]; // gets the lengths of all fleets
                p.origin.x = cordX(gen);
                p.origin.y = cordY(gen);
                p.horizontal = turnHorizontal();

                if (i == 0){ // assuming the biggest fleet is the first one in the fleetLengths
                    if (p.horizontal == true){
                        p.origin.y = turnHorizontal() ? 0 : config.boardHeight - 1;
                    }
                    else{
                        p.origin.x = turnHorizontal() ? 0 : config.boardWidth - 1;
                    }
                }
                // if we were able to place the ship using the helper function 
                // same function as random but with helpers 
                if (ships.place(p) == true){
                    smartResult.push_back(p);
                    break;
            }
        }
    }
    return smartResult;
}
