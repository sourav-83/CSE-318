#include <bits/stdc++.h>

using namespace std;

struct Edge
{
    int u,v;
    double w;
};

struct Graph
{

    int n = 0, m = 0;
    vector<Edge> edges;
    vector<vector<pair<int, double>>> adj;

    void init(int n_, int m_)
    {
        n = n_;
        m = m_;
        adj.assign(n+1, {});
        edges.clear();
        edges.reserve(m);
    }

    void addEdge(int u, int v, double w)
    {
        edges.push_back({u, v, w});
        adj[u].push_back({v,w});
        adj[v].push_back({u, w});
    }

};

Graph graphInput(const string& path)
{
    ifstream fin(path);
    if (!fin)
    {
        throw runtime_error("Can't open file: " + path);
    }
    int n, m;
    fin >> n >> m;
    Graph g;
    g.init(n, m);
    for (int i=0; i<m; i++)
    {
        int u, v;
        double w;
        fin >> u >> v >> w;
        g.addEdge(u, v, w);
    }

    return g;
}

double cutWeight(const Graph& g, const vector<int>& side)
{
    double total = 0.0;
    for (const auto& e: g.edges)
    {
        if (side[e.u] != side[e.v]) total += e.w;
    }

    return total;
}

double randomizedMaxCut(const Graph& g, int n_iter, vector<int>& bestSide, double& bestVal)
{
    double total = 0.0;
    bestVal = -1;

    for(int it=0; it<n_iter; it++)
    {
        vector<int> side(g.n + 1);

        for (int v=1; v<= g.n; v++)
        {
            side[v] = rand()%2;
        }

        double cw = cutWeight(g, side);
        total += cw;

        if (cw > bestVal)
        {
            bestVal = cw;
            bestSide = side;
        }
    }

    return total / n_iter;
}


vector<int> modifiedSearch(const Graph& g)
{
    vector<int> side(g.n+1, -1);
    vector<int> assigned(g.n+1, 0);
    int bu = -1;
    int bv = -1;
    double bw = -1;
    for (const auto& e: g.edges)
    {
        if (e.w > bw)
        {
            bw = e.w;
            bu = e.u;
            bv = e.v;
        }
    }

    if (bu == -1)
    {
        for (int v=1; v<=g.n; v++)
        {
            side[v] = 0;
        }

        return side;
    }

    side[bu] = 0;
    side[bv] = 1;
    assigned[bu] = assigned[bv] = 1;

    vector<double> sigmaX(g.n+1, 0.0);
    vector<double> sigmaY(g.n+1, 0.0);

    for (auto& [nb, w]: g.adj[bu])
    {
        sigmaX[nb] += w;
    }

    for (auto& [nb, w]: g.adj[bv])
    {
        sigmaY[nb] += w;
    }


    int remaining = g.n - 2;


    while(remaining > 0)
    {
        
        double largest_regret = -1;
        double max_sigma = -1000000;
        int index; 

        for (int z=1; z<=g.n; z++)
        {
            if (assigned[z]) continue;
            double wX = sigmaX[z];
            double wY = sigmaY[z];

            double regret = abs(wX - wY);

            if (largest_regret < regret)
            {
                largest_regret = regret;
                max_sigma = max(wX, wY);
                index = z;
            }
            else if (largest_regret == regret)
            {
                if (max(wX, wY) < max_sigma)
                {
                    max_sigma = max(wX, wY);
                    index = z;
                }
                
            }


        }

        int z = index;

        remaining--;

    

    
        
        double wX = sigmaX[z];
        double wY = sigmaY[z];
        if (wX > wY)
        {
            side[z] = 1;      

            assigned[z] = 1;

            for (auto& [nb, w] : g.adj[z])
            {
                if (!assigned[nb])
                    sigmaY[nb] += w;
            }
        }
        else
        {
            side[z] = 0;      

            assigned[z] = 1;

            for (auto& [nb, w] : g.adj[z])
            {
                if (!assigned[nb])
                    sigmaX[nb] += w;
            }
        }
    

    }


    return side;

}







