#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>
#include <map>
#include <stdexcept>

#define MAX_BUTTONS 3
#define MAX_DISPLAY 4

using namespace std;

string apply_function(string display, const string button) {
    string new_display = "", old_display = display;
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

    if (display.length() > MAX_DISPLAY)
        display = old_display;

    return display;
}

void button_permutations(string display, map<string, int>& min_depth, const vector<string> buttons, const int depth = 0, const int max_depth = MAX_BUTTONS) {
    if (depth > max_depth) return;
    if (min_depth.count(display) && min_depth.find(display)->second <= depth) return;

    min_depth[display] = depth;

    for (auto btn: buttons) {
        string new_display = apply_function(display, btn);
        if (new_display != display)
            button_permutations(new_display, min_depth, buttons, depth + 1, max_depth);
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
    map<string, int> min_depth;
    button_permutations("0", min_depth, buttons);

    unsigned long long sum = 0;
    for (auto kv: min_depth)
        sum += stoull(kv.first);

    cout << "There sum of possible values is " << sum << "\n";

    // part 2
    min_depth.clear();

    button_permutations("0", min_depth, buttons, 0, 15);

    sum = 0;
    for (auto kv: min_depth)
        sum += stoull(kv.first);

    int max_depth = -1;
    for (auto kv: min_depth)
        if (kv.second > max_depth)
            max_depth = kv.second;

    cout << "There sum of possible values is " << sum << " - max buttons: " << max_depth << "\n\n";
}