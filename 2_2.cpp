#include <bits/stdc++.h>
using namespace std;

int main() {
    string input;
    cin >> input;

    int total = 0;
    for (int i = 0; i < input.length(); i++) {
        total += 6;
    }
    total -= 5;


    cout << total << "\n";
}
