#include <iostream>
#include <string>
#include <stack>
#include <cassert>

bool isBalanced(const std::string& s) {
    std::stack<char> st;
    for (int i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (st.empty()) {
                return false;
            }
            char open = st.top();
            st.pop();
            if ((c == ')' && open != '(') ||
                (c == ']' && open != '[') ||
                (c == '}' && open != '{')) {
                return false;
            }
        }
    }
    return st.empty();
}

void test_isBalanced() {
    assert(isBalanced("({[]})"));
    assert(!isBalanced("())}"));

    assert(isBalanced(""));

    std::cout << "isBalanced passed" << std::endl;
}

int main() {
    test_isBalanced();
    return 0;
}
