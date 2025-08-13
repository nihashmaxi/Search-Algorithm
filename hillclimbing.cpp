#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX_PATH_LEN = 100;

struct Graph {
    int vert;
    vector<vector<int>> adj;

    Graph(int V) : vert(V), adj(V) {}

    void addEdge(int n1, int n2) {
        adj[n1].push_back(n2);
        adj[n2].push_back(n1);
    }
};

int heuristic[100] = {0, 7, 6, 7, 5, 4, 0};
bool goalFound = false;

void printPath(const vector<int>& path) {
    for (int node : path) {
        cout << node << "(heu=" << heuristic[node] << ") ";
    }
    cout << "\n";
}

bool isInPath(const vector<int>& path, int node) {
    return find(path.begin(), path.end(), node) != path.end();
}

bool heuristicCompare(int a, int b) {
    if (heuristic[a] != heuristic[b])
        return heuristic[a] < heuristic[b];
    return a < b;
}

void HillClimbingSearch(const Graph& graph, int currnode, int goal, vector<int> path) {
    if (goalFound) return;

    path.push_back(currnode);
    printPath(path);

    if (currnode == goal) {
        goalFound = true;
        return;
    }

    vector<int> nodesAtLevel;
    for (int neighbor : graph.adj[currnode]) {
        if (!isInPath(path, neighbor)) {
            nodesAtLevel.push_back(neighbor);
        }
    }

    sort(nodesAtLevel.begin(), nodesAtLevel.end(), heuristicCompare);

    if (!nodesAtLevel.empty()) {
        HillClimbingSearch(graph, nodesAtLevel[0], goal, path);
    }
}

int main() {
    Graph graph(7);

    graph.addEdge(0, 2);
    graph.addEdge(0, 1);
    graph.addEdge(1, 4);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 5);
    graph.addEdge(4, 6);

    cout << "Hill Climbing Algorithm:\n";
    HillClimbingSearch(graph, 0, 6, {});

    return 0;
}
