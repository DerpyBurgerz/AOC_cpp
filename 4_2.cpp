#include <bits/stdc++.h>
using namespace std;

static bool possibleForI(const string &s, int j) {
    vector<char> chars(j);
    for (int i = 0; i < j; i++) {
        chars[i] = '?';
    }

    for (int i = 0; i < s.length(); i++) {
        if (chars[i%j] == s[i] || s[i] == '?') {
            continue;
        }
        if (chars[i%j] == '?') {
            chars[i%j] = s[i];
            continue;
        }
        return false;
    }
    return true;
}

static int _printer(const string &s) {
    for (int i = 1; i <= s.length(); i++) {
        if (possibleForI(s, i)) {
            return i;
        }
    }
    return 0;
}

int main() {
    string line = "";
    string n;
    while (cin >> n) {
        line.append_range(n);
    }
    cout << _printer(line) << "\n";
}
