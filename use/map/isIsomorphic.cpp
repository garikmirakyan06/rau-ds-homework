#include <iostream>
#include <string>
#include <map>
#include <cassert>

bool isIsomorphic(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) {
        return false;
    }
    std::map<char, char> sToT;
    std::map<char, char> tToS;
    for (int i = 0; i < s.size(); i++) {
        char a = s[i];
        char b = t[i];
        if (sToT.count(a) && sToT[a] != b) {
            return false;
        }
        if (tToS.count(b) && tToS[b] != a) {
            return false;
        }
        sToT[a] = b;
        tToS[b] = a;
    }
    return true;
}

void test_isIsomorphic() {
    assert(isIsomorphic("egg", "add"));

    assert(!isIsomorphic("foo", "bar"));

    std::cout << "isIsomorphic passed" << std::endl;
}

int main() {
    test_isIsomorphic();
    return 0;
}
