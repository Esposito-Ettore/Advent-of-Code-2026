#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <bitset>
#include <stdexcept>

#define MAX_SIZE 144

using namespace std;

unsigned long long count_squares(const vector<bitset<MAX_SIZE>>& grid, const unsigned int n, const unsigned int m, const unsigned int x, const unsigned int y) {
    unsigned long long counter = 0;
    const unsigned int max_l = min(n - x, m - y);

    for (unsigned int l = 1; l < max_l; l++)
        if (grid[x + l][y] && grid[x][y + l] && grid[x + l][y + l])
            counter++;

    return counter;
}

unsigned long long count_rotated_squares(const vector<bitset<MAX_SIZE>>& grid, const unsigned int n, const unsigned int m, const unsigned int x, const unsigned int y) {
    unsigned long long counter = 0;
    const unsigned int max_l = min(n - x, m - y);

    for (unsigned int l = 1; l < max_l; l++)
        for (unsigned int r = 0; x + l + r < n && (int)(y - r) >= 0; r++)
            if (grid[x + l][y - r] && grid[x + r][y + l] && grid[x + l + r][y + l - r])
                counter++;

    return counter;
}

void day03() {

    cout << "Day 3:\n";

    vector<bitset<MAX_SIZE>> grid(MAX_SIZE);
    std::ifstream file("../../inputs/day03.txt");
    
    if (!file)
        throw runtime_error("Cannot open input file");

    string line;
    unsigned int n = 0, m = 0;
    while (getline(file, line)) {
        if (n >= MAX_SIZE)
            throw runtime_error("Input file has too many rows");

        unsigned int i = 0;
        while (i < line.length() && (line[i] == '.' || line[i] == '#')) {
            if (i >= MAX_SIZE)
                throw runtime_error("Input file has too many columns");
            if (line[i] == '#')
                grid[n].set(i);
            i++;
        }

        if (n == 0)
            m = i;
        n++;
    }

    // part 1
    unsigned long long counter = 0;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < m - 1; j++)
            if (grid[i][j])
                counter += count_squares(grid, n, m, i, j);
    
    cout << "There are " << counter << " squares\n";

    // part 2
    counter = 0;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < m - 1; j++)
            if (grid[i][j])
                counter += count_rotated_squares(grid, n, m, i, j);
    
    cout << "There are " << counter << " squares including rotations\n\n";
}