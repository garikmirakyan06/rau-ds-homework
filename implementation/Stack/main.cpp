#include "Stack.h"
#include <cassert>
#include <iostream>

// Реализуйте методы Stack<T>:
//   1. Stack()                         - конструктор
//   2. ~Stack()                        - деструктор
//   3. Stack(const &)                  - конструктор копирования
//   4. operator=(const &)              - оператор присваивания
//   5. push(const T&)                  - добавить
//   6. pop()                           - удалить
//   7. top()                           - вершина
//   8. size()                          - размер
//   9. capacity()                      - вместимость
//  10. is_empty()                      - пусто ли
//  11. clear()                         - очистить
//  12. peek()                          - просмотреть вершину
//  13. ...
//  14. ...

void test_push() {
    Stack<int> s;

    s.push(5);
    assert(s.size() == 1);
    assert(s.top() == 5);

    s.push(10);
    s.push(15);
    assert(s.size() == 3);
    assert(s.top() == 15);

    std::cout << "test_push passed" << std::endl;
}

void test_pop() {
    Stack<int> s;
    s.push(1);
    s.push(2);

    s.pop();
    assert(s.size() == 1);
    assert(s.top() == 1);

    s.pop();
    assert(s.is_empty());

    bool caught = false;
    try { s.pop(); } catch (const std::out_of_range&) { caught = true; }
    assert(caught);

    std::cout << "test_pop passed" << std::endl;
}

void test_top() {
    Stack<int> s;
    s.push(1);
    s.push(2);

    assert(s.top() == 2);
    s.top() = 7;
    assert(s.top() == 7);

    const Stack<int>& c = s;
    assert(c.top() == 7);

    Stack<int> empty;
    bool caught = false;
    try { empty.top(); } catch (const std::out_of_range&) { caught = true; }
    assert(caught);

    std::cout << "test_top passed" << std::endl;
}

void test_size() {
    Stack<int> s;
    assert(s.size() == 0);

    s.push(1);
    s.push(2);
    assert(s.size() == 2);

    s.pop();
    assert(s.size() == 1);

    std::cout << "test_size passed" << std::endl;
}

void test_capacity() {
    Stack<int> s;
    assert(s.capacity() == 0);

    s.push(1);
    assert(s.capacity() == 1);
    s.push(2);
    assert(s.capacity() == 2);
    s.push(3);
    assert(s.capacity() == 4);

    s.clear();
    assert(s.capacity() == 4);

    std::cout << "test_capacity passed" << std::endl;
}

void test_is_empty() {
    Stack<int> s;
    assert(s.is_empty());

    s.push(1);
    assert(!s.is_empty());

    s.pop();
    assert(s.is_empty());

    std::cout << "test_is_empty passed" << std::endl;
}

void test_clear() {
    Stack<int> s;
    s.push(1);
    s.push(2);

    s.clear();
    assert(s.is_empty());

    s.push(3);
    assert(s.size() == 1);
    assert(s.top() == 3);

    Stack<int> empty;
    empty.clear();
    assert(empty.is_empty());

    std::cout << "test_clear passed" << std::endl;
}

void test_peek() {
    Stack<int> s;
    s.push(1);
    s.push(2);

    assert(s.peek() == 2);
    assert(s.size() == 2);

    const Stack<int>& c = s;
    assert(c.peek() == 2);

    Stack<int> empty;
    bool caught = false;
    try { empty.peek(); } catch (const std::out_of_range&) { caught = true; }
    assert(caught);

    std::cout << "test_peek passed" << std::endl;
}

void test_copy_constructor() {
    Stack<int> a;
    a.push(1);
    a.push(2);

    Stack<int> b(a);
    assert(b.size() == 2);
    assert(b.top() == 2);

    b.pop();
    assert(a.size() == 2);
    assert(a.top() == 2);

    Stack<int> empty;
    Stack<int> c(empty);
    assert(c.is_empty());
    c.push(5);
    assert(c.top() == 5);

    std::cout << "test_copy_constructor passed" << std::endl;
}

void test_assignment_operator() {
    Stack<int> a;
    a.push(1);
    a.push(2);
    Stack<int> b;
    b.push(9);

    b = a;
    assert(b.size() == 2);
    assert(b.top() == 2);

    b.push(3);
    assert(a.size() == 2);
    assert(a.top() == 2);

    a = a;
    assert(a.size() == 2);
    assert(a.top() == 2);

    std::cout << "test_assignment_operator passed" << std::endl;
}

int main() {
    std::cout << "Running Stack tests" << std::endl;
    test_push();
    test_pop();
    test_top();
    test_size();
    test_capacity();
    test_is_empty();
    test_clear();
    test_peek();
    test_copy_constructor();
    test_assignment_operator();
    std::cout << "All tests passed" << std::endl;
    return 0;
}
