#include <bits/stdc++.h>
using namespace std;

string wp = "roygbv";
int distance(const char from, const char to) {
    int pos = 0;
    for (int i = 0; i < 6; i++) {
        if (wp[i] == from) {
            pos = i;
        }
    }
    for (int i = 1; i <= 6; i++) {
        if (wp[(pos+i)%6] == to) {
            return i;
        }
    }

    cout << "huh" << "\n";
    return 0;
}

int main() {
    string input;
    cin >> input;
    int total = distance('r', input[0]);

    for (int i = 0; i < input.length()-1; i++) {
        total += distance(input[i], input[i+1]);
    }

    cout << total << "\n";
}
