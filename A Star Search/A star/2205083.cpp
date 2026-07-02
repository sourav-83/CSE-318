#include <bits/stdc++.h>

using namespace std;



bool solvePuzzle = false;

bool metricsTable = !solvePuzzle;



class Board
{

public:
    vector<vector<int>> grid;
    int k;
    int blankRow, blankCol;

    Board() {}

    Board(int k)
    {
        this->k = k;
        grid = vector<vector<int>>(k, vector<int>(k, 0));
    }

    bool operator==(const Board &b) const
    {
        return grid == b.grid;
    }

    vector<int> flatten()
    {
        vector<int> v;
        for (auto row : grid)
        {
            for (auto cell : row)
            {
                v.push_back(cell);
            }
        }

        return v;
    }

    static Board goal(int k)
    {
        Board b(k);
        int val = 1;
        for (int r = 0; r < k; r++)
        {
            for (int c = 0; c < k; c++)
            {
                if (k * k == val)
                {
                    b.grid[r][c] = 0;
                }
                else
                    b.grid[r][c] = val++;
            }
        }
        b.blankCol = k - 1;
        b.blankRow = k - 1;

        return b;
    }

    vector<Board> getNeighbours()
    {
        vector<Board> neighbours;
        int row[] = {-1, 1, 0, 0};
        int col[] = {0, 0, -1, 1};
        for (int i = 0; i < 4; i++)
        {
            int newBlankRow = blankRow + row[i];
            int newBlankCol = blankCol + col[i];

            if (newBlankRow < 0 || newBlankRow >= k || newBlankCol < 0 || newBlankCol >= k)
                continue;

            Board b = *this;
            swap(b.grid[blankRow][blankCol], b.grid[newBlankRow][newBlankCol]);
            b.blankCol = newBlankCol;
            b.blankRow = newBlankRow;

            neighbours.push_back(b);
        }

        return neighbours;
    }

    void print(ofstream& out)
    {
        for (auto row : grid)
        {
            for (auto cell : row)
            {
                out << setw(3) << cell;
            }
            out << "\n";
        }
        out<<"\n";
    }
};

