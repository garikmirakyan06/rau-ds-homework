#include <iostream>
#include <set>
#include <iterator>
#include <cassert>

int rangeCount(const std::set<int>& s, int low, int high) {
    if (low > high) {
        return 0;
    }
    auto first = s.lower_bound(low);
    auto last = s.upper_bound(high);
    return std::distance(first, last);
}

void test_rangeCount() {
    std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};
    assert(rangeCount(s, 5, 11) == 4);

    assert(rangeCount(s, 20, 30) == 0);

    std::cout << "rangeCount passed" << std::endl;
}

int main() {
    test_rangeCount();
    return 0;
}
