/*
Driver Code (V2) for the Tilted Shatranj Engine
Revised for optimization and compatibility with
STiltedMoveGenV3 and STiltedSearchEvalV2
4-24-2024
TheTilted096
*/

#include "STiltedSearchEvalV2.cpp"

int main(){
    initializeTables();
    setStartPos();
    beginZobristHash();

    std::string engineID = "Tilted 25";
    std::string command, param;

    uint64_t oPos[14]; //original pieces
    bool oMove;  //original move

    std::cout << "0000000000    0000000000    00            0000000000    0000000000    000000  \n";
    std::cout << "    00            00        00                00        00            00    00\n";
    std::cout << "    00            00        00                00        00            00      00\n";
    std::cout << "    00            00        00                00        0000000000    00      00\n";
    std::cout << "    00            00        00                00        00            00      00\n";
    std::cout << "    00            00        00                00        00            00    00\n";
    std::cout << "    00        0000000000    0000000000        00        0000000000    000000  \n\n";
        
    //printf("\u2588  00000  0      00000  00000  0000 \n");

    std::cout << engineID << " by TheTilted096\n";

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
            std::cout << "id name " << engineID << "\nid author TheTilted096\n";
            std::cout << "option name UCI_Variant type combo default shatranj var shatranj\nuciok" << std::endl;
        }
        if (command == "isready"){
            std::cout << "readyok" << std::endl;
        }
        if (command == "ucinewgame"){
            setStartPos();
            thm = 0;
            beginZobristHash();
            for (int i = 0; i < 0xFFFFF; i++){
                if (ttable[i].enType != -1){
                    ttable[i] = TTentry();
                }
            }
        }
        if (command == "position startpos" || command.rfind("position startpos ", 0) == 0){
            setStartPos();
            thm = 0;
            beginZobristHash();

            std::stringstream extraMoves(command.substr(17));
            if ((extraMoves >> param) && param == "moves"){
                while (extraMoves >> param){
                    sendMove(param);
                }
            }
        }
        if (command.rfind("position fen ", 0) == 0){
            readFen(command.substr(13));
        }

        if (command == "go" || command.rfind("go ", 0) == 0){
            for (int i = 0; i < 14; i++){
                oPos[i] = pieces[i];
            }
            oMove = toMove;
            int othm = thm;
            int oPhase = inGamePhase;

            std::stringstream goStream(command.length() > 3 ? command.substr(3) : "");
            std::string ourTime = toMove ? "wtime" : "btime";
            std::string ourInc = toMove ? "winc" : "binc";

            uint32_t tTime = 0xFFFFFFFFU;
            int tDepth = 63;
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
                    try { mnodes = std::stoull(param); } catch (...) {}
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

            nodes = 0;

            iterativeDeepening(tTime, tDepth);

            for (int i = 0; i < 14; i++){
                pieces[i] = oPos[i];
            }
            thm = othm;
            toMove = oMove;
            inGamePhase = oPhase;

            nodes = 0;
            mnodes = 0x3FFFFFFF;


        }

        //debug functions
        if (command.substr(0, 6) == "perft "){
            oMove = toMove;
            auto start = std::chrono::steady_clock::now();
            std::cout << '\n' << perft((int) command[6] - 48, 0) << " positions\n";
            auto end = std::chrono::steady_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
            std::cout << duration.count() << " ms\n";
            toMove = oMove;
        }
        if (command == "printpieces"){
            printAllBitboards();
        }
        if (command == "testfeature"){
            //nothing to test
        }
        if (command == "showTTZobrist"){
            std::cout << "Tranposition Table:\n";
            for (int k = 1; k < 10; k++){
                for (int i = 0; i < 0xFFFFF; i++){
                    if (ttable[i].eDepth == k){
                        ttable[i].print();
                    }
                }
            }
            std::cout << "\nZobrist History + Last 20 Bits\n";
            for (int j = 0; j < thm + 1; j++){
                std::cout << "ZH " << j << ": " << zhist[j] << "\tIndex: " << (zhist[j] & 0xFFFFF) << '\n';
            }
        }
    }
}