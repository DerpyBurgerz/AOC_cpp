#include <bits/stdc++.h>
using namespace std;

int main() {
    int x;
    vector<int> c(1000);
    while (cin >> x) {
        c[x]++;
    }
    c[0] = 100000;
    int min = 0;
    for (int i = 1; i < c.size(); i++) {
        if (c[i] == 0) {
            continue;
        }
        if (c[min] > c[i]) {
            min = i;
        }
    }
    int n1 = min;
    c[min] = 100000;
    min = 0;
    for (int i = 1; i < c.size(); i++) {
        if (c[i] == 0) {
            continue;
        }
        if (c[min] > c[i]) {
            min = i;
        }
    }
    int n2 = min;
    c[min] = 1000000;
    min = 0;
    for (int i = 1; i < c.size(); i++) {
        if (c[i] == 0) {
            continue;
        }
        if (c[min] > c[i]) {
            min = i;
        }
    }
    int n3 = min;
    c[min] = 1000000;
    cout << n1 * n2 * n3 << "\n";
}

