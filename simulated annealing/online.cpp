#include <iostream>
#include <vector>
#include <cmath>
#include <numeric>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <climits>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <string>

using namespace std;
using namespace std::chrono;

struct SAParameters {
    double initialTemp = 1000.0;
    double coolingRate = 0.995;
    double minTemp = 0.001;
    int iterationsPerTemp = 100;
    int maxIterations = 100000;
    bool useGreedyInitial = false; 
};


struct SAResult {
    vector<int> initialTour;
    int initialCost = 0;
    vector<int> bestTour;
    int bestCost = 0;
    int totalIterations = 0;
    int acceptedMoves = 0;
    int worseAcceptedMoves = 0;
    double executionTime = 0.0;
};

struct GreedyResult {
    vector<int> tour;
    int cost = 0;
    double executionTime = 0.0;
};


void readInput(int& N, vector<vector<int>>& costMatrix);
int calculateTourCost(const vector<int>& tour, const vector<vector<int>>& costMatrix);
bool isValidTour(const vector<int>& tour, int N);
GreedyResult greedyTSP(int N, const vector<vector<int>>& costMatrix);
vector<int> generateRandomTour(int N, mt19937& rng);
vector<int> generateNeighbor(const vector<int>& tour, mt19937& rng);
SAResult simulatedAnnealing(int N, const vector<vector<int>>& costMatrix, const SAParameters& params, const vector<int>& initialTourInput, mt19937& rng);
void printResults(int N, const GreedyResult& gRes, const SAResult& saRes, const SAParameters& params);


void readInput(int& N, vector<vector<int>>& costMatrix) {
    if (!(cin >> N)) return;
    costMatrix.assign(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> costMatrix[i][j];
        }
    }
}

void readInput(istream& in, int& N, vector<vector<int>>& costMatrix) {
    if (!(in >> N)) return;
    costMatrix.assign(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            in >> costMatrix[i][j];
        }
    }
}

int calculateTourCost(const vector<int>& tour, const vector<vector<int>>& costMatrix) {
    int totalCost = 0;
    int n = tour.size();
    for (int i = 0; i < n - 1; i++) {
        totalCost += costMatrix[tour[i]][tour[i + 1]];
    }
    totalCost += costMatrix[tour[n - 1]][tour[0]]; 
    return totalCost;
}

bool isValidTour(const vector<int>& tour, int N) {
    if ((int)tour.size() != N) return false;
    if (tour[0] != 0) return false; 

    vector<bool> visited(N, false);
    for (int city : tour) {
        if (city < 0 || city >= N) return false;
        if (visited[city]) return false; 
        visited[city] = true;
    }
    return true;
}

GreedyResult greedyTSP(int N, const vector<vector<int>>& costMatrix) {
    auto startTime = high_resolution_clock::now();

    vector<int> tour;
    tour.reserve(N);
    vector<bool> visited(N, false);

    int currentCity = 0;
    tour.push_back(currentCity);
    visited[currentCity] = true;

    for (int step = 1; step < N; step++) {
        int nextCity = -1;
        int minCost = INT_MAX;

        for (int candidate = 0; candidate < N; candidate++) {
            if (!visited[candidate] && costMatrix[currentCity][candidate] < minCost) {
                minCost = costMatrix[currentCity][candidate];
                nextCity = candidate;
            }
        }

        tour.push_back(nextCity);
        visited[nextCity] = true;
        currentCity = nextCity;
    }

    auto endTime = high_resolution_clock::now();
    double execTime = duration<double>(endTime - startTime).count();

    assert(isValidTour(tour, N));

    GreedyResult result;
    result.tour = tour;
    result.cost = calculateTourCost(tour, costMatrix);
    result.executionTime = execTime;
    return result;
}

vector<int> generateRandomTour(int N, mt19937& rng) {
    vector<int> tour(N);
    tour[0] = 0; // City 0 fixed
    for (int i = 1; i < N; i++) {
        tour[i] = i;
    }
    shuffle(tour.begin() + 1, tour.end(), rng);
    return tour;
}

vector<int> generateNeighbor(const vector<int>& tour, mt19937& rng) {
    int N = tour.size();
    vector<int> neighbor = tour;

    uniform_int_distribution<int> dist(1, N - 1);
    int i = dist(rng);
    int j = dist(rng);

    while (i == j) {
        j = dist(rng);
    }
    if (i > j) swap(i, j);

    reverse(neighbor.begin() + i, neighbor.begin() + j + 1);
    return neighbor;
}



