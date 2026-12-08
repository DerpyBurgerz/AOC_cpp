#include <bits/stdc++.h>
using namespace std;

#define ll unsigned long long


int main() {
    string str, input;
    cin >> input; // throw Seed: away
    cin >> str;

    ll start;
    cin >> input >> input >> start;

    start += 100000000000000;

    ll len;
    cin >> input >> input >> len;

    // this iterations value should be the max size, is ignored in the loop as iteration thing
    ll iterations = 0;
    ll sz = input.size();

    // could just be simple math but me too lazy
    for (int i = 1; sz < start+len; i++) {
        sz += i;
        iterations++;
    }
    // iterations is the length that the str needs to become I think?


    cout << "found iteration: " << iterations << "\n";
    // ---- save seed length BEFORE extending ----
    ll L = str.size();          // add this line just before your building loop
    for (int i = 0; i < iterations; i++ ) {
        if (str.size() > iterations * 2) {
            break;
            cout << "broke out of loop with iteration thingy\n";
        }
        // collect string
        string rev_str = "";
        for (int idk = 0; idk <= i; idk++) {
            rev_str.push_back(str[i+idk]);
        }
        for (int j = rev_str.size() - 1; j >= 0; j--) {
            str.push_back(rev_str[j]);
        }
    }

    cout << "done with the strings\n";
    for (int i = 0; i < 50; i ++) {
        cout << i % 10;
    }
    cout << "\n";
    cout << str << "\n";


    // now find the stuff
    string ans;

    for (int i = 0; i < len; i++) {
        ll p = start + i;

        // smallest n with L + n(n+1)/2 >= p
        ll l = 1, u = iterations;
        while (l < u) {
            ll mid = (l + u) / 2;
            if (L + mid * (mid + 1) / 2 >= p)
                u = mid;
            else
                l = mid + 1;
        }
        ll n = l;

        ll prevLen = L + n * (n - 1) / 2;
        ll q = prevLen + 2 * n - p;

        ans += str[q - 1];
    }

    cout << ans << "\n";
}
