#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

struct Edge {
    int to;
    int cost;
};

struct Graph {
    int vert;
    std::vector<std::vector<Edge>> adj;
    Graph(int V) : vert(V), adj(V) {}
};

void addEdge(Graph& graph, int n1, int n2, int cost) {
    graph.adj[n1].push_back({n2, cost});
    graph.adj[n2].push_back({n1, cost});
}

struct PathNode {
    std::vector<int> path;
    int cost;
    int f; // f(n) = g(n) + h(n)
};

// Min-heap comparator
struct ComparePath {
    bool operator()(const PathNode& a, const PathNode& b) const {
        return a.f > b.f; // smallest f first
    }
};

bool isInPath(const std::vector<int>& path, int node) {
    return std::find(path.begin(), path.end(), node) != path.end();
}

void printPath(const PathNode& val) {
    std::cout << "Path: ";
    for (int p : val.path) {
        std::cout << p << " ";
    }
    std::cout << "| cost: " << val.cost << " | f(n): " << val.f << "\n";
}

void BranchAndBoundWithHeuristics(Graph& graph, int start, int goal, const std::vector<int>& heuristics) {
    std::priority_queue<PathNode, std::vector<PathNode>, ComparePath> pq;
    pq.push({{start}, 0, heuristics[start]});

    while (!pq.empty()) {
        int levelSize = pq.size();
        std::cout << "Level has " << levelSize << " nodes:\n";

        for (int i = 0; i < levelSize; i++) {
            PathNode current = pq.top();
            pq.pop();

            printPath(current);
            int last = current.path.back();

            if (last == goal) {
                std::cout << "The goal is found!\n";
                return;
            }

            for (const auto& edge : graph.adj[last]) {
                if (!isInPath(current.path, edge.to)) {
                    PathNode newPath = current;
                    newPath.path.push_back(edge.to);
                    newPath.cost += edge.cost;
                    newPath.f = newPath.cost + heuristics[edge.to];
                    pq.push(newPath);
                }
            }
        }
    }

    std::cout << "Goal is not found\n";
}

int main() {
    int V = 7;
    Graph graph(V);

    std::vector<int> heuristics = {0, 7, 6, 7, 5, 4, 0};

    addEdge(graph, 0, 2, 5);
    addEdge(graph, 0, 1, 3);
    addEdge(graph, 1, 4, 3);
    addEdge(graph, 1, 2, 4);
    addEdge(graph, 2, 3, 5);
    addEdge(graph, 3, 5, 6);
    addEdge(graph, 4, 6, 5);

    std::cout << "BandBHeuristics:\n";
    BranchAndBoundWithHeuristics(graph, 0, 6, heuristics);

    return 0;
}