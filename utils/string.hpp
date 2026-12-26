#pragma once

#include <concepts>
#include <map>
#include <ranges>
#include <string>
#include <type_traits>
#include <vector>

using namespace std;


namespace utils {

namespace printer {

    template <typename T>
    concept Streamable = requires(ostream& os, const T& x) {os << x;};

    template <typename T> struct is_pair : false_type {};
    template <typename A, typename B> struct is_pair<pair<A, B>> : true_type {};

    template <typename T>
    void write(ostream& os, const T& x) {
        if constexpr(Streamable<T>) {
            os << x;
        } else if constexpr (is_pair<T>::value) {
            os << '(';
            write(os, x.first);
            os << ", ";
            write(os, x.second);
            os << ')';
        } else if constexpr (ranges::range<T>) {
            os << '[';
            bool first = true;
            for (const auto& e : x) {
                if (!first) os << ", ";
                first = false;
                write(os, e);
            }
            os << ']';
        } else {
            static_assert(Streamable<T>, "detail::write: unsupported type");
        }
    }

} // namespace printer

    // Print vectors
    template <typename T>
    void print(const T& v, ostream& os = cout) {
        printer::write(os, v);
        os << endl;
    }

    // Print maps
    template <typename Map>
    void printm(const Map& m, ostream& os = cout) {
        os << '{' << endl;
        bool first = true;
        for (const auto& [key, value] : m) {
            if (!first) os << ", " << endl;
            os << "    ";
            first = false;
            printer::write(os, key);
            os << ": ";
            printer::write(os, value);
        }
        os << endl << '}' << endl;
    }

    // Ops related to strings
    vector<string> split(const string& str, char delimeter = ' ');

} // namespace utils
