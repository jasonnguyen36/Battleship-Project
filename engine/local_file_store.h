#ifndef LOCAL_FILE_STORE_H
#define LOCAL_FILE_STORE_H

#include "store.h"
#include <map>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
#include <iomanip>
#include <utility>
#include <sstream>
#include <system_error>


template <typename T>
class LocalStore : public Store<T> {
    private: 
        std::string fileName;
        using RecordMap = std::map<std::string, T>;

        static const std::string& getId(const GameRecord& record) {
            return record.gameId;
        }
        static const std::string& getId(const PlayerProfile& record) {
            return record.name;
        }
        
        static bool readLabel(std::istream& file, const std::string& expected) {
            std::string word;
            return (file >> word) && word == expected;
        }

        // Read the whole file, returning a map of the id to each record
        Status readAll(RecordMap& records) const {
            std::error_code error;
            bool fileExists = std::filesystem::exists(fileName, error);

            if (error) return Status::IoError;

            records.clear(); // clear map to prevent duplication of records
            if (!fileExists) return Status::Ok;
            if (!std::filesystem::is_regular_file(fileName, error) || error) {
                return Status::IoError;
            }

            std::ifstream file(fileName);
            if (!file.is_open()) return Status::IoError;

            std::string recordTag;
            while (file >> recordTag) { // reads record tag
                T record{};
                if (!deserialize(file, recordTag, record)) { // deserializes to allow reading
                    return file.bad() ? Status::IoError : Status::ProtocolError;
                }
                records.insert_or_assign(getId(record), std::move(record)); // inserts the record into the map 
        }

    if (file.bad() || !file.eof()) return Status::IoError;

    return Status::Ok;
}
        
        // Serialize and deserialize PlayerProfile to allow readablility 
        // Serialize allows us to write into the file
        // Deserialize allows c++ to read the file and convert it into the desired struct

        static void serialize(std::ostream& file, const PlayerProfile& player) {
            file << "Player Name: " << std::quoted(player.name) << "\nWins: " << player.wins << "\nLosses: " << player.losses 
                << "\nShots Fired: " << player.shotsFired << "\nShots Hit: " << player.shotsHit << '\n';
        }
        static bool deserialize(std::istream& file, const std::string& recordTag, PlayerProfile& player) {
           if (recordTag != "Player") return false;

        return readLabel(file, "Name:") && (file >> std::quoted(player.name))
            && readLabel(file, "Wins:") && (file >> player.wins)
            && readLabel(file, "Losses:") && (file >> player.losses)
            && readLabel(file, "Shots") && readLabel(file, "Fired:")
            && (file >> player.shotsFired)
            && readLabel(file, "Shots") && readLabel(file, "Hit:")
            && (file >> player.shotsHit);
        }

