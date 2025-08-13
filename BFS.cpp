#include <iostream>
#include <vector>
#include <queue>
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

void bfs(Graph& graph, int start, int goal) {
    std::queue<std::vector<int>> q;
    q.push({start});
    bool reachedGoal = false;
    int level = 0;

    std::cout << "BFS paths:\n";

    while (!q.empty() && !reachedGoal) {
        int nodesInLevel = q.size();
        std::cout << "Level " << level << ":\n";

        for (int i = 0; i < nodesInLevel; i++) {
            std::vector<int> path = q.front();
            q.pop();

            for (int node : path) {
                std::cout << node << " ";
            }
            std::cout << "\n";

            int last = path.back();
            if (last == goal) {
                reachedGoal = true;
                return;
            }

            NodeList* temp = graph.array[last];
            while (temp) {
                if (!isInPath(path, temp->node)) {
                    std::vector<int> newPath = path;
                    newPath.push_back(temp->node);
                    q.push(newPath);
                }
                temp = temp->next;
            }
        }
        level++;
    }
}

int main() {
    Graph graph(7);

    addEdge(graph, 0, 2);
    addEdge(graph, 0, 1);
    addEdge(graph, 1, 4);
    addEdge(graph, 1, 2);
    addEdge(graph, 2, 3);
    addEdge(graph, 3, 5);
    addEdge(graph, 4, 6);

    bfs(graph, 0, 6);

    return 0;
}
