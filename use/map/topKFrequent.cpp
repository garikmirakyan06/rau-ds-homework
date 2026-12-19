#include <iostream>
#include <vector>
#include <map>
#include <utility>
#include <algorithm>
#include <cassert>

std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
    std::map<int, int> freq;
    for (int x : nums) {
        freq[x]++;
    }
    std::vector<std::pair<int, int>> pairs(freq.begin(), freq.end());
    std::sort(pairs.begin(), pairs.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });
    std::vector<int> result;
    for (int i = 0; i < k && i < pairs.size(); i++) {
        result.push_back(pairs[i].first);
    }
    return result;
}

void test_topKFrequent() {
    assert(topKFrequent({1, 1, 1, 2, 2, 3}, 2) == std::vector<int>({1, 2}));

    assert(topKFrequent({1, 2, 2}, 5) == std::vector<int>({2, 1}));

    std::cout << "topKFrequent passed" << std::endl;
}

int main() {
    test_topKFrequent();
    return 0;
}
