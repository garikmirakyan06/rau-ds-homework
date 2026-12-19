#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cassert>

std::vector<std::vector<std::string>> groupAnagrams(const std::vector<std::string>& words) {
    std::map<std::string, std::vector<std::string>> groups;
    std::vector<std::string> order;
    for (const std::string& word : words) {
        std::string key = word;
        std::sort(key.begin(), key.end());
        if (groups.count(key) == 0) {
            order.push_back(key);
        }
        groups[key].push_back(word);
    }
    std::vector<std::vector<std::string>> result;
    for (const std::string& key : order) {
        result.push_back(groups[key]);
    }
    return result;
}

void test_groupAnagrams() {
    std::vector<std::vector<std::string>> expected = {{"eat", "tea", "ate"}, {"tan", "nat"}, {"bat"}};
    assert(groupAnagrams({"eat", "tea", "tan", "ate", "nat", "bat"}) == expected);

    assert(groupAnagrams({}).empty());

    std::cout << "groupAnagrams passed" << std::endl;
}

int main() {
    test_groupAnagrams();
    return 0;
}
