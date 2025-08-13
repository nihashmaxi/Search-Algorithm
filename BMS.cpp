#include <iostream>
#include <vector>
#include <memory>

struct NodeList {
    int node;
    std::shared_ptr<NodeList> next;
    NodeList(int n) : node(n), next(nullptr) {}
};

struct Graph {
    int vert;
    std::vector<std::shared_ptr<NodeList>> array;
    Graph(int V) : vert(V), array(V, nullptr) {}
};

void addEdge(Graph& graph, int n1, int n2) {
    auto curNode = std::make_shared<NodeList>(n2);
    curNode->next = graph.array[n1];
    graph.array[n1] = curNode;

    curNode = std::make_shared<NodeList>(n1);
    curNode->next = graph.array[n2];
    graph.array[n2] = curNode;
}

void printPath(const std::vector<int>& path) {
    for (int node : path) {
        std::cout << node << " ";
    }
    std::cout << "\n";
}

void bmsSearch(Graph& graph, int goal, int curr, std::vector<int>& path, std::vector<bool>& visited) {
    path.push_back(curr);

    if (curr == goal) {
        std::cout << "The Path is: ";
        printPath(path);
        path.pop_back();
        return;
    }

    auto temp = graph.array[curr];
    while (temp) {
        if (!visited[temp->node]) {
            visited[temp->node] = true;
            std::cout << "Visiting node " << temp->node << "\n";
            bmsSearch(graph, goal, temp->node, path, visited);
            visited[temp->node] = false;
        }
        temp = temp->next;
    }

    path.pop_back();
}

void bmsProcedure(Graph& graph, int start, int goal) {
    std::vector<int> path;
    std::vector<bool> visited(graph.vert, false);

    visited[start] = true;
    std::cout << "Paths:\n";
    bmsSearch(graph, goal, start, path, visited);
}

int main() {
    int V = 7;
    Graph graph(V);

    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 2);
    addEdge(graph, 1, 4);
    addEdge(graph, 2, 3);
    addEdge(graph, 3, 5);
    addEdge(graph, 4, 6);

    bmsProcedure(graph, 0, 6);

    return 0;
}
