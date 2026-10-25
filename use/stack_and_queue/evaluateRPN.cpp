#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <stdexcept>
#include <cassert>

int evaluateRPN(const std::vector<std::string>& tokens) {
    std::stack<int> st;
    for (int i = 0; i < tokens.size(); i++) {
        const std::string& token = tokens[i];
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            if (st.size() < 2) {
                throw std::invalid_argument("not enough operands");
            }
            int b = st.top();
            st.pop();
            int a = st.top();
            st.pop();
            if (token == "+") {
                st.push(a + b);
            } else if (token == "-") {
                st.push(a - b);
            } else if (token == "*") {
                st.push(a * b);
            } else {
                if (b == 0) {
                    throw std::invalid_argument("division by zero");
                }
                st.push(a / b);
            }
        } else {
            st.push(std::stoi(token));
        }
    }
    if (st.size() != 1) {
        throw std::invalid_argument("invalid expression");
    }
    return st.top();
}

void test_evaluateRPN() {
    assert(evaluateRPN({"2", "1", "+", "3", "*"}) == 9);

    assert(evaluateRPN({"42"}) == 42);

    std::cout << "evaluateRPN passed" << std::endl;
}

int main() {
    test_evaluateRPN();
    return 0;
}
