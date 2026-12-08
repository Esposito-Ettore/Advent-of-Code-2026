#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <set>
#include <stdexcept>

using namespace std;

class map_node {
    public:
        set<string> needs;
        pair<int, int> coords;

        map_node(set<string>& n, pair<int, int>& c) {
            needs = n;
            coords = c;
        }
};

pair<int, int> find_node(map<string, map_node>& elf_map, string to_find) {
    map_node cur_node = elf_map.at(to_find);
    pair<int, int> coords, n1, n2;

    switch (cur_node.needs.size())
    {
        case 0:
            coords = cur_node.coords;
            break;
        case 1:
            n1 = find_node(elf_map, *cur_node.needs.begin());
            coords.first = n1.first + cur_node.coords.first;
            coords.second = n1.second + cur_node.coords.second;
            break;
        case 2:
            auto it = cur_node.needs.begin();
            n1 = find_node(elf_map, *it);
            n2 = find_node(elf_map, *(++it));
            coords.first = (n1.first + n2.first) / 2;
            coords.second = (n1.second + n2.second) / 2;
            break;
    }

    return coords;
}

void day07() {
    cout << "Day 7:\n";

    std::ifstream file("../../inputs/day07.txt");
    map<string, map_node> elf_map;
    
    if (!file)
        throw runtime_error("Cannot open input file");

    string line;
    while (getline(file, line)) {
        int pos = line.find(' ');
        string id = line.substr(0, pos);

        pos += 4; // skip 'is'
        int pos2 = line.find(' ', pos);
        string word = line.substr(pos, pos2 - pos);

        set<string> needs;
        pair<int, int> coords;
        if (word == "at") {
            word = line.substr(pos2 + 1);
            pos = word.find(',');
            coords.first = stoi(word.substr(0, pos));
            coords.second = stoi(word.substr(pos + 1));
        }
        else if (word == "between") {
            word = line.substr(pos2 + 1);
            pos = word.find(' ');
            needs.insert(word.substr(0, pos));
            needs.insert(word.substr(pos + 5));
        }
        else { // offset
            pos = word.find(',');
            coords.first = stoi(word.substr(0, pos));
            coords.second = stoi(word.substr(pos + 1));
            needs.insert(line.substr(pos2 + 6));
        }

        elf_map.insert_or_assign(id, map_node(needs, coords));
    }

    // part 1
    auto coords = find_node(elf_map, "SHOVEL");

    cout << "The shovel is at " << coords.first << "," << coords.second << "\n";
}