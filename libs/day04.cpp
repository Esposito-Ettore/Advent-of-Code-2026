#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

int min_pattern(string label) {
    const int len = label.length();
    char *pattern = (char *)malloc(sizeof(char) * len);

    unsigned int l;
    for (l = 1; l < len; l++) {
        for (int i = 0; i < l; i++) pattern[i] = '?';

        bool good = true;
        for (int i = 0; i < len && good; i += l) {
            for (int j = 0; j < l && i + j < len && good; j++) {
                if (pattern[j] == '?') {
                    if (label[i + j] != '?')
                        pattern[j] = label[i + j];
                }
                else if (label[i + j] != '?' && pattern[j] != label[i + j])
                    good = false;
            }
        }

        if (good)
            break;
    }

    free(pattern);
    return l;
}

void day04() {
    cout << "Day 4:\n";

    std::ifstream file("../../inputs/day04.txt");
    
    if (!file)
        throw runtime_error("Cannot open input file");

    // part 1
    string line;
    unsigned long long cost = 0;
    while (getline(file, line))
        cost += min_pattern(line);

    cout << "The minimum cost is " << cost << "\n";

    //part 2
    file.clear();
    file.seekg(0);

    string barcode = "";
    while (getline(file, line))
        barcode += line;
    cost = min_pattern(barcode);

    cout << "The minimum cost is " << cost << "\n\n";
}