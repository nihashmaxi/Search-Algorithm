#include <iostream>
#include <vector>
#include <algorithm>

#define MAX_PATH_LEN 100

struct Graph {
    int vert;
    std::vector<std::vector<int>> adj;
    Graph(int V) : vert(V), adj(V) {}
};

void newEdge(Graph &graph, int n1, int n2) {
    graph.adj[n1].push_back(n2);
    graph.adj[n2].push_back(n1);
}

int heuristic[100] = {0, 7, 6, 7, 5, 4, 0};
bool goalFound = false;
bool visited[100] = {false};

void printPath(const std::vector<int> &path) {
    for (int node : path) {
        std::cout << node << "(heu = " << heuristic[node] << ") ";
    }
    std::cout << "\n";
}

bool isInPath(const std::vector<int> &path, int node) {
    return std::find(path.begin(), path.end(), node) != path.end();
}

void HillClimbingSearch(Graph &graph, int currnode, int goal, std::vector<int> path) {
    if (goalFound) return;

    path.push_back(currnode);
    printPath(path);

    if (currnode == goal) {
        goalFound = true;
        return;
    }

    std::vector<int> neighbours;
    for (int neigh : graph.adj[currnode]) {
        if (!isInPath(path, neigh) && !visited[neigh]) {
            visited[neigh] = true;
            neighbours.push_back(neigh);
        }
    }

    if (!neighbours.empty()) {
        std::sort(neighbours.begin(), neighbours.end(), [](int a, int b) {
            if (heuristic[a] != heuristic[b]) return heuristic[a] < heuristic[b];
            return a < b;
        });
    }

    // Hill climbing picks only the best neighbour
    if (!neighbours.empty()) {
        HillClimbingSearch(graph, neighbours[0], goal, path);
    }
}

int main() {
    int V = 7;
    Graph graph(V);

    newEdge(graph, 0, 2);
    newEdge(graph, 0, 1);
    newEdge(graph, 1, 4);
    newEdge(graph, 1, 2);
    newEdge(graph, 2, 3);
    newEdge(graph, 3, 5);
    newEdge(graph, 4, 6);

    std::cout << "Hill Climbing Algorithm:\n";
    HillClimbingSearch(graph, 0, 6, {});

    if (!goalFound) {
        std::cout << "The optimal solution has not been reached!\n";
    }

    return 0;
}
