#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<vector<int>> gr(2027);
    string in;

    while (cin >> in) {
        bool found_num = false;
        int from = -1;
        string num = "";

        for (char c : in) {
            if (found_num) {
                if (c == ',') {
                    int to = stoi(num);
                    gr[from].push_back(to);
                    gr[to].push_back(from);
                    num = "";
                } else {
                    num += c;
                }
            } else {
                if (c == '-') {
                    found_num = true;
                    from = stoi(num);
                    num = "";
                } else {
                    num += c;
                }
            }
        }
        int to = stoi(num);
        gr[from].push_back(to);
        gr[to].push_back(from);
    }

    vector<int> corners;
    vector<int> sides;
    for (int i = 0; i < 2000; i++) {
        if (gr[i].empty()) continue;
        if (gr[i].size() == 2) {
            corners.push_back(i);
        }
        if (gr[i].size() == 3) {
            sides.push_back(i);
        }
        // cout << i << ": ";
        // for (auto n : gr[i]) {
        //     cout << n << " ";
        // }
        // cout << "\n";
    }

    // 488: 458 990 567 1217
    cout << "Building square\n";
    // Lets rebuild the square :D
    vector<vector<int>> grid(41);
    for (int i = 0; i < 41; i ++) {
        for (int j = 0; j < 41; j++) {
            grid[i].push_back(0);
        }
    }
    cout << "Built square\n";
    grid[0][0] = corners[0];
    // add two edges
    grid[0][1] = gr[grid[0][0]][0];
    cout << grid[0][1] << "\n";
    grid[1][0] = gr[grid[0][0]][1];
    cout << grid[1][0] << "\n";
    cout << "start with one edge\n";

    cout << "corner 1: " << grid[0][0] << "\n";
    for (int i = 1; i < 40; i++) {
        int prev = grid[0][i-1];
        int curr = grid[0][i];
        // cout << curr << "\n";
        vector<int> neighbors = gr[curr];
        int nextEdge = -1;
        for (auto neighbor : neighbors) {
            if (neighbor == prev) continue;
            if (gr[neighbor].size() == 4) continue;
            nextEdge = neighbor;
            break;
        }
        if (nextEdge == -1) {
            cout << "couldn't find edge\n";
        }
        grid[0][i+1] = nextEdge;
    }
    cout << "corner 2: " << grid[0][40] << "\n";

    // second edge
    for (int i = 1; i < 40; i++) {
        int prev = grid[i-1][0];
        int curr = grid[i][0];
        // cout << curr << "\n";
        vector<int> neighbors = gr[curr];
        int nextEdge = -1;
        for (auto neighbor : neighbors) {
            if (neighbor == prev) continue;
            if (gr[neighbor].size() == 4) continue;
            nextEdge = neighbor;
            break;
        }
        if (nextEdge == -1) {
            cout << "couldn't find edge\n";
        }
        grid[i+1][0] = nextEdge;
    }

    cout << "corner 3: " << grid[40][0] << "\n";


    for (int x = 1; x < 41; x++) {
        for (int y = 1; y < 41; y++) {
            vector<int> above = gr[grid[x][y-1]];
            vector<int> left = gr[grid[x-1][y]];

            bool found = false;
            for (auto a : above) {
                if (found)break;
                for (auto l : left) {
                    if (found)break;
                    if (a == l && a != grid[x-1][y-1]) {
                        found = true;
                        grid[x][y] = a;
                    }
                }
            }
            if (grid[x][y] == 1 ||
                grid[x][y] == 2 ||
                grid[x][y] == 3 ||
                grid[x][y] == 2026 ) {
                cout << grid[x][y] << ": " << x << ", " << y << "\n";
            }
        }
    }

    cout << grid[20][20] << "\n";

    return 0;
}
