#ifndef STACK_H
#define STACK_H
#include <stdexcept>

template <typename T>
class Stack {
private:
    T* _data;
    int _capacity;
    int _size;

    void expand();

public:
    /// 1. Конструктор по умолчанию
    Stack();

    /// 2. Деструктор
    ~Stack();

    /// 3. Конструктор копирования
    Stack(const Stack& other);

    /// 4. Оператор присваивания
    Stack& operator=(const Stack& other);

    /// 5. push(const T& x) - добавить в стек
    void push(const T& x);

    /// 6. pop() - удалить с вершины
    void pop();

    /// 7. top() - вершина стека
    T& top();
    const T& top() const;

    /// 8. size() - количество элементов
    int size() const;

    /// 9. capacity() - вместимость
    int capacity() const;

    /// 10. is_empty() - пуст ли
    bool is_empty() const;

    /// 11. clear() - очистить
    void clear();

    /// 12. peek() - посмотреть вершину без удаления
    T& peek();
    const T& peek() const;
};


template <typename T>
void Stack<T>::expand() {
    int new_capacity = (_capacity == 0) ? 1 : 2 * _capacity;
    T* newData = new T[new_capacity];

    for (int i = 0; i < _size; i++) {
        newData[i] = _data[i];
    }

    delete[] _data;
    _data = newData;
    _capacity = new_capacity;
}

/// 1. Конструктор по умолчанию
template <typename T>
Stack<T>::Stack() : _data(nullptr), _capacity(0), _size(0) {}

/// 2. Деструктор
template <typename T>
Stack<T>::~Stack() {
    delete[] _data;
}

/// 3. Конструктор копирования
template <typename T>
Stack<T>::Stack(const Stack& other) : _data(new T[other._capacity]), _capacity(other._capacity), _size(other._size) {
    for (int i = 0; i < _size; i++) {
        _data[i] = other._data[i];
    }
}

/// 4. Оператор присваивания
template <typename T>
Stack<T>& Stack<T>::operator=(const Stack& other) {
    if (this != &other) {
        T* newData = new T[other._capacity];
        for (int i = 0; i < other._size; i++) {
            newData[i] = other._data[i];
        }
        delete[] _data;
        _data = newData;
        _capacity = other._capacity;
        _size = other._size;
    }
    return *this;
}

/// 5. push(const T& x) - добавить в стек
template <typename T>
void Stack<T>::push(const T& x) {
    if (_size == _capacity) {
        T copy = x;
        expand();
        _data[_size++] = copy;
    }
    else {
        _data[_size++] = x;
    }
}

/// 6. pop() - удалить с вершины
template <typename T>
void Stack<T>::pop() {
    if (_size == 0) {
        throw std::out_of_range("pop on empty Stack");
    }
    _size--;
}

/// 7. top() - вершина стека
template <typename T>
T& Stack<T>::top() {
    if (_size == 0) {
        throw std::out_of_range("Stack::top");
    }
    return _data[_size - 1];
}
template <typename T>
const T& Stack<T>::top() const {
    if (_size == 0) {
        throw std::out_of_range("Stack::top");
    }
    return _data[_size - 1];
}

/// 8. size() - количество элементов
template <typename T>
int Stack<T>::size() const {
    return _size;
}

/// 9. capacity() - вместимость
template <typename T>
int Stack<T>::capacity() const {
    return _capacity;
}

/// 10. is_empty() - пуст ли
template <typename T>
bool Stack<T>::is_empty() const {
    return _size == 0;
}

/// 11. clear() - очистить
template <typename T>
void Stack<T>::clear() {
    _size = 0;
}

/// 12. peek() - посмотреть вершину без удаления
template <typename T>
T& Stack<T>::peek() {
    return top();
}
template <typename T>
const T& Stack<T>::peek() const {
    return top();
}

#endif // STACK_H
