#include <bits/stdc++.h>

using namespace std;

const int W1 = 1; // storage difference weight
const int W2 = 1; // side stones difference weight
const int W3 = 5; // additional move earned weight
const int W4 = 3; // stones captured weight

#define INF 1000000

int nodes = 0;

struct PlayerConfig {
    string name;
    int heuristic;
    int depth;
    bool useMoveOrdering;
};

class gameState {

    public:
    
    vector<int> bins;

    /*
                  12    11    10   9   8   7 
                       player 2 pits
                
    13                                            6
    mancala 2                                     mancala 1
                  0    1    2    3    4    5
                       player 1 pits   
    
    
    */


    int playerturn;
    bool extraMoveEarned;
    int stonesCaptured;

    gameState()
    {
        bins = vector<int>(14,4);
        bins[6] = 0;
        bins[13] = 0;
        playerturn = 1;
        extraMoveEarned = false;
        stonesCaptured = 0;

    }

    bool gameOverCheck()
    {
        int player1Stones = 0;
        int player2Stones = 0;

        for (int i=0; i<6; i++) player1Stones += bins[i];
        for (int i=7; i<13; i++) player2Stones += bins[i];

        if (player1Stones == 0 || player2Stones == 0) return true;

        return false;

    }

    void finishGame()
    {
        for (int i=0; i<6; i++)
        {
            bins[6] += bins[i];
            bins[i] = 0;
        }

        for (int i=7; i<13; i++)
        {
            bins[13] += bins[i];
            bins[i] = 0;
        }
    }

    vector<int> getValidMoves()
    {
        vector<int> moves;
        int startIndex;
        if (playerturn == 1) startIndex = 0;
        else startIndex = 7;

        for (int i=0; i<6; i++)
        {
            if (bins[startIndex + i] > 0)
            {
                moves.push_back(startIndex + i);
            }
        }

        return moves;
    }

    gameState move (int moveIndex)
    {
        gameState nextState = *this;
        nextState.extraMoveEarned = false;
        nextState.stonesCaptured = 0;

        int stones = nextState.bins[moveIndex];

        int myStorage, opponentStorage;
        
        if (playerturn == 1)
        {
            myStorage = 6;
            opponentStorage = 13;
        }
        else
        {
            myStorage = 13;
            opponentStorage = 6;
        }

        int currentIndex = moveIndex;

        nextState.bins[moveIndex] = 0;

        while (stones > 0)
        {
            currentIndex = (currentIndex + 1) % 14;

            if (currentIndex == opponentStorage) continue;

            nextState.bins[currentIndex]++;
            stones--;
        }

        if (currentIndex == myStorage)
        {
            nextState.extraMoveEarned = true;
            nextState.playerturn = this->playerturn;
        }
        else
        {
            if (this->playerturn == 1) nextState.playerturn = 2;
            else nextState.playerturn = 1;

        }

        bool landedInOwnBin = false;

        if ((playerturn == 1 && currentIndex >= 0 && currentIndex < 6) || (playerturn == 2 && currentIndex >= 7 && currentIndex < 13)) landedInOwnBin = true;

        if (landedInOwnBin && nextState.bins[currentIndex] == 1)
        {
            int oppositeFacingIndex = 12 - currentIndex;

            if (nextState.bins[oppositeFacingIndex] > 0)
            {
                int captured = nextState.bins[oppositeFacingIndex] + 1;
                
                nextState.stonesCaptured = captured;
                nextState.bins[myStorage] += captured;
                nextState.bins[currentIndex] = 0;
                nextState.bins[oppositeFacingIndex] = 0;

            }
        }

        if (nextState.gameOverCheck())
        {
            nextState.finishGame();
        }

        return nextState;
    }

};


