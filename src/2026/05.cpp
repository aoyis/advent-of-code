#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <numeric>
using namespace std;


int press(int num, const string& instr) {
    if (instr == "oct") {
        int octal_num = 0;
        int placenum = 1;
        while (num > 0) {
            octal_num += (num % 8) * placenum;
            num /= 8;
            placenum *= 10;
        }
        if (octal_num < 10000) num = octal_num;
    } else if (instr == "bksp") {
        num /= 10;
    } else if (instr[0] == '*') {
        int tmp = 1;
        tmp *= num * stoi(instr.substr(1));
        if (tmp < 10000) num = tmp;
    } else if (instr[0] == '/') {
        num /= stoi(instr.substr(1));
    } else {
        if (instr.size() > 1) {
            string num_str = to_string(num);
            char from = instr.front();
            char to = instr.back();
            for (char& c : num_str){
                if (c == from) {
                    c = to;
                }
            }
            num = stoi(num_str);
        } else {
            if (num < 1000) {
                num *= 10;
                num += stoi(instr);
            }
        }
    }
    return num;
}


void permute(
    const vector<string>& buttons,
    size_t k,
    vector<string>& current,
    set<int>& numero,
    size_t& numero_size
) {
    if (current.size() == k) {
        int num = 0;
        for (const string& instr : current) {
            num = press(num, instr);
        }
        numero.insert(num);
        return;
    }
    for (size_t i = 0; i < buttons.size(); i++) {
        current.push_back(buttons[i]);
        permute(buttons, k, current, numero, numero_size);
        current.pop_back();
    }
}


void solve(const vector<string>& lines) {
    // solution
    string button_str = lines[0];
    vector<string> buttons = {};
    string temp;
    for (char c : button_str) {
        if (c == ' ') {
            buttons.push_back(temp.substr(1, temp.size() - 2));
            temp = "";
            continue;
        }
        temp += c;
    }
    buttons.push_back(temp.substr(1, temp.size() - 2));

    set<int> numero;
    size_t numero_size = 0;
    for (size_t k = 1; k <= 3; k++) {
        vector<vector<string>> permutations = {};
        vector<string> current = {};
        permute(buttons, k, current, numero, numero_size);

        if (numero.size() == numero_size) break;
        numero_size = numero.size();
    }
    cout << accumulate(numero.begin(), numero.end(), 0) << endl;

    return; 
}


void solve2(const vector<string>& lines) {
    // solution
    string button_str = lines[0];
    vector<string> buttons = {};
    string temp;
    for (char c : button_str) {
        if (c == ' ') {
            buttons.push_back(temp.substr(1, temp.size() - 2));
            temp = "";
            continue;
        }
        temp += c;
    }
    buttons.push_back(temp.substr(1, temp.size() - 2));

    set<int> reached;
    set<int> frontier = {0};
    while (!frontier.empty()) {
        set<int> next;
        for (int x : frontier) {
            for (const string& instr : buttons) {
                int y = press(x, instr);
                if (reached.insert(y).second) {
                    next.insert(y);
                }
            }
        }
        frontier = next;
    }
    cout << accumulate(reached.begin(), reached.end(), 0) << endl;

    return; 
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> lines;
    for (string line; getline(cin, line);) lines.push_back(line);

    solve(lines);
    solve2(lines);
}