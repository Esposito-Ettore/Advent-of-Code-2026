#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <set>
#include <stack>
#include <stdexcept>

#define COORD_1 47,30
#define COORD_2 29,59
#define COORD_3 56,35

using namespace std;

class simple_graph {
    public:
        map<int, set<int>> graph;
        
        void add_node(int id) {
            if (graph.count(id) == 0)
                graph[id] = set<int>();
        }

        void add_connection(int n1, int n2) {
            add_node(n1);
            add_node(n2);

            graph[n1].insert(n2);
            graph[n2].insert(n1);
        }

        void remove_node(int id) {
            auto nodes = graph[id];
            for (auto id_node: nodes)
                graph[id_node].erase(id);
            graph.erase(id);
        }
};

void day06() {
    cout << "Day 6:\n";

    std::ifstream file("../../inputs/day06.txt");
    simple_graph lights, lights_bak;
    
    if (!file)
        throw runtime_error("Cannot open input file");

    string line;
    while(getline(file, line)) {
        int id1, id2, pos1, pos2;

        pos1 = line.find('-');
        id1 = stoi(line.substr(0, pos1));

        while ((pos2 = line.find(',', pos1 + 1)) != string::npos) {
            id2 = stoi(line.substr(pos1 + 1, pos2 - pos1));
            lights.add_connection(id1, id2);
            pos1 = pos2;
        }
        id2 = stoi(line.substr(pos1 + 1));
        lights.add_connection(id1, id2);
    }
    lights_bak = lights;

    // part 1
    stack<int> to_remove;
    while (lights.graph.size() > 1) {
        for (auto node: lights.graph)
            if (node.second.size() != 4)
                to_remove.push(node.first);
        
        while (!to_remove.empty()) {
            lights.remove_node(to_remove.top());
            to_remove.pop();
        }
    }

    auto center = lights.graph.begin()->first;
    cout << "The center light is number " << center << "\n";

    // part 2
    lights = lights_bak;

    int cur_id;
    for (auto node: lights.graph) {
        if (node.second.size() == 2) {
            cur_id = node.first;
            break;
        }
    }  

    int x = 0, y = 0, dir = 0, n = 0, m = 0, found = (cur_id >= 1 && cur_id <= 3) ? 1 : 0, to_skip = -1;
    pair<int, int> coords[3], known_coords[] = {{COORD_1}, {COORD_2}, {COORD_3}}, target_coords;
    while (found < 4 && lights.graph.size() > 1) {
        int next = -1, skip_next = -1;
        for (auto opt: lights.graph[cur_id]) {
            if (opt != to_skip && lights.graph[opt].size() < 4)
                next = opt;
            else
                skip_next = opt;
        }
        if (skip_next != -1)
            to_skip = skip_next;

        if (lights.graph[cur_id].size() <= 1)
            dir = (dir + 1) % 4;

        lights.remove_node(cur_id);
        cur_id = next;

        if (dir == 0)
            x++;
        else if (dir == 1)
            y++;
        else if (dir == 2)
            x--;
        else
            y--;

        if (x > n)
            n = x;
        if (y > m)
            m = y;

        if (cur_id >= 1 && cur_id <= 3) {
            coords[cur_id - 1].first = x;
            coords[cur_id - 1].second = y;
            found++;
        }

        if (cur_id == 2026) {
            target_coords.first = x;
            target_coords.second = y;
            found++;
        }
    }
    n++; m++;

    int off_x, off_y;
    for (int i = 0; i < 4; i++) {
        off_x = known_coords[0].first - coords[0].first;
        off_y = known_coords[0].second - coords[0].second;

        if (
            coords[1].first + off_x == known_coords[1].first &&
            coords[1].second + off_y == known_coords[1].second &&
            coords[2].first + off_x == known_coords[2].first &&
            coords[2].second + off_y == known_coords[2].second
        ) break;

        //rotate matrix
        int aus;
        aus = coords[0].second;
        coords[0].second = coords[0].first;
        coords[0].first = n - 1 - aus;

        aus = coords[1].second;
        coords[1].second = coords[1].first;
        coords[1].first = n - 1 - aus;

        aus = coords[2].second;
        coords[2].second = coords[2].first;
        coords[2].first = n - 1 - aus;

        aus = target_coords.second;
        target_coords.second = target_coords.first;
        target_coords.first = n - 1 - aus;
    }

    x = target_coords.first + off_x;
    y = target_coords.second + off_y;

    cout << "The coordinates of the center are (" << x << ", " << y << ")\n\n";
}