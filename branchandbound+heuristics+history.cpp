#include <iostream>
#include <vector>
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

// Function to check if node is already in path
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

void BranchAndBoundWithHeuristicsAndHistory(Graph& graph, int start, int goal, const std::vector<int>& heuristics) {
    std::vector<PathNode> queue;
    std::vector<int> visited(graph.vert, 0);

    // Initialize start node
    queue.push_back({{start}, 0, heuristics[start]});

    while (!queue.empty()) {
        // Sort queue by f(n) ascending
        std::sort(queue.begin(), queue.end(), [](const PathNode& a, const PathNode& b) {
            return a.f < b.f;
        });

        int level = queue.size();
        std::cout << "Level has " << level << " nodes:\n";

        // Process all nodes in this "level"
        for (int i = 0; i < level; i++) {
            PathNode current = queue.front();
            queue.erase(queue.begin()); // dequeue

            printPath(current);

            int last = current.path.back();
            if (last == goal) {
                std::cout << "The goal is found!\n";
                return;
            }

            // Expand neighbors
            for (auto& edge : graph.adj[last]) {
                if (!isInPath(current.path, edge.to) && !visited[edge.to]) {
                    visited[edge.to] = 1;
                    PathNode newPath = current;
                    newPath.path.push_back(edge.to);
                    newPath.cost += edge.cost;
                    newPath.f = newPath.cost + heuristics[edge.to];
                    queue.push_back(newPath);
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

    std::cout << "BandBHeuristicswithHistory:\n";
    BranchAndBoundWithHeuristicsAndHistory(graph, 0, 6, heuristics);

    return 0;
}