#include <iostream>
#include <vector>
#include <algorithm>

#define MAX_PATH_LEN 100

struct NodeList {
    int node;
    NodeList* next;
    NodeList(int n) : node(n), next(nullptr) {}
};

struct Graph {
    int vert;
    std::vector<NodeList*> array;
    Graph(int V) : vert(V), array(V, nullptr) {}
};

void addEdge(Graph& graph, int n1, int n2) {
    NodeList* newNode = new NodeList(n2);
    newNode->next = graph.array[n1];
    graph.array[n1] = newNode;

    newNode = new NodeList(n1);
    newNode->next = graph.array[n2];
    graph.array[n2] = newNode;
}

bool isInPath(const std::vector<int>& path, int node) {
    return std::find(path.begin(), path.end(), node) != path.end();
}

void printPath(const std::vector<int>& path) {
    for (int n : path) {
        std::cout << n << " ";
    }
    std::cout << "\n";
}

bool goalFound = false;

void dfs(Graph& graph, int currNode, int goal, std::vector<int>& path) {
    path.push_back(currNode);
    printPath(path);

    if (currNode == goal) {
        goalFound = true;
        return;
    }

    NodeList* temp = graph.array[currNode];
    while (temp && !goalFound) {
        if (!isInPath(path, temp->node)) {
            dfs(graph, temp->node, goal, path);
        }
        temp = temp->next;
    }

    path.pop_back();
}

int main() {
    Graph graph(7);
    std::vector<int> path;

    addEdge(graph, 0, 2);
    addEdge(graph, 0, 1);
    addEdge(graph, 1, 4);
    addEdge(graph, 1, 2);
    addEdge(graph, 2, 3);
    addEdge(graph, 3, 5);
    addEdge(graph, 4, 6);

    dfs(graph, 0, 6, path);

    return 0;
}
