#include <iostream>
#include <vector>
#include <list>

#define MAX_PATH_LEN 100

using namespace std;

struct Graph {
    int vert;
    vector<list<int>> adjList;

    Graph(int V) : vert(V), adjList(V) {}

    void addEdge(int n1, int n2) {
        adjList[n1].push_back(n2);
        adjList[n2].push_back(n1);
    }
};

bool goalFound = false;
vector<bool> visited;

bool isInPath(const vector<int>& path, int node) {
    for (int p : path) {
        if (p == node) return true;
    }
    return false;
}

void printPath(const vector<int>& path) {
    for (int p : path) {
        cout << p << " ";
    }
    cout << "\n";
}

void dfSearch(Graph& graph, int currnode, int goal, vector<int>& path) {
    path.push_back(currnode);
    printPath(path);

    if (currnode == goal) {
        goalFound = true;
        return;
    }

    for (int neighbor : graph.adjList[currnode]) {
        if (!isInPath(path, neighbor) && !visited[neighbor]) {
            visited[neighbor] = true;
            dfSearch(graph, neighbor, goal, path);
            if (goalFound) return; // Stop recursion if found
        }
    }
    path.pop_back(); // backtrack
}

int main() {
    int V = 7;
    Graph graph(V);
    vector<int> path;
    visited.assign(V, false);

    graph.addEdge(0, 2);
    graph.addEdge(0, 1);
    graph.addEdge(1, 4);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 5);
    graph.addEdge(4, 6);

    visited[0] = true;
    dfSearch(graph, 0, 6, path);

    return 0;
}
