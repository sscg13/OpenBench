/*

Driver Code for the Tilted Shatranj Engine

TheTilted096, 2024. 

*/
#include "STiltedSearchEval.cpp"

int main(){
    srand(time(0));

    initializeAll();

    std::string command;
    std::string param;
    bool originalMove;
    uint64_t* woriginal = new uint64_t[7];
    uint64_t* boriginal = new uint64_t[7];

    //std::string move;
    //int64_t dur;

    std::cout << "Tilted 22 by TheTilted096\n";

    int alpha = -30000; //assume position is bad (you want to increase this)
    int beta = 30000; //good for your opponent (you want to decrease this)

    while (std::getline(std::cin, command)){
        if (!command.empty() && command.back() == '\r'){
            command.pop_back();
        }
        //std::cout << "command received: " << command << '\n';
        if (command == "quit"){ //self explanatory; just quit the program.
            break;
        }
        if (command == "stop" || command.rfind("setoption", 0) == 0){
            continue;
        }
        if (command == "uci"){
            std::cout << "id name Tilted 22\nid author TheTilted096\n";
            std::cout << "option name UCI_Variant type combo default shatranj var shatranj\nuciok" << std::endl;
        }
        if (command == "isready"){
            std::cout << "readyok" << std::endl;
        }
        if (command == "ucinewgame"){
            setStartPos();
            totalHalfMoves = 0;
            for (int i = 0; i < 0xFFFFF; i++){
                if (ttable[i].nodetype != -1){
                    ttable[i] = TTentry();
                }
            }
        }
        if (command == "position startpos" || command.rfind("position startpos ", 0) == 0){
            setStartPos();
            zobristHashPosition();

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

        //commands
        if (command == "go" || command.rfind("go ", 0) == 0){
            loadPos(woriginal, boriginal, originalMove, 1);
            int originalCounter = totalHalfMoves;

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
            
            iterativeDeepening(alpha, beta, tTime, tDepth);
            
            loadPos(woriginal, boriginal, originalMove, 0);
            nodes = 0;
            mnodes = 1000000000;
            totalHalfMoves = originalCounter;
        }
        if (command.substr(0, 6) == "perft "){
            originalMove = toMove;
            auto start = std::chrono::steady_clock::now();
            std::cout << '\n' << perft((int) command[6] - 48, 0) << " positions\n";
            auto end = std::chrono::steady_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
            std::cout << duration.count() << " ms\n";
            toMove = originalMove;
        }
        
        //debug section
        if (command == "printpieces"){
            std::cout << "\nWhite's Pieces\n";
            printSidesBitboard(white);
            std::cout << "\nBlack's Pieces\n";
            printSidesBitboard(black);

            std::cout << "toMove:\t" << toMove << '\n';
        }
        if (command == "testfeature"){
            fullMoveGen(0, 0);
            bool ttMoveFound = false;
            int ply = 0;
            for (int aa = 2 + ttMoveFound; aa < moves[ply][0] + 1; aa++){
                for (int bb = aa; 
                    (moveStrength(moves[ply][bb - 1]) > moveStrength(moves[ply][bb])) and (bb > 1 + ttMoveFound); bb--){
                    std::swap(moves[ply][bb], moves[ply][bb - 1]);
                }
            }

            for (int i = 0; i < moves[ply][0]; i++){
                std::cout << moveToAlgebraic(moves[ply][i + 1]) << '\n';
            }
        }
        if (command == "showTTZobrist"){
            std::cout << "Tranposition Table:\n";
            for (int k = 1; k < 10; k++){
                for (int i = 0; i < 0xFFFFF; i++){
                    if (ttable[i].depthAt == k){
                        ttable[i].print();
                    }
                }
            }
            std::cout << "\nZobrist History + Last 20 Bits\n";
            for (int j = 0; j < totalHalfMoves + 1; j++){
                std::cout << "ZH " << j << ": " << zHistory[j] << "\tIndex: " << (zHistory[j] & 0xFFFFF) << '\n';
            }
        }


        //std::cout << "command executed: " << command << '\n';
        //std::cout << "readyok\n";
    }
    delete[] woriginal;
    delete[] boriginal;
    cleanupAll();
    return 0;
}