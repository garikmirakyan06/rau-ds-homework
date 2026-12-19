#include <iostream>
#include <vector>
#include <set>
#include <cassert>

std::vector<int> findMissingNumbers(const std::vector<int>& nums, int n) {
    std::set<int> present(nums.begin(), nums.end());
    std::vector<int> missing;
    for (int i = 1; i <= n; i++) {
        if (present.count(i) == 0) {
            missing.push_back(i);
        }
    }
    return missing;
}

void test_findMissingNumbers() {
    assert(findMissingNumbers({1, 3, 5, 6}, 6) == std::vector<int>({2, 4}));

    assert(findMissingNumbers({1, 2, 3, 4}, 4).empty());

    std::cout << "findMissingNumbers passed" << std::endl;
}

int main() {
    test_findMissingNumbers();
    return 0;
}