vector<int> generateNeighbor3Opt(const vector<int>& tour, mt19937& rng) {
    int N = tour.size();
    vector<int> neighbor = tour;

    uniform_int_distribution<int> dist(1, N - 1);
    int i = dist(rng);
    int j = dist(rng);
    while (i == j) {
        j = dist(rng);
    }
    int k = dist(rng);
    while (k == j || k == i) {
        k = dist(rng);
    }

    vector<int>v;
    v.push_back(i);
    v.push_back(j);
    v.push_back(k);
    sort(v.begin(), v.end());
    i = v[0];
    j = v[1];
    k = v[2];

    
    

    reverse(neighbor.begin() + i, neighbor.begin() + j);

    reverse(neighbor.begin() + j, neighbor.begin() + k);



    return neighbor;
}



SAResult simulatedAnnealing(int N, const vector<vector<int>>& costMatrix, const SAParameters& params, const vector<int>& initialTourInput, mt19937& rng) {
    auto startTime = high_resolution_clock::now();

    SAResult result;
    vector<int> currentTour = initialTourInput;
    int currentCost = calculateTourCost(currentTour, costMatrix);

    result.initialTour = currentTour;
    result.initialCost = currentCost;
    result.bestTour = currentTour;
    result.bestCost = currentCost;

    double T = params.initialTemp;
    uniform_real_distribution<double> zero_to_one(0.0, 1.0);

    int totalIter = 0;

    while (T > params.minTemp && totalIter < params.maxIterations) {
        for (int k = 0; k < params.iterationsPerTemp; k++) {
            if (totalIter >= params.maxIterations) break;
            totalIter++;

            vector<int> newTour = generateNeighbor(currentTour, rng);
            int newCost = calculateTourCost(newTour, costMatrix);
            int delta = newCost - currentCost;

            if (delta <= 0) {
                currentTour = newTour;
                currentCost = newCost;
                result.acceptedMoves++;

                if (currentCost < result.bestCost) {
                    result.bestTour = currentTour;
                    result.bestCost = currentCost;
                }
            } else {
                double prob = exp(-static_cast<double>(delta) / T);
                if (zero_to_one(rng) < prob) {
                    currentTour = newTour;
                    currentCost = newCost;
                    result.acceptedMoves++;
                    result.worseAcceptedMoves++;
                }
            }
        }
        T *= params.coolingRate; 
    }

    auto endTime = high_resolution_clock::now();
    result.executionTime = duration<double>(endTime - startTime).count();
    result.totalIterations = totalIter;

    assert(isValidTour(result.bestTour, N));
    return result;
}

SAResult adaptiveSimulatedAnnealing(int N, const vector<vector<int>>& costMatrix, const SAParameters& params, const vector<int>& initialTourInput, mt19937& rng) {
    auto startTime = high_resolution_clock::now();

    SAResult result;
    vector<int> currentTour = initialTourInput;
    int currentCost = calculateTourCost(currentTour, costMatrix);

    result.initialTour = currentTour;
    result.initialCost = currentCost;
    result.bestTour = currentTour;
    result.bestCost = currentCost;

    double T = params.initialTemp;
    uniform_real_distribution<double> zero_to_one(0.0, 1.0);

    int totalIter = 0;

    while (T > params.minTemp && totalIter < params.maxIterations) {
        for (int k = 0; k < params.iterationsPerTemp; k++) {
            if (totalIter >= params.maxIterations) break;
            totalIter++;

            vector<int> newTour = generateNeighbor3Opt(currentTour, rng);
            int newCost = calculateTourCost(newTour, costMatrix);
            int delta = newCost - currentCost;

            if (delta <= 0) {
                currentTour = newTour;
                currentCost = newCost;
                result.acceptedMoves++;

                if (currentCost < result.bestCost) {
                    result.bestTour = currentTour;
                    result.bestCost = currentCost;
                }
            } else {
                double prob = exp(-static_cast<double>(delta) / T);
                if (zero_to_one(rng) < prob) {
                    currentTour = newTour;
                    currentCost = newCost;
                    result.acceptedMoves++;
                    result.worseAcceptedMoves++;
                }
            }
        }
        T *= params.coolingRate; 
    }

    auto endTime = high_resolution_clock::now();
    result.executionTime = duration<double>(endTime - startTime).count();
    result.totalIterations = totalIter;

    assert(isValidTour(result.bestTour, N));
    return result;
}

