#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "string.hpp"

using namespace std;

namespace utils {
    // Ops related to strings
    vector<string> split(const string& str, char delimeter) {
        vector<string> tokens;
        stringstream ss(str);
        string token;
        while (getline(ss, token, delimeter)) {
            tokens.push_back(token);
        }

        return tokens;
    }
}