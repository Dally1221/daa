#include <iostream>
#include <climits>
using namespace std;

const int MAX_CITIES = 12;

class TSP {
private:
    int n;
    int cost[MAX_CITIES][MAX_CITIES];
    int minimumEdge[MAX_CITIES];
    bool visited[MAX_CITIES];
    int path[MAX_CITIES];
    int bestPath[MAX_CITIES];
    int bestCost;
    long long nodesExplored;

    void branchAndBound(int current, int currentCost, int remainingBound, int depth) {
        nodesExplored++;

        if (depth == n) {
            int totalCost = currentCost + cost[current][0];
            if (totalCost < bestCost) {
                bestCost = totalCost;
                for (int i = 0; i < n; i++) bestPath[i] = path[i];
            }
            return;
        }

        for (int next = 1; next < n; next++) {
            if (!visited[next]) {
                int newCost = currentCost + cost[current][next];
                int newBound = remainingBound - minimumEdge[current];

                if (newCost + newBound >= bestCost) continue;

                visited[next] = true;
                path[depth] = next;
                branchAndBound(next, newCost, newBound, depth + 1);
                visited[next] = false;
            }
        }
    }

public:
    TSP(int cities) {
        n = cities;
        bestCost = INT_MAX;
        nodesExplored = 0;
        for (int i = 0; i < MAX_CITIES; i++) {
            minimumEdge[i] = INT_MAX;
            visited[i] = false;
            path[i] = 0;
            bestPath[i] = 0;
            for (int j = 0; j < MAX_CITIES; j++) cost[i][j] = 0;
        }
    }

    void readCostMatrix() {
        cout << "Enter the cost matrix (0 on diagonal):\n";
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                cin >> cost[i][j];
    }

    void solve() {
        if (n == 1) {
            bestCost = 0;
            bestPath[0] = 0;
            return;
        }

        int initialBound = 0;
        for (int i = 0; i < n; i++) {
            minimumEdge[i] = INT_MAX;
            for (int j = 0; j < n; j++)
                if (i != j && cost[i][j] < minimumEdge[i])
                    minimumEdge[i] = cost[i][j];

            if (minimumEdge[i] == INT_MAX) {
                cout << "No complete tour exists.\n";
                return;
            }
            initialBound += minimumEdge[i];
        }

        visited[0] = true;
        path[0] = 0;
        branchAndBound(0, 0, initialBound, 1);
    }

    void displayResult() const {
        if (bestCost == INT_MAX) {
            cout << "No complete tour exists.\n";
            return;
        }

        cout << "Optimal tour: ";
        for (int i = 0; i < n; i++) cout << bestPath[i] << " -> ";
        cout << "0\n";
        cout << "Minimum tour cost = " << bestCost << '\n';
        cout << "Nodes explored = " << nodesExplored << '\n';
    }
};

int main() {
    int cities;
    cout << "Enter number of cities (1-" << MAX_CITIES << "): ";
    cin >> cities;

    if (cities < 1 || cities > MAX_CITIES) {
        cout << "Invalid number of cities.\n";
        return 0;
    }

    TSP problem(cities);
    problem.readCostMatrix();
    problem.solve();
    problem.displayResult();
    return 0;
}