        // Serialize and deserialize GameRecord 
        static void serialize(std::ostream& file, const GameRecord& game) {
            file << "Game ID: " << std::quoted(game.gameId) << ' '<< std::quoted(game.player) << ' ' << std::quoted(game.opponent) << ' '
             << game.config.boardWidth << ' ' << game.config.boardHeight << ' '<< static_cast<int>(game.outcome) << ' '
             << std::quoted(game.endReason) << '\n';

            file << "Fleet sizes:";
            for (int length : game.config.fleetLengths) {
                file << ' ' << length;
            }
            file << '\n';

            for (const ShipPlacement& ship : game.myFleet) {
                file << "Ship Locations: " << ship.length << ' ' << ship.origin.x << ' '
                 << ship.origin.y << ' ' << ship.horizontal << '\n';
            }
  
            for (const ShotRecord& shot : game.shots) {
                file << "Shots made: " << shot.turn << ' ' << shot.mine << ' '
                 << shot.target.x << ' ' << shot.target.y << ' '
                 << static_cast<int>(shot.outcome) << ' '
                 << shot.sunkLength << '\n';
            }
            file << "END\n";
        }
        static bool deserialize(std::istream& file, const std::string& recordTag, GameRecord& game) { // Long process for game record cuz of its multiple components
            if (recordTag != "Game") return false;
            if (!readLabel(file, "ID:")) return false;

            int gameResult;

            if (!(file >> std::quoted(game.gameId) >> std::quoted(game.player) >> std::quoted(game.opponent) 
            >> game.config.boardWidth >> game.config.boardHeight >> gameResult >> std::quoted(game.endReason))) {
                return false;
                }
            if (gameResult < 0 || gameResult > 1) return false;
            
            game.outcome = static_cast<GameOutcome>(gameResult);
            std::string line;

            while (std::getline(file, line)) { 
                std::istringstream lineStream(line);
                std::string label;
                if (!(lineStream >> label)) continue; 

            if (label == "END"){ // checks if we reached the end of the record
                return true;
            }
            else if (label == "Fleet") { // when we reach fleet sizes, it reads sizes and adds it into fleetLengths vector
                if (!readLabel(lineStream, "sizes:")) return false;
                
                int length;
                while (lineStream >> std::ws && !lineStream.eof()) {
                    if (!(lineStream >> length)) return false;
                    game.config.fleetLengths.push_back(length);
                }
                if (lineStream.bad()) return false;
            }
            
            else if (label == "Ship") { // when we reach ship locations, reads ship placement and adds it into myFleet vector
                ShipPlacement ship{};

                if (!readLabel(lineStream, "Locations:")) return false;

                if (!(lineStream >> ship.length>> ship.origin.x>> ship.origin.y >> ship.horizontal)) {
                    return false;
                }
                game.myFleet.push_back(ship);
            }
            else if (label == "Shots"){ // reaches shots made it reads shot record and adds it into shots vector
                ShotRecord shot{};
                if (!readLabel(lineStream, "made:")) return false;

                if (!(lineStream >> shot.turn >> shot.mine >> shot.target.x >> shot.target.y)) {
                    return false;
                }
                int ShotResult;
                if (!(lineStream >> ShotResult)) return false;
                if (ShotResult < 0 || ShotResult > 2) return false;
                shot.outcome = static_cast<ShotOutcome>(ShotResult);

                if (!(lineStream >> shot.sunkLength)) return false;
                game.shots.push_back(shot);
            }
            else {
                return false;
            }
        }
        return false;
    }
        // Writes the record into a temp file 
        // if something goes wrong it prevents losing previous data by not overwriting the original file
        Status writeAll(const RecordMap& records) const { 
            const std::string tempFileName = fileName + ".tmp";
            std::ofstream file(tempFileName);
            if (!file.is_open()) return Status::IoError;
            
            for (const auto& entry : records) {
                serialize(file, entry.second);
            }   
            file.close();

            std::error_code error;
            if (!file) {
                std::filesystem::remove(tempFileName, error);
                return Status::IoError;
            }
            std::filesystem::rename(tempFileName, fileName, error);
            if (error) {
                std::filesystem::remove(tempFileName, error);
                return Status::IoError;
            }
        return Status::Ok;
    }


    public: 
        explicit LocalStore(const std::string& name) : fileName(name) {}

        // Reads the whole file and returns all records
        Status getAll(std::vector<T>& out) const override { 
            RecordMap records;
            Status status = readAll(records);
            
            if (status != Status::Ok) return status;
            out.clear();
            out.reserve(records.size());

            for (auto& entry : records) {
                out.push_back(std::move(entry.second));
            }
            return Status::Ok;
        }

        // reads whole file and returns matching id if found
        Status get(const std::string& id, T& out) const override { 
            RecordMap records;
            Status status = readAll(records);
            if (status != Status::Ok) return status;

            auto recordIt = records.find(id);
            if (recordIt == records.end()) {
                return Status::NotFound;
            }
            out = std::move(recordIt->second);
            return Status::Ok;
        }
        
        // Reads file and updates/adds record with id
        Status put(const std::string& id, const T& record) override { 
            if (getId(record) != id) return Status::InvalidArgument;
            
            RecordMap records;
            Status status = readAll(records);

            if (status != Status::Ok) return status;

            records.insert_or_assign(id, record);
            return writeAll(records);
        }

        // removes record with id if found
        Status remove(const std::string& id) override { 
            RecordMap records;
            Status status = readAll(records);
            if (status != Status::Ok) return status;

            if (records.erase(id) == 0) {
                return Status::NotFound;
            }
            return writeAll(records);
        }
};

#endif
