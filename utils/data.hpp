#pragma once

#include <algorithm>
#include <iostream>
#include <optional>
#include <iterator>

using namespace std;


namespace utils {

    // Get the index from vector/set
    template <typename Container, typename T>
    optional<size_t> get_idx(const Container& container, const T& value) {
        auto it = [&]() {
            if constexpr (requires {container.find(value);}) {
                return container.find(value);
            } else {
                return find(container.begin(), container.end(), value);
            }
        }();

        if (it != container.end()) {
            return distance(container.begin(), it);
        } 

        return nullopt;
    }
} // namespace utils