void printResults(int N, const GreedyResult& gRes, const SAResult& saRes, const SAParameters& params) {
    cout << "==========================================" << endl;
    cout << "       TRAVELLING SALESMAN PROBLEM        " << endl;
    cout << "==========================================" << endl;
    cout << "Number of Cities: " << N << endl << endl;

    cout << "--- GREEDY METHOD ---" << endl;
    cout << "Tour: ";
    for (size_t i = 0; i < gRes.tour.size(); i++) {
        cout << gRes.tour[i] << " -> ";
    }
    cout << gRes.tour[0] << endl;
    cout << "Total Cost: " << gRes.cost << endl;
    cout << "Execution Time: " << fixed << setprecision(6) << gRes.executionTime << " seconds" << endl << endl;

    cout << "--- SIMULATED ANNEALING ---" << endl;
    cout << "Initial Solution: ";
    for (size_t i = 0; i < saRes.initialTour.size(); i++) {
        cout << saRes.initialTour[i] << " -> ";
    }
    cout << saRes.initialTour[0] << endl;
    cout << "Initial Cost: " << saRes.initialCost << endl;
    cout << "Best Tour Found: ";
    for (size_t i = 0; i < saRes.bestTour.size(); i++) {
        cout << saRes.bestTour[i] << " -> ";
    }
    cout << saRes.bestTour[0] << endl;
    cout << "Best Cost: " << saRes.bestCost << endl;
    cout << "Initial Temperature: " << params.initialTemp << endl;
    cout << "Cooling Rate: " << params.coolingRate << endl;
    cout << "Total Iterations: " << saRes.totalIterations << endl;
    cout << "Accepted Moves: " << saRes.acceptedMoves << endl;
    cout << "Worse Moves Accepted: " << saRes.worseAcceptedMoves << endl;
    cout << "Execution Time: " << fixed << setprecision(6) << saRes.executionTime << " seconds" << endl << endl;

    cout << "--- COMPARISON ---" << endl;
    cout << "Greedy Cost: " << gRes.cost << endl;
    cout << "Simulated Annealing Cost: " << saRes.bestCost << endl;
    cout << "Best Method for This Run: ";
    if (saRes.bestCost < gRes.cost) {
        cout << "Simulated Annealing" << endl;
    } else if (gRes.cost < saRes.bestCost) {
        cout << "Greedy Method" << endl;
    } else {
        cout << "Both methods produced the same cost." << endl;
    }
    cout << "==========================================" << endl;
}

void printCSVResult(const string& instanceName, int N, const SAParameters& params,
                     unsigned int seed, bool useGreedyInit,
                     const GreedyResult& gRes, const SAResult& saRes) {
    // instance,N,T0,alpha,Tmin,iterPerTemp,maxIter,seed,initMethod,
    // greedyCost,greedyTime,saInitCost,saBestCost,saIterations,saAccepted,saWorseAccepted,saTime
    cout << instanceName << ","
         << N << ","
         << params.initialTemp << ","
         << params.coolingRate << ","
         << params.minTemp << ","
         << params.iterationsPerTemp << ","
         << params.maxIterations << ","
         << seed << ","
         << (useGreedyInit ? "greedy" : "random") << ","
         << gRes.cost << ","
         << fixed << setprecision(6) << gRes.executionTime << ","
         << saRes.initialCost << ","
         << saRes.bestCost << ","
         << saRes.totalIterations << ","
         << saRes.acceptedMoves << ","
         << saRes.worseAcceptedMoves << ","
         << fixed << setprecision(6) << saRes.executionTime
         << endl;
}

void printUsage(const char* progName) {
    cerr << "Usage: " << progName
         << " <input_file> [T0] [coolingRate] [minTemp] [iterPerTemp] [maxIterations]"
            " [seed] [useGreedyInit 0|1] [mode full|csv] [instanceName]\n"
         << "  Defaults: T0=1000 coolingRate=0.995 minTemp=0.001 iterPerTemp=100"
            " maxIterations=100000 seed=1337 useGreedyInit=0 mode=full\n";
}

