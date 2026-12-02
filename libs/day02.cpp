#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

#define PATTERN "roygbv"

using namespace std;

void day02() {
    cout << "Day 2:\n";

    const char pattern[] = PATTERN;
    const int len = strlen(pattern);
    map<char, unsigned int> char_map;
    unsigned int *distance_matrix = (unsigned int *)malloc(sizeof(unsigned int) * len * len);
    std::ifstream file("../../inputs/day02.txt");
    
    if (!file)
        throw runtime_error("Cannot open input file");

    // inizialization
    for (unsigned int i = 0; i < len; i++)
        char_map[pattern[i]] = i;

    for (int i = 0; i < len; i++)
        for (int j = 0; j < len; j++)
            distance_matrix[i * len + j] = i < j ? j - i : j - i + len;

    // part 1
    char w;
    unsigned int cur_w = 0;
    unsigned long long distance = 0;
    while (file >> w) {
        const unsigned int new_w = char_map[w];
        distance += distance_matrix[cur_w * len + new_w];
        cur_w = new_w;
    }

    cout << "The distance traveled by the robot is " << distance << "\n";

    // part 2
    file.clear();
    file.seekg(0);

    unsigned int *counters = (unsigned int *)calloc(len, sizeof(unsigned int));
    while (file >> w)
        counters[char_map[w]]++;

    distance = 0;
    unsigned int i = 0;
    while (i != 0 || counters[0] != 0) {
        distance += (counters[i] * len);

        unsigned int new_i = (i - 1 + len) % len;
        while (new_i != 0 && counters[new_i] == 0) new_i = (new_i - 1 + len) % len;

        if (new_i != 0) {
            distance += distance_matrix[i * len + new_i];
            counters[new_i]--;
        }

        counters[i] = 0;
        i = new_i;
    }

    cout << "The maximum distance the robot can travel is " << distance << "\n\n";

    free(counters);
    free(distance_matrix);
}