vector<int> greedyMaxCut(const Graph& g)
{
    vector<int> side(g.n+1, -1);
    vector<char> assigned(g.n+1, 0);
    int bu = -1;
    int bv = -1;
    double bw = -1;
    for (const auto& e: g.edges)
    {
        if (e.w > bw)
        {
            bw = e.w;
            bu = e.u;
            bv = e.v;
        }
    }

    if (bu == -1)
    {
        for (int v=1; v<=g.n; v++)
        {
            side[v] = 0;
        }

        return side;
    }

    side[bu] = 0;
    side[bv] = 1;
    assigned[bu] = assigned[bv] = 1;

    vector<double> sigmaX(g.n+1, 0.0);
    vector<double> sigmaY(g.n+1, 0.0);

    for (auto& [nb, w]: g.adj[bu])
    {
        sigmaX[nb] += w;
    }

    for (auto& [nb, w]: g.adj[bv])
    {
        sigmaY[nb] += w;
    }

    for (int z=1; z<=g.n; z++)
    {
        if (assigned[z]) continue;
        double wX = sigmaX[z];
        double wY = sigmaY[z];
        if (wX > wY)
        {
            side[z] = 1;      

            assigned[z] = 1;

            for (auto& [nb, w] : g.adj[z])
            {
                if (!assigned[nb])
                    sigmaY[nb] += w;
            }
        }
        else
        {
            side[z] = 0;      

            assigned[z] = 1;

            for (auto& [nb, w] : g.adj[z])
            {
                if (!assigned[nb])
                    sigmaX[nb] += w;
            }
        }
    }


    return side;

}


vector<int> semiGreedyMaxCut(const Graph& g, double alpha)
{
    vector<int> side(g.n + 1, -1);
    vector<char> assigned(g.n + 1, 0);


    int bu = -1;
    int bv = -1;
    double bw = -1;

    for (const auto& e : g.edges)
    {
        if (e.w > bw)
        {
            bw = e.w;
            bu = e.u;
            bv = e.v;
        }
    }

    if (bu == -1)
    {
        for (int v = 1; v <= g.n; v++)
            side[v] = 0;

        return side;
    }


    side[bu] = 0;     
    side[bv] = 1;     

    assigned[bu] = 1;
    assigned[bv] = 1;


    vector<double> sigmaX(g.n + 1, 0.0);
    vector<double> sigmaY(g.n + 1, 0.0);

    for (auto& [nb, w] : g.adj[bu])
    {
        if (!assigned[nb])
            sigmaX[nb] += w;
    }

    for (auto& [nb, w] : g.adj[bv])
    {
        if (!assigned[nb])
            sigmaY[nb] += w;
    }


    vector<int> candidates;

    for (int v = 1; v <= g.n; v++)
    {
        if (!assigned[v])
            candidates.push_back(v);
    }


    while (!candidates.empty())
    {

        double wmin = numeric_limits<double>::infinity();
        double wmax = -numeric_limits<double>::infinity();

        for (int v : candidates)
        {
            wmin = min(wmin, min(sigmaX[v], sigmaY[v]));
            wmax = max(wmax, max(sigmaX[v], sigmaY[v]));
        }


        double mu = wmin + alpha * (wmax - wmin);


        vector<int> rcl;

        for (int v : candidates)
        {
            double greedyValue = max(sigmaX[v], sigmaY[v]);

            if (greedyValue >= mu)
                rcl.push_back(v);
        }

        if (rcl.empty())
            rcl = candidates;


        int index = rand() % rcl.size();
        int chosen = rcl[index];


        if (sigmaX[chosen] > sigmaY[chosen])
        {

            side[chosen] = 1;

            for (auto& [nb, w] : g.adj[chosen])
            {
                if (!assigned[nb])
                    sigmaY[nb] += w;
            }
        }
        else
        {
            side[chosen] = 0;

            for (auto& [nb, w] : g.adj[chosen])
            {
                if (!assigned[nb])
                    sigmaX[nb] += w;
            }
        }


        assigned[chosen] = 1;

        candidates.erase(
            remove(candidates.begin(), candidates.end(), chosen),
            candidates.end()
        );
    }

    return side;
}


void recomputeSigma(const Graph& g, const vector<int>& side, vector<double>& sigmaSame, vector<double> & sigmaOther)
{
    int n = g.n;

    for (int i =1; i<=n; i++)
    {
        sigmaSame[i] = 0.0;
        sigmaOther[i] = 0.0;
    }

    for (const auto& e: g.edges)
    {
        if (side[e.u] == side[e.v])
        {
            sigmaSame[e.u] += e.w;
            sigmaSame[e.v] += e.w;
        }
        else
        {
            sigmaOther[e.u] += e.w;
            sigmaOther[e.v] += e.w;

        }
    }

}

