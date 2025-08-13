#include <iostream>
#include <vector>
#include <memory>

constexpr int MAX_PATH_LEN = 100;

struct Node {
    int node;
    int cost;
    Node* next;

    Node(int n, int c) : node(n), cost(c), next(nullptr) {}
};

class Graph {
public:
    int vert;
    std::vector<Node*> array;

    Graph(int V) : vert(V), array(V, nullptr) {}

    ~Graph() {
        for (auto head : array) {
            while (head) {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
        }
    }

    void addEdge(int n1, int n2, int cost) {
        Node* curNode = new Node(n2, cost);
        curNode->next = array[n1];
        array[n1] = curNode;

        curNode = new Node(n1, cost);
        curNode->next = array[n2];
        array[n2] = curNode;
    }
};

bool isInPath(const std::vector<int>& path, int node) {
    for (int p : path) {
        if (p == node) return true;
    }
    return false;
}

void printPath(const std::vector<int>& path, int cost) {
    for (int p : path) {
        std::cout << p << " ";
    }
    std::cout << "| Cost: " << cost << "\n";
}

void OracleSearch(Graph& graph, int currnode, int goal, std::vector<int>& path, int totalCost) {
    path.push_back(currnode);

    if (currnode == goal) {
        std::cout << "The Ground Truth:\n";
        printPath(path, totalCost);
    } else {
        printPath(path, totalCost);
    }

    for (Node* temp = graph.array[currnode]; temp; temp = temp->next) {
        if (!isInPath(path, temp->node)) {
            OracleSearch(graph, temp->node, goal, path, totalCost + temp->cost);
        }
    }

    path.pop_back(); // backtrack
}

int main() {
    int V = 7;
    Graph graph(V);
    std::vector<int> path;

    graph.addEdge(0, 2, 5);
    graph.addEdge(0, 1, 3);
    graph.addEdge(1, 4, 3);
    graph.addEdge(1, 2, 4);
    graph.addEdge(2, 3, 5);
    graph.addEdge(3, 5, 6);
    graph.addEdge(4, 6, 5);

    OracleSearch(graph, 0, 6, path, 0);

    return 0;
}