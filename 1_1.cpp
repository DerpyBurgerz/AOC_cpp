#include <bits/stdc++.h>
using namespace std;

int main() {
    int x;
    vector<int> c(1000);
    while (cin >> x) {
        c[x]++;
    }
    int max = 0;
    for (int i = 0; i < c.size(); i++) {
        if (c[max] < c[i]) {
            max = i;
        }
    }
    int n1 = max;
    c[max] = 0;
    max = 0;
    for (int i = 0; i < c.size(); i++) {
        if (c[max] < c[i]) {
            max = i;
        }
    }
    int n2 = max;
    c[max] = 0;
    max = 0;
    for (int i = 0; i < c.size(); i++) {
        if (c[max] < c[i]) {
            max = i;
        }
    }
    int n3 = max;
    c[max] = 0;
    cout << n1 * n2 * n3 << "\n";
}