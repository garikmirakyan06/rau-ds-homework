#include <iostream>
#include <string>
#include <stack>
#include <cassert>

void reverseString(std::string& s) {
    std::stack<char> st;
    for (int i = 0; i < s.size(); i++) {
        st.push(s[i]);
    }
    for (int i = 0; i < s.size(); i++) {
        s[i] = st.top();
        st.pop();
    }
}

void test_reverseString() {
    std::string s = "Hello";
    reverseString(s);
    assert(s == "olleH");

    s = "";
    reverseString(s);
    assert(s.empty());

    std::cout << "reverseString passed" << std::endl;
}

int main() {
    test_reverseString();
    return 0;
}
