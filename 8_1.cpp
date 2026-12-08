#include <bits/stdc++.h>
using namespace std;


int main() {
    string str, input;
    cin >> input; // throw Seed: away
    cin >> str;

    int start;
    cin >> input >> input >> start;

    int len;
    cin >> input >> input >> len;
    for (int i = 0; i < start; i++ ) {
        // collect string
        string rev_str = "";
        for (int idk = 0; idk <= i; idk++) {
            rev_str.push_back(str[i+idk]);
        }
        for (int j = rev_str.size() - 1; j >= 0; j--) {
            str.push_back(rev_str[j]);
        }
    }
    for (int i = 0; i < len; i++) {
        cout << str[start+i-1];
    }
    cout << "\n";
}