vector<int> localSearch(const Graph& g, vector<int> side)
{
    int n = g.n;
    vector<double> sigmaSame(n+1, 0.0);
    vector<double> sigmaOther(n+1, 0.0);
    
    recomputeSigma(g, side, sigmaSame, sigmaOther);

    bool improved = true;

    while (improved)
    {
        improved = false;

        int bestV = -1;
        double bestdelta = 1e-9;

        for (int v=1; v<=n; v++)
        {
            double delta = sigmaSame[v] - sigmaOther[v];
            if (delta > bestdelta)
            {
                bestdelta = delta;
                bestV = v;
            }
        }

        if (bestV != -1)
        {
            int oldSide = side[bestV];
            side[bestV] = 1 - oldSide;

            for (auto& [nb, w]: g.adj[bestV])
            {
                if (side[nb] == oldSide)
                {
                    sigmaSame[nb] -= w;
                    sigmaOther[nb] += w;
                }
                else
                {
                    sigmaSame[nb] += w;
                    sigmaOther[nb] -= w;
                }
            }

            double s = 0, o = 0;
            for (auto& [nb, w]: g.adj[bestV])
            {
                if (side[nb] == side[bestV]) s += w;
                else o += w;
            }

            sigmaSame[bestV] = s;
            sigmaOther[bestV] = o;

            improved = true;
        }
    }

    return side;
}

double graspMaxCut(const Graph& g, double alpha, int maxIterations, vector<int>& bestside, double& bestVal)
{
    bestVal = -1;
    double total = 0.0;

    for (int it=0; it< maxIterations; it++)
    {
        vector<int>x = semiGreedyMaxCut(g, alpha);

        x = localSearch(g, x);

        double w = cutWeight(g, x);
        total += w;

        if (it == 0 || w>bestVal)
        {
            bestVal = w;
            bestside = x;
        }
    }

    return total / maxIterations;
}

struct Result
{
    string name;
    int n = 0, m = 0;
    double randAvg = 0, greedyVal = 0, semiGreedyVal = 0;
    double lsAvgFromGreedy = 0, lsAvgFromSemiGreedy = 0;
    int lsIterations = 1;
    int graspIterations = 0;
    double graspBest = 0;
    double alpha = 0.5;
};

Result runAll(const string &path, double alpha, int randIters, int graspIters) 
{
    Graph g = graphInput(path);
    Result r;
    r.name = path.substr(path.find_last_of("/\\") + 1);
    r.n = g.n; r.m = g.m; r.alpha = alpha; r.graspIterations = graspIters;
 
    vector<int> randBestSide; double randBestVal;
    r.randAvg = randomizedMaxCut(g, randIters, randBestSide, randBestVal);
 
    vector<int> greedySide = greedyMaxCut(g);
    r.greedyVal = cutWeight(g, greedySide);
 
    vector<int> sgSide = semiGreedyMaxCut(g, alpha);
    r.semiGreedyVal = cutWeight(g, sgSide);
 
    vector<int> lsFromGreedy = localSearch(g, greedySide);
    r.lsAvgFromGreedy = cutWeight(g, lsFromGreedy);
    vector<int> lsFromSemi = localSearch(g, sgSide);
    r.lsAvgFromSemiGreedy = cutWeight(g, lsFromSemi);
 
    vector<int> graspSide; double graspBest;
    graspMaxCut(g, alpha, graspIters, graspSide, graspBest);
    r.graspBest = graspBest;
 
    return r;
}


void printResult(const Result &r) {
    cout << fixed << setprecision(2);
    cout << "Graph: " << r.name << "  |V|=" << r.n << " |E|=" << r.m << "\n";
    cout << "  Randomized (avg over iters)      : " << r.randAvg << "\n";
    cout << "  Greedy                           : " << r.greedyVal << "\n";
    cout << "  Semi-Greedy (alpha=" << r.alpha << ")        : " << r.semiGreedyVal << "\n";
    cout << "  Local Search (from Greedy)       : " << r.lsAvgFromGreedy << "\n";
    cout << "  Local Search (from Semi-Greedy)  : " << r.lsAvgFromSemiGreedy << "\n";
    cout << "  GRASP best (" << r.graspIterations << " iters)          : " << r.graspBest << "\n";
}
 
