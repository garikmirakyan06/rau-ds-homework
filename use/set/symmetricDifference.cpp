#include <iostream>
#include <vector>
#include <set>
#include <cassert>

std::vector<int> symmetricDifference(const std::vector<int>& arr1, const std::vector<int>& arr2) {
    std::set<int> s1(arr1.begin(), arr1.end());
    std::set<int> s2(arr2.begin(), arr2.end());
    std::set<int> result;
    for (int x : s1) {
        if (s2.count(x) == 0) {
            result.insert(x);
        }
    }
    for (int x : s2) {
        if (s1.count(x) == 0) {
            result.insert(x);
        }
    }
    return std::vector<int>(result.begin(), result.end());
}

void test_symmetricDifference() {
    assert(symmetricDifference({1, 2, 3, 4}, {3, 4, 5, 6}) == std::vector<int>({1, 2, 5, 6}));

    assert(symmetricDifference({1, 2, 3}, {3, 2, 1}).empty());

    std::cout << "symmetricDifference passed" << std::endl;
}

int main() {
    test_symmetricDifference();
    return 0;
}