int main(int argc, char* argv[]) {
    
    //  g++ -O2 -std=c++17 -o tsp 2205083.cpp
    // ./tsp input.txt 1000 0.995 1e-6 1 100000 1337 0 experiment instance_100 input2.txt

    string inputFile = "input.txt";
    SAParameters saParams; 
    unsigned int seed = 1337;
    bool useGreedyInit = false;
    string mode = "full";
    string instanceName = "instance";
    string inputFile2 = ""; 

    if (argc >= 2) inputFile = argv[1];
    if (argc >= 3) saParams.initialTemp = atof(argv[2]);
    if (argc >= 4) saParams.coolingRate = atof(argv[3]);
    if (argc >= 5) saParams.minTemp = atof(argv[4]);
    if (argc >= 6) saParams.iterationsPerTemp = atoi(argv[5]);
    if (argc >= 7) saParams.maxIterations = atoi(argv[6]);
    if (argc >= 8) seed = (unsigned int)atoi(argv[7]);
    if (argc >= 9) useGreedyInit = (atoi(argv[8]) != 0);
    if (argc >= 10) mode = argv[9];
    if (argc >= 11) instanceName = argv[10];
    if (argc >= 12) inputFile2 = argv[11]; 

    if (argc == 2 && (inputFile == "-h" || inputFile == "--help")) {
        printUsage(argv[0]);
        return 0;
    }

    // --- EXPERIMENT MODIFICATION START ---
    if (mode == "experiment") {
        vector<string> filesToRun = {inputFile};
        if (!inputFile2.empty()) {
            filesToRun.push_back(inputFile2);
        } else {
            filesToRun.push_back("city_instance_50.txt"); 
        }

        cout << "\n=======================================================\n";
        cout << "      RUNNING ADAPTIVE VS. FIXED SA EXPERIMENT          \n";
        cout << "=======================================================\n";

        //for (const string& currentFile : filesToRun) cout << currentFile<< endl;

        for (const string& currentFile : filesToRun) {
            ifstream fin(currentFile);
            if (!fin.is_open()) {
                cerr << "Error: Could not open file '" << currentFile << "' for experiment.\n";
                continue;
            }

            int N;
            vector<vector<int>> costMatrix;
            readInput(fin, N, costMatrix);
            fin.close();

            if (N < 2) continue;

            mt19937 rng(seed);
            GreedyResult gRes = greedyTSP(N, costMatrix);
            saParams.useGreedyInitial = useGreedyInit;

            const int RUNS = 5;
            vector<int> originalCosts;
            vector<int> adaptiveCosts;

            // cout<< "here";

            for (int i = 0; i < RUNS; ++i) {
                mt19937 runRng(seed + i * 100); 
                vector<int> initTour = useGreedyInit ? gRes.tour : generateRandomTour(N, runRng);

                // // 1. Original Fixed-Alpha SA
                // SAResult resOriginal = simulatedAnnealing(N, costMatrix, saParams, initTour, runRng);
                // originalCosts.push_back(resOriginal.bestCost);

                // 2. Adaptive SA
                
                SAResult resAdaptive = adaptiveSimulatedAnnealing(N, costMatrix, saParams, initTour, runRng);
                adaptiveCosts.push_back(resAdaptive.bestCost);

                cout << "accepted: " << resAdaptive.acceptedMoves << " Worse accepted: " << resAdaptive.worseAcceptedMoves << endl;
                
            }

            // Statistics Helper
            auto getStats = [](const vector<int>& costs) {
                int best = *min_element(costs.begin(), costs.end());
                int worst = *max_element(costs.begin(), costs.end());
                double sum = accumulate(costs.begin(), costs.end(), 0.0);
                double avg = sum / costs.size();
                return make_tuple(best, avg, worst);
            };

            // auto [origBest, origAvg, origWorst] = getStats(originalCosts);
            auto [adaptBest, adaptAvg, adaptWorst] = getStats(adaptiveCosts);

            cout << "\n>>> Instance File: " << currentFile << " (Cities: " << N << ")\n";
            cout << "-------------------------------------------------------\n";
            cout << left << setw(22) << "Method" 
                 << setw(12) << "Best" 
                 << setw(12) << "Average" 
                 << setw(12) << "Worst" << "\n";
            cout << "-------------------------------------------------------\n";
            // cout << left << setw(22) << "Original SA (Fixed)" 
            //      << setw(12) << origBest 
            //      << setw(12) << fixed << setprecision(1) << origAvg 
            //      << setw(12) << origWorst << "\n";
            cout << left << setw(22) << "Adaptive SA" 
                 << setw(12) << adaptBest 
                 << setw(12) << fixed << setprecision(1) << adaptAvg 
                 << setw(12) << adaptWorst << "\n";
            cout << "-------------------------------------------------------\n";
        }

        cout << "\n=======================================================\n\n";
        return 0;
    }
    // --- EXPERIMENT MODIFICATION END ---

    ifstream fin(inputFile);
    if (!fin.is_open()) {
        cerr << "Error: could not open input file '" << inputFile << "'\n";
        printUsage(argv[0]);
        return 1;
    }

    int N;
    vector<vector<int>> costMatrix;
    readInput(fin, N, costMatrix);

    if (N < 2) return 0;

    mt19937 rng(seed);
    GreedyResult gRes = greedyTSP(N, costMatrix);
    saParams.useGreedyInitial = useGreedyInit;

    vector<int> saInitialTour = useGreedyInit ? gRes.tour : generateRandomTour(N, rng);
    SAResult saRes = simulatedAnnealing(N, costMatrix, saParams, saInitialTour, rng);

    if (mode == "csv") {
        printCSVResult(instanceName, N, saParams, seed, useGreedyInit, gRes, saRes);
    } else {
        printResults(N, gRes, saRes, saParams);
    }

    return 0;
}
