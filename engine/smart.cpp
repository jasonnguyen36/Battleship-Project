#include "random.h"
#include "ships.h"
#include <vector>
#include <random>

bool smartPlace::turnHorizontal (){
   std::uniform_int_distribution<> rotate(0,1); // Generates a 1 or 0 to orient horizontally true or false
   return rotate(gen);
}

std::vector<Coord> smartPlace::smartCord(const GameConfig& config){
    // Generates the x and y cords
    std::uniform_int_distribution<> cordX(0, config.boardWidth - 1);
    std::uniform_int_distribution<> cordY(0, config.boardHeight - 1);

    while(true){
        Ships ships(config); // helper function 
        std::vector<Coord> smartResult;

        for (int i = 0; i < config.fleetLengths.size(); i++){
            bool canPlace = false;
            
            while (canPlace == false){ // same routine as random but with helpers in ship
                ShipPlacement p;
                p.length = config.fleetLengths[i]; // gets the lengths of all fleets
                p.origin.x = cordX(gen);
                p.origin.y = cordY(gen);
                p.horizontal = turnHorizontal();

                if (i == 0){ // assuming the biggest fleet is the first one in the fleetLengths
                    if (p.horizontal == true){
                        p.origin.y = turnHorizontal() ? 1 : config.boardHeight - 1;
                    }
                    else{
                        p.origin.x = turnHorizontal() ? 1 : config.boardWidth - 1;
                    }
                }
                // if we were able to place the ship using the helper function 
                // same function as random but with helpers 
                if (ships.place(p) == true){ 
                    for (int k = 0; k < p.length; k++){
                        if (p.horizontal == true){
                            smartResult.push_back({ p.origin.x + k, p.origin.y});
                        }
                        else {
                            smartResult.push_back({ p.origin.x, p.origin.y + k});
                        }
                    }
                    canPlace = true; // breaks loop to get need ship size
                }
            }
        }
        if (ships.all_placed() == true){
            return smartResult;
        }
    }
}