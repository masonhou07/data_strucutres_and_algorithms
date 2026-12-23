#pragma once
#include <cstddef>
#include <stdexcept>

template<typename T>
class Vector {
private:
    T* _ptr;
    std::size_t _size;
    std::size_t _capacity;
    void grow() {
        std::size_t new_capacity = 0;
        if (_capacity == 0) {
            new_capacity += 1;
        }
        else {
            new_capacity = _capacity * 2;
        }

        T* new_ptr = new T[new_capacity];
        for (std::size_t i = 0; i < _size; i++) {
            new_ptr[i] = _ptr[i];
        }
        delete[] _ptr;
        _ptr = new_ptr;
        _capacity = new_capacity;
    }
public:
    Vector() {
        _size = 0;
        _capacity = 0;
        _ptr = nullptr;
    }

    ~Vector() {
        delete[] _ptr;
    }

    Vector(const Vector & other) {
        _size = other._size;
        _capacity = other._capacity;
        T* new_ptr = new T[_capacity];
        for (std::size_t i = 0; i < _size; i++) {
            new_ptr[i] = other._ptr[i];
        }
        _ptr = new_ptr;
    }

    Vector& operator=(const Vector& other) {
        if (this == &other) {
            return *this;
        }
        T* new_ptr = new T[other._capacity];
        for (std::size_t i = 0; i < other._size; i++) {
            new_ptr[i] = other._ptr[i];
        }
        delete[] _ptr;
        _size = other._size;
        _capacity = other._capacity;
        _ptr = new_ptr;
        
        return *this;
    }

    std::size_t size() const {
        return _size;
    }

    std::size_t capacity() const {
        return _capacity;
    }

    bool empty() const {
        return (_size == 0);
    }

    T& at(std::size_t index) {
        if (index >= _size) {
            throw std::out_of_range("Index out of range");
        }
        return (_ptr[index]);
    }

    const T& at(std::size_t index) const {
        if (index >= _size) {
            throw std::out_of_range("Index out of range");
        }
        return(_ptr[index]);
    }

    T& operator[](std::size_t index) {
        return (_ptr[index]);
    }

    const T& operator[](std::size_t index) const {
        return (_ptr[index]);
    }

    void push_back(T value) {
        if (_size == _capacity) {
            grow();
        }
        _ptr[_size] = value;
        _size++;
    }

    void pop_back() {
        if (_size == 0) {
            throw std::out_of_range("Empty vector");
        }
        _size--;
    }

    void insert(std::size_t index, T value) {
        if (index > _size) {
            throw std::out_of_range("Index out of range");
        }
        if (_size == _capacity) {
            grow();
        }
        for (std::size_t i = _size; i > index; i--) {
            _ptr[i] = _ptr[i - 1];
        }
        _ptr[index] = value;
        _size++;
    }

    void erase(std::size_t index) {
        if (index >= _size) {
            throw std::out_of_range("Index out of range");
        }
        for (std::size_t i = index; i < _size - 1; i++) {
            _ptr[i] = _ptr[i + 1];
        }
        _size--;
    }

    void clear() {
        _size = 0;
    }

    int find(const T& value) const {
        for (std::size_t i = 0; i < _size; i++) {
            if (_ptr[i] == value) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }
};