int evaluate (gameState& state, int heuristic, int maximizingPlayer)
{
    int player1Storage = state.bins[6];
    int player2Storage = state.bins[13];

    int player1Total = 0, player2Total = 0;

    for (int i=0; i<6; i++) player1Total += state.bins[i];
    for (int i=7; i<13; i++) player2Total += state.bins[i];

    int mystorage, opponentStorage, mySideTotal, opponentSidetotal, myClosestOverflow, myFarthest;

    if (maximizingPlayer == 1)
    {
        mystorage = player1Storage;
        opponentStorage = player2Storage;
        mySideTotal = player1Total;
        opponentSidetotal = player2Total;
        myClosestOverflow = max(state.bins[5] - 1, 0); 
        myFarthest = state.bins[0];
    }
    else
    {
        mystorage = player2Storage;
        opponentStorage = player1Storage;
        mySideTotal = player2Total;
        opponentSidetotal = player1Total;
        myClosestOverflow = max(state.bins[12] - 1, 0); 
        myFarthest = state.bins[7];
    }

    int extraMove = 0, captured = 0;

    if (state.playerturn == maximizingPlayer && state.extraMoveEarned) extraMove = 1;
    if (state.playerturn != maximizingPlayer) captured = state.stonesCaptured;

    int winBonus = 0;
    if (mystorage > 24) winBonus += 100000;
    if (opponentStorage > 24) winBonus -= 100000;

    if (heuristic == 1) return mystorage - opponentStorage;
    else if (heuristic == 2) 
        return W1 * (mystorage - opponentStorage) + W2 * (mySideTotal - opponentSidetotal);
    else if (heuristic == 3) 
        return W1 * (mystorage - opponentStorage) + W2 * (mySideTotal - opponentSidetotal) + W3 * extraMove;
    else if (heuristic == 4) 
        return W1 * (mystorage - opponentStorage) + W2 * (mySideTotal - opponentSidetotal) + W3 * extraMove + W4 * captured;
    else if (heuristic == 5) 
        return W1 * (mystorage - opponentStorage) + W2 * (mySideTotal - opponentSidetotal) + W3 * extraMove + W4 * captured + winBonus; //custom
    else if (heuristic == 6) 
        return W1 * (mystorage - opponentStorage) + W2 * (mySideTotal - opponentSidetotal) + W3 * extraMove + W4 * captured - myClosestOverflow + myFarthest; //custom
    else 
        return W1 * (mystorage - opponentStorage) + W2 * (mySideTotal - opponentSidetotal) + W3 * extraMove + W4 * captured + winBonus - myClosestOverflow + myFarthest; //custom
}



int MINIMAX(gameState state, int depth, int alpha, int beta, bool isMaximizingPlayer, int maximizingPlayerID, int heuristic, bool useMoveOrdering) {
    nodes++;
    if (depth == 0 || state.gameOverCheck()) return evaluate(state, heuristic, maximizingPlayerID);

    vector<int> validMoves = state.getValidMoves();

    if (useMoveOrdering && validMoves.size() > 1) {
        vector<pair<int, int>> moveScores;
        for (int m : validMoves) {
            gameState nextSt = state.move(m);
            int score = evaluate(nextSt, heuristic, maximizingPlayerID);
            moveScores.push_back({score, m});
        }
        if (isMaximizingPlayer) sort(moveScores.rbegin(), moveScores.rend());
        else sort(moveScores.begin(), moveScores.end());

        for (int i = 0; i < validMoves.size(); i++) validMoves[i] = moveScores[i].second;
    }

    if (isMaximizingPlayer) {
        int maxEval = -INF;
        for (int move : validMoves) {
            gameState nextState = state.move(move);
            bool nextIsMaximizing = (nextState.playerturn == maximizingPlayerID);
            int eval = MINIMAX(nextState, depth - 1, alpha, beta, nextIsMaximizing, maximizingPlayerID, heuristic, useMoveOrdering);
            maxEval = max(maxEval, eval);
            alpha = max(alpha, eval);
            if (alpha >= beta) break;
        }
        return maxEval;
    } else {
        int minEval = INF;
        for (int move : validMoves) {
            gameState nextState = state.move(move);
            bool nextIsMaximizing = (nextState.playerturn == maximizingPlayerID);
            int eval = MINIMAX(nextState, depth - 1, alpha, beta, nextIsMaximizing, maximizingPlayerID, heuristic, useMoveOrdering);
            minEval = min(minEval, eval);
            beta = min(beta, eval);
            if (alpha >= beta) break;
        }
        return minEval;
    }
}


