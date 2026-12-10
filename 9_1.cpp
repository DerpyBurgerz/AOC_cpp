#include <bits/stdc++.h>
using namespace std;

bool check_at_pos(int x, int y, vector<string> &gr) {
    vector<char> neighbors;
    vector<bool> obstructions;
    vector<bool> connections;

    neighbors.push_back(gr[y-1][x]);
    neighbors.push_back(gr[y][x+1]);
    neighbors.push_back(gr[y+1][x]);
    neighbors.push_back(gr[y][x-1]);

    // cout << "x: " << x << "\n";
    // cout << "y: " << y << "\n";
    // cout << gr[y][x] << "\n";
    // cout << "neighbors: ";
    // for (auto n : neighbors) {
    //     cout << n << ", ";
    // }
    // cout << "\n";
    obstructions.push_back(
        neighbors[0] == '#'||
        neighbors[0] == '-'||
        neighbors[0] == 'L'||
        neighbors[0] == 'J'
        );
    obstructions.push_back(
        neighbors[1] == '#'||
        neighbors[1] == '|'||
        neighbors[1] == 'L'||
        neighbors[1] == 'F'
        );
    obstructions.push_back(
        neighbors[2] == '#'||
        neighbors[2] == '-'||
        neighbors[2] == '7'||
        neighbors[2] == 'F'
        );
    obstructions.push_back(
        neighbors[3] == '#'||
        neighbors[3] == '|'||
        neighbors[3] == '7'||
        neighbors[3] == 'J'
        );

    connections.push_back(
        neighbors[0] == '|' ||
        neighbors[0] == '7' ||
        neighbors[0] == 'F'
    );
    connections.push_back(
        neighbors[1] == '-' ||
        neighbors[1] == '7' ||
        neighbors[1] == 'J'
    );
    connections.push_back(
        neighbors[2] == '|' ||
        neighbors[2] == 'L' ||
        neighbors[2] == 'J'
    );
    connections.push_back(
        neighbors[3] == '-' ||
        neighbors[3] == 'L' ||
        neighbors[3] == 'F'
    );


    if (ranges::count(connections, true) == 2) {
        if (connections[0] && connections[1]) gr[y][x] = 'L';
        if (connections[1] && connections[2]) gr[y][x] = 'F';
        if (connections[2] && connections[3]) gr[y][x] = '7';
        if (connections[3] && connections[0]) gr[y][x] = 'J';
        if (connections[0] && connections[2]) gr[y][x] = '|';
        if (connections[1] && connections[3]) gr[y][x] = '-';
        // cout << "connection\n";
        return true;
    }

    if (ranges::count(obstructions, true) == 2) {
        // cout << "x: " << x << "\n";
        // cout << "y: " << y << "\n";
        // cout << gr[y][x] << "\n";
        if (!obstructions[0] && !obstructions[1]) gr[y][x] = 'L';
        if (!obstructions[1] && !obstructions[2]) gr[y][x] = 'F';
        if (!obstructions[2] && !obstructions[3]) gr[y][x] = '7';
        if (!obstructions[3] && !obstructions[0]) gr[y][x] = 'J';
        if (!obstructions[0] && !obstructions[2]) gr[y][x] = '|';
        if (!obstructions[1] && !obstructions[3]) gr[y][x] = '-';
        // cout << "obstruction\n";
        return true;
    }

    

    return false;
}

int main() {
    vector<string> gr;
    gr.push_back("");// fill this in later
    string ln;
    while (cin >> ln) {
        string dummyString = "#" + ln + "#";
        gr.push_back(dummyString);
    }

    string dummy = "";
    string dummy2 = "";
    for (int i = 0; i < gr[1].size(); i++) {
        dummy += "#";
        dummy2 += "#";
    }
    gr[0] = dummy;
    gr.push_back(dummy2);
    for (auto l : gr) {
        cout << l << "\n";
    }
    bool something_changed = true;
    while (something_changed) {
        something_changed = false;
        for (int x = 1; x < gr[0].size()-1; x++) {
            for (int y = 1; y < gr.size()-1; y++) {
                if (gr[y][x] == '.') something_changed |= check_at_pos(x, y, gr);
            }
        }

    }


    for (auto l : gr) {
        cout << l << "\n";
    }
    vector<string> cleanup;
    for (int i = 1; i < gr.size()-1; i++) {
        string uhm = gr[i].substr(1, gr[i].size() - 2);
        cleanup.push_back(uhm);
    }
    for (auto l : cleanup) {
        cout << l << "\n";
    }
    long long score = 0;
    for (int x = 0; x < cleanup[0].size(); x++) {
        for (int y = 0; y < cleanup.size(); y++) {
            char c = cleanup[y][x];
            long long s = 0;
            switch (c) {
                case '|':
                    s += 2;
                    break;
                case '-':
                    s += 3;
                    break;
                case 'F':
                    s += 5;
                    break;
                case '7':
                    s += 7;
                    break;
                case 'L':
                    s += 11;
                    break;
                case 'J':
                    s += 13;
                    break;
                case '#':
                case '.':
                    continue;
                default:
                    cout << "wtf happened: " << c << "\n";
            }

            s *= 1 + y + 1000 * x;
            score += s;
        }
    }
    cout << score << "\n";
}

