#include <bits/stdc++.h>
using namespace std;
#include <iomanip>

int grid_maker(vector<string> &gr, int _x, int _y, vector<vector<int>> &max_gr) {
    queue<tuple<int, int, int>> q;
    q.push(tuple(_x, _y, 0));
    set<tuple<int, int>> seen;
    while (!q.empty()) {
        auto [x, y, d] = q.front();
        q.pop();

        if (!seen.contains(tuple(x, y)))
            max_gr[y][x] = d;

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
int bfs(vector<string> &gr, vector<pair<int, int>> start_pos, vector<vector<int>> &dist_grid) {
    vector<pair<int, int>> dirs = {
        pair(0, 1),
        pair(1, 0),
        pair(-1, 0),
        pair(0, -1),
    };
    set<vector<pair<int, int>>> seen;

    // priority_queue<tuple<int, int, vector<pair<int, int>>>> q;
    priority_queue<tuple<int,int,vector<pair<int,int>>>,
               vector<tuple<int,int,vector<pair<int,int>>>>,
               greater<>> q;
    // queue<tuple<int, vector<pair<int, int>>>> q;
    q.push(tuple(100, 0, start_pos));
    stringstream ss;
    int best_d = 10000;
    while (!q.empty()) {
        auto [maximum_t, t, pos] = q.top();
        q.pop();
        if (maximum_t > best_d) {
            cout << "skip\n";
            continue;
        }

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
            best_d = min(best_d, t);
            return t;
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
            int max_d = 0;
            for (auto [x, y] : dpos) {
                max_d = max(max_d, dist_grid[y][x]);
            }
            if (!seen.contains(dpos))
                q.push(tuple(t+1+max_d, t+1, dpos));
        }
    }
    return best_d;
}

int main() {
    vector<string> gr;
    vector<vector<int>> max_gr(0);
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

    for (int y = 0; y < gr.size(); y++) {
        vector<int> temp(0);
        max_gr.push_back(temp);
        for (int x = 0; x < gr[y].size(); x++) {
            max_gr[y].push_back(0);
        }
    }
    for (int y = 0; y < gr.size(); y++) {
        for (int x = 0; x < gr[y].size(); x++) {
            if (gr[y][x] == 'S') {
                grid_maker(gr, x, y, max_gr);
            }
        }
    }

    for (int y = 0; y < static_cast<int>(max_gr.size()); y++) {
        for (int x = 0; x < static_cast<int>(max_gr[y].size()); x++) {
            cout << setw(2) << max_gr[y][x] << ' ';
        }
        cout << '\n';
    }

        long long out = 1;
    long long current_region = 0;
    vector<pair<int, int>> region_starts;
    for (int y = 0; y < gr.size(); y++) {
        if (gr[y] == "#") {
            current_region = bfs(gr, region_starts, max_gr);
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
