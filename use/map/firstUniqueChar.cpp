#include <iostream>
#include <string>
#include <map>
#include <cassert>

int firstUniqueChar(const std::string& s) {
    std::map<char, int> freq;
    for (char c : s) {
        freq[c]++;
    }
    for (int i = 0; i < s.size(); i++) {
        if (freq[s[i]] == 1) {
            return i;
        }
    }
    return -1;
}

void test_firstUniqueChar() {
    assert(firstUniqueChar("loveleetcode") == 2);

    assert(firstUniqueChar("aabb") == -1);

    std::cout << "firstUniqueChar passed" << std::endl;
}

int main() {
    test_firstUniqueChar();
    return 0;
}
