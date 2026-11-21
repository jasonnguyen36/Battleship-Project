#include "random.h"
#include "ships.h"
#include <vector>
#include <random>

bool RandomPlace::HorizontalShip (){
   std::uniform_int_distribution<> rotate(0,1); // Generates a 1 or 0 to orient horizontally true or false
   return rotate(gen);
}


std::vector<Coord> RandomPlace::cordPlace (const GameConfig& config){

    int size = config.boardWidth;

    std::vector<Coord> result;

    for (int i = 0; i < config.fleetLengths.size(); i++){ // Gets number of fleets

        int length = config.fleetLengths[i]; // gets fleet length from provided file 

        while (true){ // repeats until all ships are placed in valid spots
            bool makeHorizontal = HorizontalShip();
            int x,y;
            std::vector<Coord> newCords;
            bool overlap = false;

        // Makes coordinates with horizontal or not
        if (makeHorizontal == true){ 
            std::uniform_int_distribution<> cordX(1, size - length + 1);
            std::uniform_int_distribution<> cordY(1, size);
            x = cordX(gen);
            y = cordY(gen);

        }
        else {
            std::uniform_int_distribution<> cordX(1, size);
            std::uniform_int_distribution<> cordY(1, size - length + 1);
            x = cordX(gen);
            y = cordY(gen);
        }
        
        // Adds the length of the fleet to the coords
        for (int k = 0; k < length; k++){

                if (makeHorizontal == true){
                    newCords.push_back({x + k, y});
                }
                else{
                    newCords.push_back({x, y + k});
                }
        }
        // Checks for overlap
        bool is_clear(const Span& s) const;
        if (is_clear == false){
            break;
        }

        // If no overlap, adds all the cords to result vector aka the cords of our ships
        // if there was an overlap with any old ships we skip this step entirely and generate new cords
        if (is_clear == true){
            for (int i = 0; i < newCords.size(); i++){
                    result.push_back(newCords[i]);
                }
                break;    
            }
        }
    }
    return result;
}