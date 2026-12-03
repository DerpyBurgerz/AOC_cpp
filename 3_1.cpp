#include <bits/stdc++.h>
using namespace std;

int main() {

    vector<string> input;

    string l;
    while (cin >> l) {
        input.push_back(l);
    }

    int w = input.size();
    int h = input[0].size();
    // cout << w << " " << h << "\n";

    int count = 0;
    for (int y = 0; y < h; y++) {
        for (int i = 0; i < w; i++) {
            for (int j = i+1; j < w; j++) {
                int diff = j-i;
                if (y+diff >= h) {
                    continue;
                }
                if (
                    input[i][y] == '#' &&
                    input[j][y] == '#' &&
                    input[i][y+diff] == '#' &&
                    input[j][y+diff] == '#'
                    ) {

                    cout << i << " " << y << "\n";
                    cout << j << " " << y << "\n";
                    cout << i << " " << y+diff << "\n";
                    cout << j << " " << y+diff << "\n";
                    cout << "\n";
                    count++;
                }
            }
        }
    }




    cout << count << "\n";
}
