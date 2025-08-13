#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

struct Node {
    int vertex;
    int cost;
    Node* next;
    Node(int v, int c) : vertex(v), cost(c), next(nullptr) {}
};

struct Graph {
    int vert;
    std::vector<Node*> adj;
    Graph(int V) : vert(V), adj(V, nullptr) {}
};

void addEdge(Graph& graph, int n1, int n2, int cost) {
    Node* curNode = new Node(n2, cost);
    curNode->next = graph.adj[n1];
    graph.adj[n1] = curNode;

    curNode = new Node(n1, cost);
    curNode->next = graph.adj[n2];
    graph.adj[n2] = curNode;
}

struct PathNode {
    std::vector<int> path;
    int cost;
};

// Custom comparator for priority queue (min-heap based on cost)
struct ComparePath {
    bool operator()(const PathNode& a, const PathNode& b) {
        return a.cost > b.cost;
    }
};

bool isInPath(const std::vector<int>& path, int node) {
    return std::find(path.begin(), path.end(), node) != path.end();
}

void printPath(const std::vector<int>& path, int cost) {
    std::cout << "Path: ";
    for (int p : path) std::cout << p << " ";
    std::cout << "| Cost: " << cost << "\n";
}

void printAvailableNodes(std::priority_queue<PathNode, std::vector<PathNode>, ComparePath> pq) {
    std::cout << "Available Nodes:\n";
    while (!pq.empty()) {
        printPath(pq.top().path, pq.top().cost);
        pq.pop();
    }
    std::cout << "\n";
}

void BranchAndBound(Graph& graph, int start, int goal) {
    std::priority_queue<PathNode, std::vector<PathNode>, ComparePath> pq;

    pq.push({{start}, 0});

    while (!pq.empty()) {
        printAvailableNodes(pq);

        PathNode current = pq.top();
        pq.pop();
        int last = current.path.back();

        printPath(current.path, current.cost);

        if (last == goal) {
            return; // Found goal
        }

        for (Node* tmp = graph.adj[last]; tmp; tmp = tmp->next) {
            if (!isInPath(current.path, tmp->vertex)) {
                PathNode newPath = current;
                newPath.path.push_back(tmp->vertex);
                newPath.cost += tmp->cost;
                pq.push(newPath);
            }
        }
    }
}

int main() {
    int V = 7;
    Graph graph(V);

    addEdge(graph, 0, 2, 5);
    addEdge(graph, 0, 1, 3);
    addEdge(graph, 1, 4, 3);
    addEdge(graph, 1, 2, 4);
    addEdge(graph, 2, 3, 5);
    addEdge(graph, 3, 5, 6);
    addEdge(graph, 4, 6, 5);

    std::cout << "Beam Search + History Algorithm:\n";
    BranchAndBound(graph, 0, 6);

    return 0;
}
