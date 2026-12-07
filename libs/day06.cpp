#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <set>
#include <stack>
#include <stdexcept>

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
    simple_graph lights;
    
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
}