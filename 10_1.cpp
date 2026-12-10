#include <bits/stdc++.h>
using namespace std;


int bfs(vector<string> &gr, int _x, int _y) {
    queue<tuple<int, int, int>> q;
    q.push(tuple(_x, _y, 0));
    set<tuple<int, int>> seen;
    while (!q.empty()) {
        auto [x, y, d] = q.front();
        q.pop();
        if (gr[y][x] == 'S') {
            return d;
        }

        seen.insert(tuple(x, y));
        if (gr[y-1][x] != '#' &&
            !seen.contains(tuple(x, y-1))) {
            q.push(tuple(x, y-1, d+1));
        }
        if (gr[y+1][x] != '#' &&
            !seen.contains(tuple(x, y+1))) {
            q.push(tuple(x, y+1, d+1));
            }
        if (gr[y][x-1] != '#' &&
            !seen.contains(tuple(x-1, y))) {
            q.push(tuple(x-1, y, d+1));
            }
        if (gr[y][x+1] != '#' &&
            !seen.contains(tuple(x+1, y))) {
            q.push(tuple(x+1, y, d+1));
            }
    }
    return -1;
}

int main() {
    vector<string> gr;
    string ln;
    bool flipper = false;
    while (cin >> ln) {
        bool full_line = true;
        for (int i =0; i < ln.size(); i++) {
            if (ln[i] == '#') {
                continue;
            }
            full_line = false;
            break;
        }
        gr.push_back(ln);
        if (full_line) {
            if (flipper) {
                gr.push_back("#");
            }
            flipper = !flipper;
        }
    }

    long long out = 1;
    long long current_region = 0;
    for (int y = 0; y < gr.size(); y++) {
        cout << gr[y] << "\n";
        if (gr[y] == "#") {
            cout << "current region: "<< current_region << "\n";
            out *= current_region;
            current_region = 0;
        }
        for (int x = 0; x < gr[y].size(); x++) {
            if (gr[y][x] == '@') {
                long long dist = bfs(gr, x, y);
                cout << dist << "\n";
                current_region += dist;
            }
        }
    }
    cout << out << "\n";
}