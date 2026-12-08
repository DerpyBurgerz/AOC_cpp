#include <bits/stdc++.h>
using namespace std;

enum state {
    newLine,
    skip,
    idk,
    between,
    betweenAnd,
    at,
    from,
};
pair<int, int> nums(string input) {
    bool pos1Negative = false;
    string num1;
    bool pos2Negative = false;
    string num2;
    bool second_num = false;
    for (auto c : input) {
        if (c == ',') {
            second_num = true;
            second_num = true;
            continue;
        }
        if (second_num) {
            if (c == '+') {
                pos2Negative = false;
                continue;
            } if (c == '-') {
                pos2Negative = true;
                continue;
            }
            num2+=c;
        } else {
            if (c == '+') {
                pos1Negative = false;
                continue;
            } if (c == '-') {
                pos1Negative = true;
                continue;
            }
            num1+=c;
        }
    }
    int n1, n2;
    cout << "num1: " << num1 << "\n";
    n1 = stoi(num1);

    cout << "num2: " <<num2 << "\n";
    n2 = stoi(num2);
    if (pos1Negative) {
        n1 = -n1;
    }
    if (pos2Negative) {
        n2 = -n2;
    }
    return pair(n1, n2);
}

struct At {
    pair<int, int> pos;
};

struct From {
    pair<int, int> fromPos;
    string fromWord;
};

struct Between {
    string word1, word2;
};

using instruction = variant<At, From, Between>;

pair<int, int> recursiveFunc(string inst, map<string, instruction> &gr) {
    instruction i = gr[inst];

    if (holds_alternative<At>(i)) {
        At &a = get<At>(i);
        cout << inst << ": " << a.pos.first << ", " << a.pos.second << "\n";
        return a.pos;
    }
    if (holds_alternative<From>(i)) {
        From &f = get<From>(i);
        pair<int, int> otherPos = recursiveFunc(f.fromWord, gr);
        auto out =pair(f.fromPos.first + otherPos.first, f.fromPos.second + otherPos.second);
        cout << inst << ": " << out.first << ", " << out.second << "\n";
        return  out;
    }
    if (holds_alternative<Between>(i)) {
        Between &b = get<Between>(i);
        pair<int, int> pos1 = recursiveFunc(b.word1, gr);
        pair<int, int> pos2 = recursiveFunc(b.word2, gr);
        auto out = pair((pos1.first + pos2.first) / 2, (pos1.second + pos2.second)/2);
        cout << inst << ": " << out.first << ", " << out.second << "\n";
        return out;
    }
    return pair(0, 0);
}


int main() {
    string input;

    map<string, instruction> gr;

    state s = newLine;
    string startWord = "";
    string secondWord = "";
    pair<int, int> pos;
    while (cin >> input) {
        // cout << s << "\n";
        // cout << input << "\n";
        switch (s) {
            case newLine:{
                startWord = input;
                s = skip;
                break;
            } case skip:
                s = idk;
                break;
            case idk: {
                if (input == "between") {
                    s = between;
                } else if (input == "at"){
                    s = at;
                } else {
                    pos = nums(input);
                    s = from;
                }
                break;
            }
            case from: {
                if (input == "from") continue;
                gr[startWord] = From{
                                pos,
                                input,
                            };
                s = newLine;
                cout << "from done\n";
                break;
            }
            case between: {
                if (input == "and") {
                    s = betweenAnd;
                    continue;
                }
                secondWord = input;
                break;
            }
            case betweenAnd: {
                gr[startWord] = Between{
                    secondWord,
                    input
                };
                s = newLine;
                cout << "between done\n";
                break;
            }
            case at: {
                gr[startWord] = At{
                    nums(input)
                };
                s = newLine;
                cout << "at done\n";
                break;
            }
            default: cout << "HUHHHHH\n";
        }
    }

    pair<int, int> shovel = recursiveFunc("SHOVEL", gr);
    cout << "Shovel: "<< shovel.first << " " << shovel.second << "\n";
}