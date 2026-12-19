#include "BinarySearchTree.h"
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// Реализуйте методы BinarySearchTree<T>:
//   1. BinarySearchTree()              - конструктор
//   2. ~BinarySearchTree()             - деструктор
//   3. BinarySearchTree(const &)       - конструктор копирования
//   4. operator=(const &)              - оператор присваивания
//   5. insert(const T&)                - вставить
//   6. remove(const T&)                - удалить
//   7. find(const T&)                  - найти
//   8. inorder()                       - обход в порядке
//   9. preorder()                      - префиксный обход
//  10. postorder()                     - постфиксный обход
//  11. size()                          - размер
//  12. height()                        - высота
//  13. clear()                         - очистить
//  14. is_empty()                      - пусто ли

struct Tracked {
    static int alive;
    int value;

    Tracked(int v) : value(v) { alive++; }
    Tracked(const Tracked& other) : value(other.value) { alive++; }
    ~Tracked() { alive--; }

    bool operator<(const Tracked& other) const { return value < other.value; }
};
int Tracked::alive = 0;

template <typename F>
std::string capture_output(F action) {
    std::ostringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    action();
    std::cout.rdbuf(old);
    return buffer.str();
}

void fill_sample(BinarySearchTree<int>& bst) {
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    for (int v : values) {
        bst.insert(v);
    }
}

void test_constructor() {
    BinarySearchTree<int> bst;
    assert(bst.size() == 0);

    assert(bst.is_empty());

    std::cout << "test_constructor passed" << std::endl;
}

void test_destructor() {
    {
        BinarySearchTree<Tracked> bst;
        bst.insert(Tracked(2));
        bst.insert(Tracked(1));
        bst.insert(Tracked(3));
        assert(Tracked::alive == 3);
    }

    assert(Tracked::alive == 0);

    std::cout << "test_destructor passed" << std::endl;
}

void test_copy_constructor() {
    BinarySearchTree<int> a;
    fill_sample(a);
    BinarySearchTree<int> b(a);
    assert(capture_output([&]() { b.preorder(); }) == "50 30 20 40 70 60 80\n");

    b.remove(50);
    assert(a.find(50));

    std::cout << "test_copy_constructor passed" << std::endl;
}

void test_assignment_operator() {
    BinarySearchTree<int> a;
    fill_sample(a);
    BinarySearchTree<int> b;
    b.insert(1);
    b = a;
    assert(capture_output([&]() { b.preorder(); }) == "50 30 20 40 70 60 80\n");

    a = a;
    assert(a.size() == 7);

    std::cout << "test_assignment_operator passed" << std::endl;
}

void test_insert() {
    BinarySearchTree<int> bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    assert(bst.find(40));

    bst.insert(30);
    assert(bst.size() == 5);

    std::cout << "test_insert passed" << std::endl;
}

void test_remove() {
    BinarySearchTree<int> bst;
    fill_sample(bst);
    bst.remove(50);
    assert(capture_output([&]() { bst.preorder(); }) == "60 30 20 40 70 80\n");

    bst.remove(1000);
    assert(bst.size() == 6);

    std::cout << "test_remove passed" << std::endl;
}

void test_find() {
    BinarySearchTree<int> bst;
    fill_sample(bst);
    assert(bst.find(40));

    assert(!bst.find(45));

    std::cout << "test_find passed" << std::endl;
}

void test_inorder() {
    BinarySearchTree<int> bst;
    fill_sample(bst);
    assert(capture_output([&]() { bst.inorder(); }) == "20 30 40 50 60 70 80\n");

    BinarySearchTree<int> empty;
    assert(capture_output([&]() { empty.inorder(); }) == "\n");

    std::cout << "test_inorder passed" << std::endl;
}

void test_preorder() {
    BinarySearchTree<int> bst;
    fill_sample(bst);
    assert(capture_output([&]() { bst.preorder(); }) == "50 30 20 40 70 60 80\n");

    BinarySearchTree<int> empty;
    assert(capture_output([&]() { empty.preorder(); }) == "\n");

    std::cout << "test_preorder passed" << std::endl;
}

void test_postorder() {
    BinarySearchTree<int> bst;
    fill_sample(bst);
    assert(capture_output([&]() { bst.postorder(); }) == "20 40 30 60 80 70 50\n");

    BinarySearchTree<int> empty;
    assert(capture_output([&]() { empty.postorder(); }) == "\n");

    std::cout << "test_postorder passed" << std::endl;
}

void test_size() {
    BinarySearchTree<int> bst;
    fill_sample(bst);
    assert(bst.size() == 7);

    BinarySearchTree<int> empty;
    assert(empty.size() == 0);

    std::cout << "test_size passed" << std::endl;
}

void test_height() {
    BinarySearchTree<int> bst;
    fill_sample(bst);
    assert(bst.height() == 3);

    BinarySearchTree<int> empty;
    assert(empty.height() == 0);

    std::cout << "test_height passed" << std::endl;
}

void test_clear() {
    BinarySearchTree<int> bst;
    fill_sample(bst);
    bst.clear();
    assert(bst.is_empty());

    bst.insert(5);
    assert(bst.size() == 1);

    std::cout << "test_clear passed" << std::endl;
}

void test_is_empty() {
    BinarySearchTree<int> bst;
    assert(bst.is_empty());

    bst.insert(1);
    assert(!bst.is_empty());

    std::cout << "test_is_empty passed" << std::endl;
}

int main() {
    std::cout << "Running BinarySearchTree tests" << std::endl;
    test_constructor();
    test_destructor();
    test_copy_constructor();
    test_assignment_operator();
    test_insert();
    test_remove();
    test_find();
    test_inorder();
    test_preorder();
    test_postorder();
    test_size();
    test_height();
    test_clear();
    test_is_empty();
    std::cout << "All tests passed" << std::endl;
    return 0;
}
