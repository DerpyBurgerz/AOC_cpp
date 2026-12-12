#include <bits/stdc++.h>
using namespace std;

#define ll long long


int main() {
    ll acc = 2026;
    string ln;
    while (getline(cin, ln)) {
        cout << acc << "\n";
        vector<string> words;
        istringstream iss(ln);
        string s;
        iss >> s;
        iss >> s;

        ll num;
        bool firstAcc = false;
        iss >> s;
        if (s == "acc") {
            firstAcc = true;
        } else {
            num = stoll(s);
        }
        bool plus = false;
        iss >> s;
        if (s == "+") {
            plus = true;
        }

        iss >> s;

        if (s != "acc") {
            num = stoll(s);
        }

        if (iss >> s) {
            // cout << "start if \n";
            ll ifnum;
            bool iffirstAcc = false;
            iss >> s;
            if (s == "acc") {
                iffirstAcc = true;
            } else {
                ifnum = stoll(s);
            }
            bool greater = false;
            iss >> s;
            if (s == ">") {
                greater = true;
            }
            iss >> s;
            if (s != "acc") {
                ifnum = stoll(s);
            }

            // cout << acc << " " << ifnum << "\n";
            ll num1 = iffirstAcc? acc : ifnum;
            ll num2 = iffirstAcc? ifnum : acc;

            // cout << "if " << num1 << (greater? " > " : " < ") << num2 << "\n";
            if (num1 <= num2 && greater) continue;
            if (num1 >= num2 && !greater) continue;
        }
        ll num1 = firstAcc? acc : num;
        ll num2 = firstAcc? num : acc;
        if (plus) {
            acc = num1 + num2;
        } else {
            acc = num1 - num2;
        }
    }

    cout << acc << "\n";
}