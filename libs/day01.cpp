#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>

#define MAX 1000
#define TOP 3

using namespace std;

template <typename T>
void shift_top(vector<T>& top_el, vector<T>& top_val, const unsigned int start) {
    for (unsigned int i = TOP - 1; i > start; i--) {
        top_el[i] = top_el[i - 1];
        top_val[i] = top_val[i - 1];
    }
}

void day01() {
    cout << "Day 1:\n";
    
    vector<unsigned int> counters(MAX, 0), top_el(TOP, 0), top_val(TOP, 0);
    ifstream file("../../inputs/day01.txt");
    string line;
    
    if (!file)
        throw runtime_error("Cannot open input file");

    
    while (getline(file, line)) {
        unsigned long n = std::stoul(line);
        counters[n]++;
    }

    for (unsigned int i = 0; i < MAX; i++) {
        unsigned int j = 0;
        while (j < TOP && counters[i] <= top_val[j]) j++;
        if (j < TOP) {
            shift_top(top_el, top_val, j);
            top_el[j] = i;
            top_val[j] = counters[i];
        }
    }

    unsigned long long mul = 1;
    for (unsigned int i = 0; i < TOP; i++) {
        if (top_val[i] == 0)
            break;
        mul *= top_el[i];
    }

    cout << "The multiplication of the " << TOP << " most common ids is " << mul << "\n\n";
}