#include <iostream>
#include <vector>
#include <utility>
#include <stdexcept>
#include <cassert>

template <typename T>
class MaxHeap {
private:
    std::vector<T> heap;

    size_t parent(size_t i) const {
        return (i - 1) / 2;
    }

    size_t leftChild(size_t i) const {
        return 2 * i + 1;
    }

    size_t rightChild(size_t i) const {
        return 2 * i + 2;
    }

    void siftUp(size_t i) {
        while (i > 0 && heap[parent(i)] < heap[i]) {
            std::swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

    void siftDown(size_t i) {
        while (leftChild(i) < heap.size()) {
            size_t largest = leftChild(i);
            size_t right = rightChild(i);
            if (right < heap.size() && heap[largest] < heap[right]) {
                largest = right;
            }
            if (heap[i] < heap[largest]) {
                std::swap(heap[i], heap[largest]);
                i = largest;
            } else {
                break;
            }
        }
    }

    friend struct MaxHeapTester;

public:
    MaxHeap() {}

    MaxHeap(const std::vector<T>& data) {
        heap = data;
        for (size_t i = heap.size() / 2; i > 0; i--) {
            siftDown(i - 1);
        }
    }

    void push(const T& value) {
        heap.push_back(value);
        siftUp(heap.size() - 1);
    }

    void pop() {
        if (heap.empty()) {
            throw std::out_of_range("pop from empty heap");
        }
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            siftDown(0);
        }
    }

    const T& top() const {
        if (heap.empty()) {
            throw std::out_of_range("top of empty heap");
        }
        return heap[0];
    }

    size_t size() const {
        return heap.size();
    }

    bool empty() const {
        return heap.empty();
    }

    void clear() {
        heap.clear();
    }

    static bool isHeap(const std::vector<T>& data) {
        for (size_t i = 0; i < data.size(); i++) {
            size_t left = 2 * i + 1;
            size_t right = 2 * i + 2;
            if (left < data.size() && data[i] < data[left]) {
                return false;
            }
            if (right < data.size() && data[i] < data[right]) {
                return false;
            }
        }
        return true;
    }
};

struct MaxHeapTester {
    template <typename T>
    static std::vector<T>& data(MaxHeap<T>& h) { return h.heap; }

    template <typename T>
    static size_t parent(const MaxHeap<T>& h, size_t i) { return h.parent(i); }

    template <typename T>
    static size_t leftChild(const MaxHeap<T>& h, size_t i) { return h.leftChild(i); }

    template <typename T>
    static size_t rightChild(const MaxHeap<T>& h, size_t i) { return h.rightChild(i); }

    template <typename T>
    static void siftUp(MaxHeap<T>& h, size_t i) { h.siftUp(i); }

    template <typename T>
    static void siftDown(MaxHeap<T>& h, size_t i) { h.siftDown(i); }
};

void test_navigation() {
    MaxHeap<int> h({50, 30, 20, 10, 5});
    assert(MaxHeapTester::parent(h, 1) == 0);
    assert(MaxHeapTester::leftChild(h, 1) == 3 && MaxHeapTester::rightChild(h, 1) == 4);

    std::cout << "navigation passed" << std::endl;
}

void test_siftUp() {
    MaxHeap<int> h;
    MaxHeapTester::data(h) = {50, 30, 20, 10, 40};
    MaxHeapTester::siftUp(h, 4);
    assert(MaxHeapTester::data(h) == std::vector<int>({50, 40, 20, 10, 30}));

    MaxHeapTester::data(h) = {50, 30, 20, 10, 100};
    MaxHeapTester::siftUp(h, 4);
    assert(MaxHeapTester::data(h) == std::vector<int>({100, 50, 20, 10, 30}));

    std::cout << "siftUp passed" << std::endl;
}

void test_siftDown() {
    MaxHeap<int> h;
    MaxHeapTester::data(h) = {5, 40, 20, 10, 30};
    MaxHeapTester::siftDown(h, 0);
    assert(MaxHeapTester::data(h) == std::vector<int>({40, 30, 20, 10, 5}));

    MaxHeapTester::data(h) = {1, 2};
    MaxHeapTester::siftDown(h, 0);
    assert(MaxHeapTester::data(h) == std::vector<int>({2, 1}));

    std::cout << "siftDown passed" << std::endl;
}

void test_push() {
    MaxHeap<int> h;
    h.push(10);
    h.push(30);
    h.push(20);
    assert(h.top() == 30);
    assert(h.size() == 3);

    std::cout << "push passed" << std::endl;
}

void test_pop() {
    MaxHeap<int> h;
    h.push(10);
    h.push(30);
    h.push(20);
    h.pop();
    assert(h.top() == 20);

    h.pop();
    h.pop();
    assert(h.empty());

    std::cout << "pop passed" << std::endl;
}

void test_helpers() {
    MaxHeap<int> h;
    h.push(5);
    h.push(10);
    assert(h.top() == 10 && h.size() == 2);

    h.clear();
    assert(h.empty());

    std::cout << "helpers passed" << std::endl;
}

void test_heapify_constructor() {
    MaxHeap<int> h({4, 10, 3, 5, 1});
    assert(MaxHeapTester::data(h) == std::vector<int>({10, 5, 3, 4, 1}));

    MaxHeap<int> h2(std::vector<int>{});
    assert(h2.empty());

    std::cout << "heapify constructor passed" << std::endl;
}

void test_isHeap() {
    assert(MaxHeap<int>::isHeap({50, 30, 20, 10, 5}));
    assert(!MaxHeap<int>::isHeap({10, 30, 20, 50, 5}));

    std::cout << "isHeap passed" << std::endl;
}

int main() {
    test_navigation();
    test_siftUp();
    test_siftDown();
    test_push();
    test_pop();
    test_helpers();
    test_heapify_constructor();
    test_isHeap();
    return 0;
}
