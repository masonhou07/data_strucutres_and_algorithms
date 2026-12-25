#pragma once
#include <cstddef>
#include <stdexcept>
#include "../../02_array/vector/vector.hpp"

template<typename T>
class Stack {
private:
    Vector<T> data;

public:
    Stack() = default;

    void push(T value) {
        data.push_back(value);
    }

    void pop() {
        data.pop_back();
    }

    T& top() {
        if (data.empty()) {
            throw std::out_of_range("Empty stack");
        }
        return data[data.size() - 1];
    }

    const T& top() const {
        if (data.empty()) {
            throw std::out_of_range("Empty stack");
        }
        return data[data.size() - 1];
    }
    std::size_t size() const {
        return data.size();
    }

    bool empty() const {
        return data.empty();
    }
};