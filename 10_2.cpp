#include <bits/stdc++.h>
using namespace std;


int bfs(vector<string> &gr, vector<pair<int, int>> start_pos) {
    vector<pair<int, int>> dirs = {
        pair(1, 0),
        pair(0, 1),
        pair(-1, 0),
        pair(0, -1),
    };
    set<vector<pair<int, int>>> seen;

    queue<tuple<int, vector<pair<int, int>>>> q;
    q.push(tuple(0, start_pos));
    while (!q.empty()) {
        auto [d, pos] = q.front();
        q.pop();

        if (seen.contains(pos)) {
            continue;
        }
        seen.insert(pos);
        bool all_done = true;
        for (auto [x, y] : pos) {
            if (gr[y][x] != 'S') {
                all_done = false;
                break;
            }
        }
        if (all_done) {
            return d;
        }


        for (auto [dx, dy] : dirs) {
            vector<pair<int, int>> dpos;
            for (auto [x, y] : pos) {
                if (gr[y + dy][x + dx] != '#') {
                    dpos.push_back(pair(x+dx, y+dy));
                } else {
                    dpos.push_back(pair(x, y));
                }
            }
            if (!seen.contains(dpos))
                q.push(tuple(d+1, dpos));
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
    vector<pair<int, int>> region_starts;
    for (int y = 0; y < gr.size(); y++) {
        cout << gr[y] << "\n";
        if (gr[y] == "#") {
            current_region = bfs(gr, region_starts);
            cout << "current region: "<< current_region << "\n";
            out *= current_region;
            current_region = 0;
            region_starts = {};
        }
        for (int x = 0; x < gr[y].size(); x++) {
            if (gr[y][x] == '@') {
                region_starts.push_back(pair(x, y));
            }
        }
    }
    cout << out << "\n";
}
