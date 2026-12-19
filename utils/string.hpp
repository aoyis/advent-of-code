#pragma once
#include <string>
#include <vector>

using namespace std;


namespace utils {
    // Printer template
    template <typename T>
    void printv(const vector<T> v) {
        size_t size = v.size();
        for (size_t i = 0; i < size; i++) {
            cout << v[i] << "  ";
        }
        cout << endl;
    }

    // Ops related to strings
    vector<string> split(const string& str, char delimeter = '-');

}