#include <bits/stdc++.h>
using namespace std;


struct Div {int x; };
struct Add {string s; };
struct Mul {int x; };
struct Rep {char x; char y; };
struct Bks {};
struct Oct {};

using Action = variant<Div, Add, Mul, Rep, Bks, Oct>;
// list<Action> actions = {
//     Add {"9"},
//     Mul {9},
//     Div {2},
//     Rep {'1','9'},
//     Oct {},
//     Bks {}
// };
list<Action> actions = {
    Div {3},
    Add {"7"},
    Mul {9},
    Rep {'0','1'},
    Add {"9"},
    Mul {6},
    Bks {},
    Rep {'1', '9'},
    Oct {}
};
auto numbers = set<int>{};
void rec(const int x, set<int> &nums, vector<bool> &seen) {
    if (seen[x]) {
        cout << x << "\n";
        return;
    }
    seen[x] = true;

    stringstream ss;
    ss << x;
    string str;
    ss >> str;

    int out;
    for (auto a : actions) {
        switch (a.index()) {
            case 0: // div
                out = x / get<0>(a).x;
                break;
            case 1: // add
                {
                string new_str = str;
                new_str.append(get<1>(a).s);
                if (new_str[0] == '0') {
                    new_str.erase(0, 1);
                }
                ss.clear();
                ss << new_str;
                ss >> out;
                break;
        }
            case 2: // mul
                out = x * get<2>(a).x;
                break;
            case 3: // rep
                {
                auto new_str = str;
                ranges::replace(new_str, get<3>(a).x, get<3>(a).y);
                ss.clear();
                ss.str("");
                ss << new_str;
                ss >> out;
                break;
                }
            case 4: // bks
            {
                auto new_str = str;
                new_str.pop_back();
                ss.clear();
                ss.str("");
                ss << new_str;
                ss >> out;
                break;
            }
            case 5:
                ss.clear();
                ss.str("");
                ss << oct << x;
                ss.seekg(0);
                ss >> dec >> out;
                break;
            default: ;
                cout << "WTF HAPPENED" << "\n";
                break;
        }

        if (out < 10000) {
            rec(out, nums, seen);
        }
    }
}

int main() {
    set<int> nums = {};
    vector<bool> seen;
    for (int i = 0; i < 10000; i++) {
        seen.push_back(false);
    }
    rec(0, nums, seen);
    int sum = 0;
    for (int i = 0; i < 10000; i++) {
        if (seen[i]) {
            sum += i;
        }
    }
    cout << sum << "\n";
}
