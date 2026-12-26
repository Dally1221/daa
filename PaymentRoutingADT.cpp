#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>
#include <functional>
#include <utility>
using namespace std;

const int N = 5, INF = 99999;
const int S = 0, A = 1, B = 2, C = 3, D = 4;
const string name = "SABCD";

struct Edge {
    int to, cost;
};

class Graph {
private:
    vector<Edge> adj[N];
    vector<pair<int, string>> routes; // (cost, path)

public:
    void addEdge(int u, int v, int cost) {
        adj[u].push_back({v, cost});
    }

    void display() {
        cout << "\nAdjacency List\n";
        for (int i = 0; i < N; i++) {
            cout << name[i] << " -> ";
            for (Edge e : adj[i])
                cout << "(" << name[e.to] << "," << e.cost << ") ";
            cout << endl;
        }
    }

    // Print the parent first so the path starts at the source.
    void printPath(int parent[], int v) {
        if (v == -1) return;
        printPath(parent, parent[v]);
        cout << name[v] << " ";
    }

    // BFS visits nodes in increasing order of hop count.
    bool BFS(int src, int dest) {
        bool visited[N] = {};
        int parent[N], hops[N] = {};
        queue<int> q;
        visited[src] = true;
        parent[src] = -1;
        q.push(src);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (u == dest) break;
            for (Edge e : adj[u]) {
                int v = e.to;
                if (!visited[v]) {
                    visited[v] = true;
                    parent[v] = u;
                    hops[v] = hops[u] + 1;
                    q.push(v);
                }
            }
        }
        if (!visited[dest]) {
            cout << "\nNo route available\n";
            return false;
        }
        cout << "\nBFS Route: ";
        printPath(parent, dest);
        cout << "\nMinimum Hops: " << hops[dest] << endl;
        return true;
    }

    // Each recursive call gets its own copy of the current path.
    void DFS(int u, int dest, string path, int cost) {
        if (path.empty()) routes.clear();
        path += name[u];
        if (u == dest) {
            routes.push_back({cost, path});
            cout << path << " Cost: " << cost << endl;
            return;
        }
        for (Edge e : adj[u]) {
            int v = e.to;
            if (path.find(name[v]) == string::npos)
                DFS(v, dest, path, cost + e.cost);
        }
    }

    // Dijkstra requires non-negative edge costs.
    void Dijkstra(int src, int dest) {
        int dist[N], parent[N];
        for (int i = 0; i < N; i++) {
            dist[i] = INF;
            parent[i] = -1;
        }
        // The minimum-cost pair comes out first.
        using State = pair<int, int>; // (cost, node)
        priority_queue<State, vector<State>, greater<State>> pq;
        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            int cost = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            if (cost > dist[u]) continue;
            if (u == dest) break;

            for (Edge e : adj[u]) {
                int v = e.to;
                int w = e.cost;
                // Relax the edge if this route is cheaper.
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
        if (dist[dest] == INF) {
            cout << "\nPayment Failed\n";
            return;
        }
        cout << "\nOptimal Route: ";
        printPath(parent, dest);
        cout << "\nMinimum Cost: " << dist[dest] << endl;
    }

    // Scan the saved DFS routes from cheapest to most expensive.
    bool backup(string failed) {
        sort(routes.begin(), routes.end());
        for (const auto& route : routes) {
            string path = route.second;
            if (path.find_first_of(failed) == string::npos) {
                cout << "\nSelected Route: " << path << endl;
                cout << "Cost: " << route.first << endl;
                return true;
            }
        }
        cout << "\nPayment Failed\nNo available route\n";
        return false;
    }
};

struct Gateway {
    char id;
    double success;
    int time; // milliseconds
};

class GatewayADT {
private:
    // Keep the original records in ID order for binary search.
    Gateway g[3] = {{'A', 98.2, 150}, {'B', 99.5, 220}, {'C', 98.2, 90}};
    Gateway ranked[3];

public:
    GatewayADT() {
        for (int i = 0; i < 3; i++)
            ranked[i] = g[i];
    }

    bool better(Gateway a, Gateway b) {
        if (a.success == b.success) return a.time < b.time;
        return a.success > b.success;
    }

    void merge(int low, int mid, int high) {
        Gateway temp[3];
        int i = low, j = mid + 1, k = low;
        while (i <= mid && j <= high) {
            if (better(ranked[i], ranked[j]))
                temp[k++] = ranked[i++];
            else
                temp[k++] = ranked[j++];
        }
        while (i <= mid) temp[k++] = ranked[i++];
        while (j <= high) temp[k++] = ranked[j++];
        for (int p = low; p <= high; p++)
            ranked[p] = temp[p];
    }

    void mergeSort(int low, int high) {
        if (low >= high) return;
        int mid = (low + high) / 2;
        mergeSort(low, mid);
        mergeSort(mid + 1, high);
        merge(low, mid, high);
    }

    void display() {
        cout << "\nGateway Ranking\nID\tSuccess\tTime\n";
        for (Gateway item : ranked)
            cout << item.id << "\t" << item.success << "%\t"
                 << item.time << "ms\n";
    }

    void binarySearch(char key) {
        int low = 0, high = 2;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (g[mid].id == key) {
                cout << "\nGateway Found\nID: " << g[mid].id << endl;
                cout << "Success Rate: " << g[mid].success << "%\n";
                cout << "Response Time: " << g[mid].time << "ms\n";
                return;
            }
            if (g[mid].id < key) low = mid + 1;
            else high = mid - 1;
        }
        cout << "\nGateway Not Found\n";
    }
};

int main() {
    Graph graph;
    GatewayADT gateway;

    graph.addEdge(S, A, 4);
    graph.addEdge(S, B, 2);
    graph.addEdge(B, A, 1);
    graph.addEdge(A, D, 7);
    graph.addEdge(B, C, 8);
    graph.addEdge(C, D, 3);

    cout << "OPTIMAL PAYMENT ROUTING SYSTEM\n";
    graph.display();
    if (!graph.BFS(S, D)) return 0;

    cout << "\nAll Possible Routes\n";
    graph.DFS(S, D, "", 0);
    graph.Dijkstra(S, D);

    string failed;
    cout << "\nEnter failed gateways (A, B, C, AB, etc. or 0 for none): ";
    if (!(cin >> failed)) return 0;
    if (failed != "0") {
        if (failed.find_first_not_of("ABC") != string::npos) {
            cout << "Invalid gateway ID\n";
            return 1;
        }
        if (!graph.backup(failed)) return 0;
    }

    gateway.mergeSort(0, 2);
    gateway.display();
    char key;
    cout << "\nEnter Gateway ID to Search: ";
    if (cin >> key) gateway.binarySearch(key);
    return 0;
}
