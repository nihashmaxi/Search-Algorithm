#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

constexpr int MAX_PATH_LEN = 100;

class Graph {
public:
    int vert;
    std::vector<std::vector<int>> adj;

    Graph(int V) : vert(V), adj(V) {}

    void addEdge(int n1, int n2) {
        adj[n1].push_back(n2);
        adj[n2].push_back(n1);
    }
};

struct Path {
    std::vector<int> nodes;
};

bool isInPath(const std::vector<int>& path, int node) {
    return std::find(path.begin(), path.end(), node) != path.end();
}

void printPath(const std::vector<int>& path) {
    for (int node : path) {
        std::cout << node << " ";
    }
    std::cout << "\n";
}

void bfsDfsCombSearch(Graph& graph, int start, int goal) {
    std::queue<Path> q;
    std::vector<bool> visited(graph.vert, false);

    q.push({{start}});

    while (!q.empty()) {
        int levelSize = q.size();
        std::vector<int> levelNodes;

        // Collect last nodes in paths
        std::queue<Path> tempQ = q; 
        while (!tempQ.empty()) {
            levelNodes.push_back(tempQ.front().nodes.back());
            tempQ.pop();
        }

        // Sort lexicographically
        std::sort(levelNodes.begin(), levelNodes.end());

        for (int currnode : levelNodes) {
            // Traverse queue for paths ending with currnode
            int n = q.size();
            for (int i = 0; i < n; i++) {
                Path path = q.front();
                q.pop();

                if (path.nodes.back() == currnode) {
                    printPath(path.nodes);

                    if (currnode == goal) {
                        return;
                    }

                    for (int neighbor : graph.adj[currnode]) {
                        if (!isInPath(path.nodes, neighbor) && !visited[neighbor]) {
                            visited[neighbor] = true;
                            Path newPath = path;
                            newPath.nodes.push_back(neighbor);
                            q.push(newPath);
                        }
                    }
                } else {
                    q.push(path);
                }
            }
        }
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

    std::cout << "BFS-DFS Algorithm:\n";
    bfsDfsCombSearch(graph, 0, 6);

    return 0;
}