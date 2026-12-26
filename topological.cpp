#include <iostream>
using namespace std;

const int MAX_VERTICES = 100;

class Graph {
private:
    int vertices;
    int adjacency[MAX_VERTICES][MAX_VERTICES];
    int state[MAX_VERTICES];
    int stack[MAX_VERTICES];
    int top;

    bool dfs(int u) {
        state[u] = 1; // currently being visited

        for (int v = 0; v < vertices; v++) {
            if (adjacency[u][v]) {
                if (state[v] == 1) return false; // cycle found
                if (state[v] == 0 && !dfs(v)) return false;
            }
        }

        state[u] = 2;
        stack[++top] = u;
        return true;
    }

public:
    Graph(int count) {
        vertices = count;
        top = -1;
        for (int i = 0; i < MAX_VERTICES; i++) {
            state[i] = 0;
            for (int j = 0; j < MAX_VERTICES; j++)
                adjacency[i][j] = 0;
        }
    }

    void addEdge(int from, int to) {
        if (from >= 0 && from < vertices && to >= 0 && to < vertices)
            adjacency[from][to] = 1;
    }

    bool topologicalSort() {
        for (int i = 0; i < vertices; i++) state[i] = 0;
        top = -1;

        for (int i = 0; i < vertices; i++)
            if (state[i] == 0 && !dfs(i))
                return false;

        cout << "Topological order: ";
        while (top >= 0) cout << stack[top--] << " ";
        cout << '\n';
        return true;
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    if (V < 1 || V > MAX_VERTICES || E < 0) {
        cout << "Invalid graph size.\n";
        return 0;
    }

    Graph graph(V);
    cout << "Enter directed edges (source destination), vertices numbered 0 to "
         << V - 1 << ":\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        graph.addEdge(u, v);
    }

    if (!graph.topologicalSort())
        cout << "Cycle detected. Topological ordering is not possible.\n";
    return 0;
}