int bestMove(gameState& state, const PlayerConfig& config) {
    int depth = config.depth;
    int best = -1;

    int maxEval = -INF;
    int alpha = -INF;
    int beta = INF;
    int maximizingPlayerID = state.playerturn;
    vector<int> validMoves = state.getValidMoves();

    for (int move : validMoves) {
        gameState nextState = state.move(move);
        bool nextIsMax = (nextState.playerturn == maximizingPlayerID);
        int eval = MINIMAX(nextState, depth - 1, alpha, beta, nextIsMax, maximizingPlayerID, config.heuristic, config.useMoveOrdering);

        if (eval > maxEval) {
            maxEval = eval;
            best = move;
        }
        alpha = max(alpha, eval);
    }
    return best;
}

int playSingleGame(PlayerConfig p1, PlayerConfig p2) {
    gameState game;

    while (!game.gameOverCheck()) {
        PlayerConfig currentConfig;
        if (game.playerturn == 1) currentConfig = p1;
        else currentConfig = p2; 
        int move = bestMove(game, currentConfig);
        game = game.move(move);
    }

    if (game.bins[6] > game.bins[13]) return 1;       // Player 1 Won
    else if (game.bins[13] > game.bins[6]) return 2;  // Player 2 Won
    return 0;                                         // Draw
}



int runSingleConfiguration(
    ofstream& csvFile,
    int configID,
    PlayerConfig p1,
    PlayerConfig p2)
{

    auto startTime = chrono::high_resolution_clock::now();

    int result = playSingleGame(p1, p2);

    auto endTime = chrono::high_resolution_clock::now();

    double timeSec =
        chrono::duration<double>(endTime - startTime).count();

    csvFile << configID << ","
            << p1.heuristic << ","
            << p2.heuristic << ","
            << p1.depth << ","
            << p2.depth << ","
            << result << ","
            << timeSec << ","
            << nodes << "\n";

    return result;
}


vector<array<int, 4>> readConfigurations(const string& filename)
{
    vector<array<int, 4>> configurations;
    ifstream configFile(filename);

    if (!configFile.is_open())
    {
        cerr << "Error: Could not open configuration file: "
             << filename << endl;
        return configurations;
    }

    string line;

    
    getline(configFile, line);

    while (getline(configFile, line))
    {
        if (line.empty()) continue;

        stringstream ss(line);
        string field;
        array<int, 4> config;
        bool valid = true;

        for (int i = 0; i < 4; i++)
        {
            if (!getline(ss, field, ','))
            {
                valid = false;
                break;
            }

            try
            {
                config[i] = stoi(field);
            }
            catch (...)
            {
                valid = false;
                break;
            }
        }

        if (valid)
        {
            configurations.push_back(config);
        }
    }

    configFile.close();
    return configurations;
}


int main()
{
    const string configFilename = "online.csv";
    const string resultFilename = "online_results.csv";

    vector<array<int, 4>> configurations =
        readConfigurations(configFilename);

    if (configurations.empty())
    {
        cerr << "No valid configurations found." << endl;
        return 1;
    }

    ofstream csvFile(resultFilename);

    if (!csvFile.is_open())
    {
        cerr << "Could not create result CSV." << endl;
        return 1;
    }

    csvFile << "ConfigID,"
            << "P1Heuristic,"
            << "P2Heuristic,"
            << "P1Depth,"
            << "P2Depth,"
            << "Winner,"
            << "TimeSec,"
            << "Nodes\n";

    for (size_t i = 0; i < configurations.size(); i++)
    {
        int h1 = configurations[i][0];
        int h2 = configurations[i][1];
        int d1 = configurations[i][2];
        int d2 = configurations[i][3];

        PlayerConfig p1 = {
            "P1_H" + to_string(h1) +
            "_D" + to_string(d1),
            h1,
            d1,
            false
        };

        PlayerConfig p2 = {
            "P2_H" + to_string(h2) +
            "_D" + to_string(d2),
            h2,
            d2,
            false
        };

        runSingleConfiguration(
            csvFile,
            i + 1,
            p1,
            p2
        );

        nodes = 0;

        PlayerConfig p3 = {
            "P1_H" + to_string(h1) +
            "_D" + to_string(d1),
            h1,
            d1,
            true
        };

        PlayerConfig p4 = {
            "P2_H" + to_string(h2) +
            "_D" + to_string(d2),
            h2,
            d2,
            true
        };

        runSingleConfiguration(
            csvFile,
            i + 1,
            p3,
            p4
        );

        nodes = 0;
    }

    csvFile.close();

    cout << "Results saved to " << resultFilename << endl;

    return 0;
}