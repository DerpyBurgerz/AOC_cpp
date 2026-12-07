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
    // cout << "num1: " << num1 << "\n";
    n1 = stoi(num1);

    // cout << "num2: " <<num2 << "\n";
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

struct AlongLine {
    string word1, word2;
};

using instruction = variant<At, From, Between, AlongLine>;

// note that this function is not recursive
void recursiveFunc(string inst, map<string, list<instruction>> &gr, map<string, pair<int, int>> &known) {
    if (known.contains(inst)) {
        return;
    }

    if (!gr.contains(inst)) {
        return;
    }

    list<instruction> instructions = gr[inst];

    for (auto i: instructions) {
        if (holds_alternative<At>(i)) {
            At &a = get<At>(i);
            cout << inst << ": " << a.pos.first << ", " << a.pos.second << "\n";
            known[inst] = a.pos;
            continue;
        }
        if (holds_alternative<From>(i)) {
            auto &[fromPos, fromWord] = get<From>(i);
            // recursiveFunc(fromWord, gr, known);
            if (!known.contains(fromWord)) {
                continue;
            }
            auto [fst, snd] = known[fromWord];
            const auto out =pair(fromPos.first + fst, fromPos.second + snd);
            cout << inst << ": " << out.first << ", " << out.second << "\n";
            known[inst] = out;
            continue;
        }
        if (holds_alternative<Between>(i)) {
            Between &b = get<Between>(i);
            // recursiveFunc(b.word1, gr, known);
            // recursiveFunc(b.word2, gr, known);
            if (!known.contains(b.word1) || !known.contains(b.word2)) {
                continue;
            }
            pair<int, int> pos1 = known[b.word1];
            pair<int, int> pos2 = known[b.word2];
            auto out = pair((pos1.first + pos2.first) / 2, (pos1.second + pos2.second)/2);
            cout << inst << ": " << out.first << ", " << out.second << "\n";
            known[inst] = out;
            continue;
        }
        if (holds_alternative<AlongLine>(i)) {
            auto [w1, w2] = get<AlongLine>(i);

            if (!known.contains(w1) || !known.contains(w2)) {
                continue;
            }

            pair<int, int> p1 = known[w1];
            pair<int, int> p2 = known[w2];

            auto diffx = p1.first - p2.first;
            auto diffy = p1.second - p2.second;
            auto out = pair(2 * p2.first - p1.first,
                2 * p2.second - p1.second);


            cout << inst << ": " << out.first << ", " << out.second << "\n";
            known[inst] = out;
            continue;
        }
    }
    // cout << "SOMETHING WENT WRONG AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA: " << inst << "\n";
    return;
}


int main() {
    string input;

    map<string, list<instruction>> gr;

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
                gr[startWord].push_back(From{
                                pos,
                                input,
                            });
                gr[input].push_back(From{
                                pair(-pos.first, -pos.second),
                                startWord,
                            });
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
                gr[startWord].push_back(Between{
                    secondWord,
                    input
                });

                gr[input].push_back(AlongLine{
                    secondWord,
                    startWord

                });

                gr[secondWord].push_back(AlongLine{
                    input,
                    startWord

                });
                s = newLine;
                cout << "between done\n";
                break;
            }
            case at: {
                gr[startWord].push_back(At{
                    nums(input)
                });
                s = newLine;
                cout << "at done\n";
                break;
            }
            default: cout << "HUHHHHH\n";
        }
    }

    map<string, pair<int, int>> found;
    for (int i =0; i < 1000; i++) {
        for (auto inst : gr) {
            auto _inst = inst.first;
            recursiveFunc(_inst, gr, found);
        }
    }
    auto a = found["X"];
    cout << a.first << ", " << a.second << "\n";

}
