#include <iostream>
#include <vector>
#include <list>
#include <queue>

using namespace std;

#define MAX_PATH_LEN 100

struct Graph {
    int vert;
    vector<list<int>> adjList;

    Graph(int V) : vert(V), adjList(V) {}

    void addEdge(int n1, int n2) {
        adjList[n1].push_back(n2);
        adjList[n2].push_back(n1);
    }
};

bool isInPath(const vector<int>& path, int node) {
    for (int p : path) {
        if (p == node) return true;
    }
    return false;
}

void bfSearchWithHistory(Graph& graph, int start, int goal) {
    queue<vector<int>> q;
    vector<bool> visited(graph.vert, false);

    q.push({start});
    int level = 0;
    bool reachedGoal = false;

    cout << "BFS paths:\n";

    while (!q.empty() && !reachedGoal) {
        int nodesInLevel = q.size();
        cout << "Level " << level << ":\n";

        for (int i = 0; i < nodesInLevel; i++) {
            vector<int> currPath = q.front();
            q.pop();

            int last = currPath.back();

            for (int node : currPath)
                cout << node << " ";
            cout << "\n";

            if (last == goal) {
                reachedGoal = true;
                return;
            }

            if (!visited[last]) {
                visited[last] = true;
                for (int neighbor : graph.adjList[last]) {
                    if (!isInPath(currPath, neighbor)) {
                        vector<int> newPath = currPath;
                        newPath.push_back(neighbor);
                        q.push(newPath);
                    }
                }
            }
        }
        level++;
    }
}

int main() {
    int V = 7;
    Graph graph(V);

    graph.addEdge(0, 2);
    graph.addEdge(0, 1);
    graph.addEdge(1, 4);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 5);
    graph.addEdge(4, 6);

    bfSearchWithHistory(graph, 0, 6);

    return 0;
}
