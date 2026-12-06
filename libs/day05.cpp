#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>
#include <set>
#include <stdexcept>

#define MAX_BUTTONS 3

using namespace std;

string apply_function(string display, const string button) {
    string new_display = "";
    const int len = button.length();
    int val;

    switch (len)
    {
        case 1:
            if (display != "0")
                display += button;
            else
                display = button;
            break;
        case 2:
            val = stoi(display);
            if (button[0] == '*')
                val *= (button[1] - '0');
            else
                val /= (button[1] - '0');
            display = to_string(val);
            break;
        case 3:
            val = stoi(display);
            while (val != 0) {
                new_display = to_string(val % 8) + new_display;
                val /= 8;
            }
            if (new_display != "")
                display = new_display;
            else
                display = "0";
            break;
        case 4:
            if (button == "bksp") {
                if (display.length() > 1)
                    display.pop_back();
                else 
                    display = "0";
            }
            else {
                const char old_d = button[0], new_d = button[3];
                for (int i = 0; i < display.length(); i++)
                    if (display[i] == old_d)
                        display[i] = new_d;
            }
            break;
        default:
            break;
    }

    return display;
}

void button_permutations(string display, set<string>& possible_values, const vector<string> buttons, const int depth) {
    if (depth > MAX_BUTTONS) return;

    possible_values.insert(display);

    for (auto btn: buttons) {
        string new_display = apply_function(display, btn);
        button_permutations(new_display, possible_values, buttons, depth + 1);
    }
}

void day05() {
    cout << "Day 5:\n";

    std::ifstream file("../../inputs/day05.txt");
    
    if (!file)
        throw runtime_error("Cannot open input file");

    string line;
    regex pattern("\\[(.*?)\\]");
    vector<string> buttons;

    getline(file, line);
    const auto end = std::sregex_iterator();
    for (auto it = std::sregex_iterator(line.begin(), line.end(), pattern); it != end; ++it) {
        buttons.push_back(it->str(1));
    }

    // part 1
    set<string> possible_values;
    button_permutations("0", possible_values, buttons, 0);

    unsigned long long sum = 0;
    for (auto val: possible_values)
        sum += stoull(val);

    cout << "There sum of possible values is " << sum << "\n";
}