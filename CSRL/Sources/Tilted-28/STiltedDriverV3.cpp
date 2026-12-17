/*
Main Driver Code for Tilted Shatranj Engine

TheTilted096, 5-25-2024

UCI interfacing and refitting to OOP design. 
*/

#include "STiltedEngine.h"

int main(){
    srand(time(0));

    Engine engine;

    std::string versionID = "Tilted 28";
    std::string command, param;

    std::cout << "0000000000    0000000000    00            0000000000    0000000000    000000  \n";
    std::cout << "    00            00        00                00        00            00    00\n";
    std::cout << "    00            00        00                00        00            00      00\n";
    std::cout << "    00            00        00                00        0000000000    00      00\n";
    std::cout << "    00            00        00                00        00            00      00\n";
    std::cout << "    00            00        00                00        00            00    00\n";
    std::cout << "    00        0000000000    0000000000        00        0000000000    000000  \n\n";
        
    std::cout << versionID << " by TheTilted096\n";

    while (std::getline(std::cin, command)){
        if (!command.empty() && command.back() == '\r'){
            command.pop_back();
        }
        if (command == "quit"){
            return 0;
        }
        if (command == "stop" || command.rfind("setoption", 0) == 0){
            continue;
        }
        if (command == "uci"){
            std::cout << "id name " << versionID << "\nid author TheTilted096\n";
            std::cout << "option name UCI_Variant type combo default shatranj var shatranj\nuciok" << std::endl;
        }
        if (command == "isready"){
            std::cout << "readyok" << std::endl;
        }
        if (command == "ucinewgame"){
            engine.newGame();
        }
        if (command == "position startpos" || command.rfind("position startpos ", 0) == 0){
            engine.setStartPos();
            engine.beginZobristHash();
            std::stringstream extraMoves(command.substr(17));
            if ((extraMoves >> param) && param == "moves"){
                while (extraMoves >> param){
                    engine.sendMove(param);
                }
            }
        }
        if (command.rfind("position fen ", 0) == 0){
            engine.readFen(command.substr(13));
        }
        if (command == "go" || command.rfind("go ", 0) == 0){
            std::stringstream goStream(command.length() > 3 ? command.substr(3) : "");
            std::string ourTime = engine.getSide() ? "wtime" : "btime";
            std::string ourInc = engine.getSide() ? "winc" : "binc";

            uint32_t tTime = 0xFFFFFFFFU;
            int tDepth = 63;
            uint64_t maxNodes = 0x3FFFFFFFULL;
            bool hasTime = false, hasMoveTime = false;
            long long timeMs = 0, incMs = 0, moveTimeMs = 0;

            while (goStream >> param){
                if (param == ourTime && (goStream >> param)){
                    try { timeMs = std::stoll(param); hasTime = true; } catch (...) {}
                } else if (param == ourInc && (goStream >> param)){
                    try { incMs = std::stoll(param); } catch (...) {}
                } else if (param == "movetime" && (goStream >> param)){
                    try { moveTimeMs = std::stoll(param); hasMoveTime = true; } catch (...) {}
                } else if (param == "depth" && (goStream >> param)){
                    try {
                        long long d = std::stoll(param);
                        if (d < 1) d = 1;
                        if (d > 63) d = 63;
                        tDepth = static_cast<int>(d);
                    } catch (...) {}
                } else if (param == "nodes" && (goStream >> param)){
                    try { maxNodes = std::stoull(param); } catch (...) {}
                }
            }
            if (hasMoveTime){
                long long calc = moveTimeMs;
                if (calc < 1) calc = 1;
                if (calc > 0x7FFFFFFFLL) calc = 0x7FFFFFFFLL;
                tTime = static_cast<uint32_t>(calc);
            } else if (hasTime){
                long long calc = timeMs / 40 + incMs / 2;
                if (calc < 1) calc = 1;
                if (calc > 0x7FFFFFFFLL) calc = 0x7FFFFFFFLL;
                tTime = static_cast<uint32_t>(calc);
            }

            engine.search(tTime, tDepth, maxNodes, true);
        }
        if (command.substr(0, 6) == "perft "){
            auto start = std::chrono::steady_clock::now();
            std::cout << '\n' << engine.perft((int) command[6] - 48, 0) << '\n';
            auto end = std::chrono::steady_clock::now();

            std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << "ms\n";
        }
    
        if (command == "showTTZobrist"){
            engine.showZobrist();
        }
        if (command == "printpieces"){
            engine.printAllBitboards();
        }
        if (command == "testfeature"){
            engine.beginAttacks(true);
            engine.beginAttacks(false);

            for (int i = 0; i < 2; i++){
                for (int j = 0; j < 5; j++){
                    engine.printAsBitboard(engine.atktbl[i][j]);
                }
            }

        }
        
    }

    return 0;
}