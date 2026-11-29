#ifndef LOCAL_FILE_STORE_H
#define LOCAL_FILE_STORE_H

#include "store.h"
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
        
        // Serialize and deserialize PlayerProfile to allow readablility 
        static void serialize(std::ostream& file, const PlayerProfile& p) {
            file << "Player Name: " << std::quoted(p.name) << "\nWins: " << p.wins << "\nLosses: " << p.losses 
                << "\nShots Fired: " << p.shotsFired << "\nShots Hit: " << p.shotsHit << '\n';
        }
        static bool deserialize(std::istream& file, const std::string& tag, PlayerProfile& p) {
           if (tag != "Player") return false;

        return readLabel(file, "Name:") && (file >> std::quoted(p.name))
            && readLabel(file, "Wins:") && (file >> p.wins)
            && readLabel(file, "Losses:") && (file >> p.losses)
            && readLabel(file, "Shots") && readLabel(file, "Fired:")
            && (file >> p.shotsFired)
            && readLabel(file, "Shots") && readLabel(file, "Hit:")
            && (file >> p.shotsHit);
        }

        // Serialize and deserialize GameRecord for readability
        static void serialize(std::ostream& file, const GameRecord& g) {
            file << "Game ID: " << std::quoted(g.gameId) << ' '<< std::quoted(g.player) << ' ' << std::quoted(g.opponent) << ' '
             << g.config.boardWidth << ' ' << g.config.boardHeight << ' '<< static_cast<int>(g.outcome) << ' '
             << std::quoted(g.endReason) << '\n';

            for (int length : g.config.fleetLengths) {
                file << "Fleet sizes: " << length << '\n';
            }

            for (const ShipPlacement& ship : g.myFleet) {
                file << "Ship Locations: (Size, x, y, horizontal)" << ship.length << ' ' << ship.origin.x << ' '
                 << ship.origin.y << ' ' << ship.horizontal << '\n';
            }

            for (const ShotRecord& shot : g.shots) {
                file << "Shots made: (Turn, WhosTurn, target, outcome, ship sunk length)" << shot.turn << ' ' << shot.mine << ' '
                 << shot.target.x << ' ' << shot.target.y << ' '
                 << static_cast<int>(shot.outcome) << ' '
                 << shot.sunkLength << '\n';
            }
            file << "END\n";
        }
        static bool deserialize(std::istream& file, const std::string& tag, GameRecord& g) {
            if (tag != "Game") return false;
            if (!readLabel(file, "ID:")) return false;

            int gameResult;

            if (!(file >> std::quoted(g.gameId) >> std::quoted(g.player) >> std::quoted(g.opponent) >> g.config.boardWidth
            >> g.config.boardHeight >> gameResult >> std::quoted(g.endReason))) {
                return false;
                }
            if (gameResult < 0 || gameResult > 1) return false;
            
            g.outcome = static_cast<GameOutcome>(gameResult);
            std::string line;

            while (std::getline(file, line)) {
                std::istringstream lineStream(line);
                std::string label;
                if (!(lineStream >> label)) continue;

            if (label == "END"){
                return true;
            }
            else if (label == "Fleet") {
                int length;
            if (!readLabel(lineStream, "sizes:")) return false;
            if (!(lineStream >> length)) return false;
                g.config.fleetLengths.push_back(length);
                }
            
            else if (label == "Ship") {
                ShipPlacement ship{};

                if (!readLabel(lineStream, "Locations:")) return false;

                if (!(lineStream >> ship.length>> ship.origin.x>> ship.origin.y >> ship.horizontal)) {
                    return false;
                }
                g.myFleet.push_back(ship);
            }
            else if (label == "Shots"){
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
                g.shots.push_back(shot);
            }
            else {
                return false;
            }
        }
        return false;
    }
        Status writeAll(const std::vector<T>& records) const { // writes temp file 
            const std::string tempName = fileName + ".tmp";
            std::ofstream file(tempName);
            if (!file.is_open()) return Status::IoError;

            for (const T& record : records) {
                serialize(file, record);
            }   
            file.close();

            std::error_code ec;
            if (!file) {
                std::filesystem::remove(tempName, ec);
                return Status::IoError;
            }
            std::filesystem::rename(tempName, fileName, ec);
            if (ec) {
                std::filesystem::remove(tempName, ec);
                return Status::IoError;
            }
        return Status::Ok;
    }


    public: 
        explicit LocalStore(const std::string& name) : fileName(name) {}

        Status getAll(std::vector<T>& out) const override { // reads the whole file and returns records
            std::error_code ec;
            bool fileExists = std::filesystem::exists(fileName, ec);

            if (ec) return Status::IoError;
            if (!fileExists) {
                out.clear();
                return Status::Ok;
            }

            if (!std::filesystem::is_regular_file(fileName, ec) || ec) {
                return Status::IoError;
            }
            std::ifstream file(fileName);
            if (!file.is_open()) return Status::IoError;

            std::vector<T> records;
            std::string tag;
            while (file >> tag) {
                T record{};
                if (!deserialize(file, tag, record)) {
                    return file.bad() ? Status::IoError : Status::ProtocolError;
                }
            records.push_back(std::move(record));
        }
            if (file.bad() || !file.eof()) return Status::IoError;
            out = std::move(records);
            return Status::Ok;
        }

        Status get(const std::string& id, T& out) const override { // reads whole fiel and returns matching id if found
            std::vector<T> records;
            Status status = getAll(records);
            if (status != Status::Ok) return status;

            for (const T& record : records) {
                if (getId(record) == id) {
                    out = record;
                    return Status::Ok;
                }
            }
            return Status::NotFound;
        }
        
        Status put(const std::string& id, const T& record) override { // Reads file and updates/adds record with id
            if (getId(record) != id) return Status::InvalidArgument;

            std::vector<T> records;
            Status status = getAll(records);
            if (status != Status::Ok) return status;

            for (T& existing : records) {
                if (getId(existing) == id) {
                    existing = record;
                    return writeAll(records);
                }
            }
            records.push_back(record);
            return writeAll(records);
        }
        Status remove(const std::string& id) override { // removes record with id if found 
            std::vector<T> records;
            Status status = getAll(records);
            if (status != Status::Ok) return status;

            for (auto it = records.begin(); it != records.end(); ++it) {
                if (getId(*it) == id) {
                    records.erase(it);
                    return writeAll(records);
                }
            }
            return Status::NotFound;
        }
};

#endif