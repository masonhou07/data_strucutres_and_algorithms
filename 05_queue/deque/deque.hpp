#pragma once
#include <cstddef>
#include <stdexcept>
#include "../../02_array/vector/vector.hpp"

template<typename T>
class Deque {
private:
    Vector<T> data;
    std::size_t _front;
    std::size_t _rear;
    std::size_t _size;

    void grow() {
        std::size_t old_capacity = data.size();
        std::size_t new_capacity = old_capacity * 2;

        if (old_capacity == 0) {
            new_capacity = 1;
        }

        Vector<T> new_data;

        for (std::size_t i = 0; i < _size; i++) {
            new_data.push_back(data[(_front + i) % old_capacity]);
        }

        for (std::size_t i = _size; i < new_capacity; i++) {
            new_data.push_back(T{});
        }

        data = new_data;
        _front = 0;
        _rear = _size;
    }

public:
    Deque() {
        _front = 0;
        _rear = 0;
        _size = 0;
    }

    void push_front(T value) {
        if (_size == data.size()) {
            grow();
        }
        _front = (_front + data.size() - 1) % data.size();
        data[_front] = value;
        _size++;
    }

    void push_back(T value) {
        if (_size == data.size()) {
            grow();
        }
        data[_rear] = value;
        _rear = (_rear + 1) % data.size();
        _size++;
    }

    void pop_front() {
        if (_size == 0) {
            throw std::out_of_range("Empty deque");
        }
        _front = (_front + 1) % data.size();
        _size--;
    }

    void pop_back() {
        if (_size == 0) {
            throw std::out_of_range("Empty deque");
        }
        _rear = (_rear + data.size() - 1) % data.size();
        _size--;
    }

    T& front() {
        if (_size == 0) {
            throw std::out_of_range("Empty deque");
        }
        return data[_front];
    }

    const T& front() const {
        if (_size == 0) {
            throw std::out_of_range("Empty deque");
        }
        return data[_front];
    }

    T& back() {
        if (_size == 0) {
            throw std::out_of_range("Empty deque");
        }
        return data[(_rear + data.size() - 1) % data.size()];
    }

    const T& back() const {
        if (_size == 0) {
            throw std::out_of_range("Empty deque");
        }
        return data[(_rear + data.size() - 1) % data.size()];
    }

    std::size_t size() const {
        return _size;
    }

    bool empty() const {
        return _size == 0;
    }
};
