#include <iostream>
#include <set>
#include <iterator>
#include <cassert>

int findClosest(const std::set<int>& s, int target) {
    if (s.empty()) {
        return -1;
    }
    auto it = s.lower_bound(target);
    if (it == s.begin()) {
        return *it;
    }
    if (it == s.end()) {
        return *s.rbegin();
    }
    int above = *it;
    int below = *std::prev(it);
    long long diffBelow = (long long)target - below;
    long long diffAbove = (long long)above - target;
    if (diffBelow <= diffAbove) {
        return below;
    }
    return above;
}

void test_findClosest() {
    std::set<int> s = {1, 5, 10, 15, 20};
    assert(findClosest(s, 12) == 10);

    assert(findClosest({}, 5) == -1);

    std::cout << "findClosest passed" << std::endl;
}

int main() {
    test_findClosest();
    return 0;
}