class BoardHash
{   
    public:
    size_t operator()(const Board &b) const
    {
        size_t seed = 0;
        for (auto &row : b.grid)
            for (int v : row)
                seed ^= hash<int>()(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        return seed;
    }
};

bool isSolvable(Board &b)
{
    int k = b.k;
    vector<int> flat = b.flatten();

    int inversions = 0;
    for (int i = 0; i < flat.size(); i++)
    {
        for (int j = i + 1; j < flat.size(); j++)
        {
            if ((flat[i] != 0) && (flat[j] != 0) && (flat[i] > flat[j]))
            {
                inversions++;
            }
        }
    }

    if (k % 2 == 1)
    {
        return inversions % 2 == 0;
    }
    else
    {
        int blankRowFromBottom = k - b.blankRow;
        if (blankRowFromBottom % 2 == 0)
            return inversions % 2 == 1;
        else
            return inversions % 2 == 0;
    }
}

pair<int, int> targetPosition(int number, int k)
{
    if (number == 0)
        return {k - 1, k - 1};

    number--;
    return {number / k, number % k};
}

int hamming(Board &b)
{
    int hammingDistance = 0, k = b.k;
    for (int r = 0; r < k; r++)
    {
        for (int c = 0; c < k; c++)
        {
            int v = b.grid[r][c];
            if (v == 0)
                continue;
            pair<int, int> p = targetPosition(v, k);
            if (r != p.first || c != p.second)
                hammingDistance++;
        }
    }

    return hammingDistance;
}

int manhattan(Board &b)
{
    int manhattanDistance = 0, k = b.k;
    for (int r = 0; r < k; r++)
    {
        for (int c = 0; c < k; c++)
        {
            int v = b.grid[r][c];
            if (v == 0)
                continue;
            pair<int, int> p = targetPosition(v, k);
            manhattanDistance += abs(r - p.first) + abs(c - p.second);
        }
    }

    return manhattanDistance;
}

double euclidean(Board &b)
{
    double euclideanDistance = 0;
    int k = b.k;
    for (int r = 0; r < k; r++)
    {
        for (int c = 0; c < k; c++)
        {
            int v = b.grid[r][c];
            if (v == 0)
                continue;
            pair<int, int> p = targetPosition(v, k);
            double dr = r - p.first;
            double dc = c - p.second;

            euclideanDistance += sqrt(dr * dr + dc * dc);
        }
    }

    return euclideanDistance;
}

int linearConflict(Board &b)
{
    int k = b.k;
    int manhattanDistance = manhattan(b);

    for (int r = 0; r < k; r++)
    {
        for (int c1 = 0; c1 < k; c1++)
        {
            int v1 = b.grid[r][c1];
            if (v1 == 0)
                continue;
            pair<int, int> p1 = targetPosition(v1, k);
            if (p1.first != r)
                continue;

            for (int c2 = c1 + 1; c2 < k; c2++)
            {
                int v2 = b.grid[r][c2];
                if (v2 == 0)
                    continue;
                pair<int, int> p2 = targetPosition(v2, k);
                if (p2.first != r)
                    continue;

                if (p1.second > p2.second)
                    manhattanDistance += 2;
            }
        }
    }

    for (int c = 0; c < k; c++)
    {
        for (int r1 = 0; r1 < k; r1++)
        {
            int v1 = b.grid[r1][c];
            if (v1 == 0)
                continue;
            pair<int, int> p1 = targetPosition(v1, k);
            if (p1.second != c)
                continue;

            for (int r2 = r1 + 1; r2 < k; r2++)
            {
                int v2 = b.grid[r2][c];
                if (v2 == 0)
                    continue;
                pair<int, int> p2 = targetPosition(v2, k);
                if (p2.second != c)
                    continue;

                if (p1.first > p2.first)
                    manhattanDistance += 2;
            }
        }
    }

    return manhattanDistance;
}

int custom(Board &b)
{
    int distance = 0, k = b.k;

    for (int r = 0; r < k; r++)
    {
        for (int c = 0; c < k; c++)
        {
            int v = b.grid[r][c];
            if (v == 0)
                continue;
            
            pair<int, int> p = targetPosition(v, k);
            
            if (r != p.first)
                distance++;
                
            if (c != p.second)
                distance++;
        }
    }
    return distance;
}

double heuristic(Board &b, string heuristicType)
{
    if (heuristicType == "HAMMING")
        return hamming(b);
    else if (heuristicType == "MANHATTAN")
        return manhattan(b);
    else if (heuristicType == "EUCLIDEAN")
        return euclidean(b);
    else if (heuristicType == "LINEAR_CONFLICT")
        return linearConflict(b);
    else if (heuristicType == "CUSTOM")
        return custom(b);
    else return linearConflict(b);
}

class Node
{

public:
    Board board;
    int g;
    double f;
    Board prev;
    bool prevAvailable;

    bool operator>(const Node &n) const
    {
        return f > n.f;
    }
};

class result
{

public:
    bool solved;
    int cost;
    int nodesExplored;
    vector<Board> path;