void writeCsvHeader(ofstream &fout) {
    fout << "Name,|V| or n,|E| or m,"
         << "Simple Randomized,Simple Greedy,Semi-Greedy(alpha),"
         << "LocalSearch(from Greedy),LocalSearch(from Semi-Greedy),"
         << "GRASP Iterations,GRASP Best Value,Known Best/Upper Bound\n";
}
 
void writeCsvRow(ofstream &fout, const Result &r) {
    fout << fixed << setprecision(2);
    fout << r.name << "," << r.n << "," << r.m << ","
         << r.randAvg << "," << r.greedyVal << "," << r.semiGreedyVal
         << " (a=" << r.alpha << ")," << r.lsAvgFromGreedy << ","
         << r.lsAvgFromSemiGreedy << "," << r.graspIterations << ","
         << r.graspBest << ",\n"; // last column left blank -> fill in manually from Table 1
}
 


int main(int argc, char **argv) {

    srand(time(0));


    // ios::sync_with_stdio(false);
    // if (argc < 2) {
    //     cerr << "Usage:\n"
    //          << "  Single graph : ./maxcut <graph_file> [alpha=0.5] [randIters=30] [graspIters=50]\n"
    //          << "  Batch mode   : ./maxcut --batch <graphs_folder> <output_csv> [alpha=0.5] [randIters=30] [graspIters=50]\n";
    //     return 1;
    // }
 
 
    // string first = argv[1];
    // if (first == "--batch") {
    //     if (argc < 4) { cerr << "Batch mode needs a folder and an output csv path\n"; return 1; }
    //     string folder = argv[2];
    //     string outCsv = argv[3];
    //     double alpha = argc > 4 ? stod(argv[4]) : 0.5;
    //     int randIters = argc > 5 ? stoi(argv[5]) : 30;
    //     int graspIters = argc > 6 ? stoi(argv[6]) : 50;
 
    //     vector<string> files;
    //     for (auto &entry : filesystem::directory_iterator(folder))
    //         if (entry.is_regular_file()) files.push_back(entry.path().string());
    //     sort(files.begin(), files.end());
 
    //     ofstream fout(outCsv);
    //     writeCsvHeader(fout);
    //     for (auto &f : files) {
    //         try {
    //             Result r = runAll(f, alpha, randIters, graspIters);
    //             writeCsvRow(fout, r);
    //             printResult(r);
    //             cout << "----\n";
    //         } catch (exception &e) {
    //             cerr << "Skipping " << f << " : " << e.what() << "\n";
    //         }
    //     }
    //     cout << "Done. CSV written to " << outCsv << "\n";
    // } else {
    //     string path = argv[1];
    //     double alpha = argc > 2 ? stod(argv[2]) : 0.5;
    //     int randIters = argc > 3 ? stoi(argv[3]) : 30;
    //     int graspIters = argc > 4 ? stoi(argv[4]) : 50;
    //     Result r = runAll(path, alpha, randIters, graspIters);
    //     printResult(r);
    // }


    double alpha = 0.5;
    int graspIters = 50;

    cout << left
         << setw(10) << "Graph"
         << setw(15) << "Greedy"
         << setw(20) << "ModifiedSearch"
         << "\n";

    cout << string(45, '-') << "\n";

    for (int i = 1; i <= 6; i++)
    {
        string filename = "g" + to_string(i) + ".rud";

        try
        {
            Graph g = graphInput(filename);

            // Modified Search
            vector<int> modifiedSide = modifiedSearch(g);
            double modifiedVal = cutWeight(g, modifiedSide);

            // Greedy
            vector<int> greedySide = greedyMaxCut(g);
            double greedyVal = cutWeight(g, greedySide);

            cout << left
                 << setw(10) << filename
                 << setw(15) << greedyVal
                 << setw(20) << modifiedVal
                 << "\n";
        }
        catch (exception& e)
        {
            cerr << "Error processing " << filename
                 << ": " << e.what() << "\n";
        }
    }


    return 0;
}