#include <bits/stdc++.h>
using namespace std;

#define ll long long


int main() {
    string ln;
    vector<string> input;
    while (getline(cin, ln)) {
        input.push_back(ln);
    }
    set<ll> accs = {2026};
    for (int i = input.size()-1; i >= 0; i--) {
        cout << "\n";
        for (auto acc : accs) {
            cout << acc << ", ";
        }
        cout << "\n";
        istringstream iss(input[i]);
        string s;
        iss >> s;
        iss >> s;

        ll num = -9999999;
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

        bool isif = false;
        ll ifnum;
        bool iffirstAcc = false;
        bool greater = false;
        if (iss >> s) {
            isif = true;
            // cout << "start if \n";
            iss >> s;
            if (s == "acc") {
                iffirstAcc = true;
            } else {
                ifnum = stoll(s);
            }
            iss >> s;
            if (s == ">") {
                greater = true;
            }
            iss >> s;
            if (s != "acc") {
                ifnum = stoll(s);
            }
        }
        set<ll> new_accs;
        for (auto acc : accs) {
            ll new_acc;
            // ll num1 = firstAcc? acc : num;
            // ll num2 = firstAcc? num : acc;

            if (plus) {
                cout << "plus: " << num  << "\n";
                new_acc = acc-num;
            } else {
                cout << "min: " << num  << "\n";
                new_acc = firstAcc? acc+num : num-acc;
            }
            cout << "temp_new_acc: " << new_acc << "\n";
            if (isif) {
                ll num1 = iffirstAcc? new_acc : ifnum;
                ll num2 = iffirstAcc? ifnum : new_acc;
                if (greater && num1 <= num2) {
                    new_accs.insert(new_acc);
                    cout << "insert point 1\n";
                }
                if (!greater && num1 >= num2) {
                    new_accs.insert(new_acc);

                    cout << "insert point 2\n";
            }
                if (iffirstAcc) {
                    if (greater && acc <= ifnum) {
                    cout << "insert point 3\n";
                        new_accs.insert(acc);
                    } if (!greater && acc >= ifnum) {
                    cout << "insert point 4\n";
                        new_accs.insert(acc);
                    }
                }
                if (!iffirstAcc) {
                    if (greater && ifnum <= acc) {
                    cout << "insert point 5\n";
                        new_accs.insert(acc);
                    }
                    if (!greater && ifnum >= acc) {
                    cout << "insert point 6\n";
                        new_accs.insert(acc);
                    }
                }
                continue;
            }
            new_accs.insert(new_acc);
        }
        accs = new_accs;
    }

    cout << accs.size() << "\n";
}