    result()
    {
        solved = false;
        cost = 0;
        nodesExplored = 0;
        vector<Board> nodes;
        path = nodes;
    }
};

result aStar(Board &start, string heuristicType, double W = 1.0)
{
    Board goal = Board::goal(start.k);
    result r;

    if (start == goal)
    {
        r.solved = true;
        r.path.push_back(start);
        return r;
    }

    priority_queue<Node, vector<Node>, greater<Node>> pq;
    unordered_map<Board, int, BoardHash> visited;
    unordered_map<Board, pair<Board, bool>, BoardHash> parent;

    double h0 = heuristic(start, heuristicType);

    Node START;
    START.board = start;
    START.g = 0;
    START.f = h0 * W;
    START.prevAvailable = false;

    pq.push(START);
    visited[start] = 0;
    while (!pq.empty())
    {
        Node current = pq.top();
        pq.pop();
        r.nodesExplored++;

        auto it = visited.find(current.board);
        if (it != visited.end() && it->second < current.g)
            continue;

        if (current.prevAvailable)
            parent[current.board] = {current.prev, true};
        else
            parent[current.board] = {{}, false};

        if (current.board == goal)
        {
            r.solved = true;
            r.cost = current.g;

            Board b = goal;
            while (true)
            {
                r.path.push_back(b);
                pair<Board, bool> p = parent[b];
                if (!p.second)
                    break;
                b = p.first;
            }
            reverse(r.path.begin(), r.path.end());
            return r;
        }

        for (Board neighbour : current.board.getNeighbours())
        {
            int g = current.g + 1;
            auto x = visited.find(neighbour);
            if (x != visited.end() && x->second <= g)
                continue;

            visited[neighbour] = g;
            double h = heuristic(neighbour, heuristicType);
            pq.push({neighbour, g, g + W * h, current.board, true});
        }
    }

    return r;
}

Board inputBoard(istream& in)
{

    int k;
    in >> k;
    Board b(k);

    for (int r = 0; r < k; r++)
        for (int c = 0; c < k; c++)
        {

            in >> b.grid[r][c];

            if (b.grid[r][c] == 0)
            {
                b.blankRow = r;
                b.blankCol = c;
            }
        }

    return b;
}

void weightedMetrics(Board &start, ofstream& out)
{
    vector<double> weights = {1.0, 1.2, 2.0, 5.0};
    string ht = "LINEAR_CONFLICT";

    out << "\n=== Weighted A* Metrics (heuristic: " << ht << ") ===\n";
    out << left << setw(8) << "W"
         << setw(18) << "Nodes Explored"
         << setw(16) << "Solution Cost" << "\n";
    out << string(42, '-') << "\n";

    for (double W : weights)
    {
        result r = aStar(start, ht, W);
        out << left << setw(8) << W
             << setw(18) << r.nodesExplored
             << setw(16) << (r.solved ? to_string(r.cost) : "N/A") << "\n";
    }
    out << "\n";
}

int main()
{   

    ifstream in("input.txt");
    ofstream out("output.txt");


    if (solvePuzzle)
    {
        int hc;

        if (!in)
        {
            out << "File open failed\n";
            return 1;
        }

        hc = 4;

        string ht;

        if (hc == 1)
        {
            ht = "HAMMING";
        }
        else if (hc == 2)
        {
            ht = "MANHATTAN";
        }
        else if (hc == 3)
        {
            ht = "EUCLIDEAN";
        }
        else if (hc == 4)
        {
            ht = "LINEAR_CONFLICT";
        }
        else if (hc == 5)
        {
          ht = "CUSTOM";
        }
        else 
        {
            out<<"invalid input...proceeding with Linear Conflict";

            ht = "LINEAR_CONFLICT";
        }

        Board start = inputBoard(in);

        if (!isSolvable(start))
        {
            out << "\nUnsolvable puzzle\n";
            return 0;
        }

        out << "\nSolving with " << ht << "...\n\n";
        result res = aStar(start, ht);

        out << "Minimum number of moves = " << res.cost << "\n\n";
        for (auto &b : res.path)
            b.print(out);
        out << "Nodes explored: " << res.nodesExplored << "\n";
    }
    else
    {
        Board start = inputBoard(in);
        for (int r=0; r<start.k; r++)
        {
            for (int c=0; c<start.k; c++)
            {
                cout<<start.grid[r][c]<<" ";

            }
            cout<<endl;
        }

        if (!isSolvable(start))
        {
            out << "\nUnsolvable puzzle\n";
            return 0;
        }

        weightedMetrics(start, out);
    }

    return 0;
}
