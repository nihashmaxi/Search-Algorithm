#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

#define MAX_PATH_LEN 100

struct Graph {
    int vert;
    std::vector<std::vector<int>> adj;
    Graph(int V) : vert(V), adj(V) {}
};

void newEdge(Graph &graph, int n1, int n2) {
    graph.adj[n1].push_back(n2);
    graph.adj[n2].push_back(n1);
}

int heuristic[100] = {0, 7, 6, 7, 5, 4, 0};
bool visited[100] = {false};

void printPath(const std::vector<int> &path) {
    for (int node : path) {
        std::cout << node << "(heu = " << heuristic[node] << ") ";
    }
    std::cout << "\n";
}

bool isInPath(const std::vector<int> &path, int node) {
    return std::find(path.begin(), path.end(), node) != path.end();
}

void beamSearch(Graph &graph, int start, int goal) {
    std::queue<std::vector<int>> q;
    q.push({start});

    bool reachedGoal = false;
    int level = 0;

    while (!q.empty() && !reachedGoal) {
        int nodesInLevel = q.size();

        for (int i = 0; i < nodesInLevel; i++) {
            std::vector<int> curr = q.front();
            q.pop();

            int last = curr.back();
            printPath(curr);

            if (last == goal) {
                reachedGoal = true;
                return;
            }

            std::vector<int> neighbours;
            for (int neigh : graph.adj[last]) {
                if (!isInPath(curr, neigh) && !visited[neigh]) {
                    visited[neigh] = true;
                    neighbours.push_back(neigh);
                }
            }

            if (!neighbours.empty()) {
                std::sort(neighbours.begin(), neighbours.end(),
                          [](int a, int b) {
                              if (heuristic[a] != heuristic[b])
                                  return heuristic[a] < heuristic[b];
                              return a < b;
                          });
            }

            for (int neigh : neighbours) {
                std::vector<int> newPath = curr;
                newPath.push_back(neigh);
                q.push(newPath);
            }
        }
        level++;
    }
}

int main() {
    int V = 7;
    Graph graph(V);

    newEdge(graph, 0, 2);
    newEdge(graph, 0, 1);
    newEdge(graph, 1, 4);
    newEdge(graph, 1, 2);
    newEdge(graph, 2, 3);
    newEdge(graph, 3, 5);
    newEdge(graph, 4, 6);

    std::cout << "Beam Search + History Algorithm:\n";
    beamSearch(graph, 0, 6);

    return 0;
}
