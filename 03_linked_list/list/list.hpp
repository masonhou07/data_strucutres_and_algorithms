
#pragma once
#include <cstddef>
#include <stdexcept>

template<typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
        Node(T value) {
            data = value;
            next = nullptr;
            prev = nullptr;
        }
    };

    Node* head;
    Node* tail;
    std::size_t _size;

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        _size = 0;
    }

    ~DoublyLinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* temp = current->next;
            delete current;
            current = temp;
        }
    }

    DoublyLinkedList(const DoublyLinkedList& other) {
        head = nullptr;
        tail = nullptr;
        _size = 0;
        Node* temp = other.head;
        while (temp != nullptr) {
            push_back(temp->data);
            temp = temp->next;
        }
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        Node* temp = other.head;
        while (temp != nullptr) {
            push_back(temp->data);
            temp = temp->next;
        }
        return *this;
    }

    std::size_t size() const {
        return _size;
    }

    bool empty() const {
        return (_size == 0);
    }

    T& front() {
        if (_size == 0) {
            throw std::out_of_range("Empty list");
        }
        return head->data;
    }

    const T& front() const {
        if (_size == 0) {
            throw std::out_of_range("Empty list");
        }
        return head->data;
    }

    T& back() {
        if (_size == 0) {
            throw std::out_of_range("Empty list");
        }
        return tail->data;
    }

    const T& back() const {
        if (_size == 0) {
            throw std::out_of_range("Empty list");
        }
        return tail->data;
    }

    T& at(std::size_t index) {
        if (index >= _size) {
            throw std::out_of_range("Index out of range");
        }
        Node* temp = head;
        for (std::size_t i = 0; i < index; i++) {
            temp = temp->next;
        }
        return temp->data;
    }

    const T& at(std::size_t index) const {
        if (index >= _size) {
            throw std::out_of_range("Index out of range");
        }
        Node* temp = head;
        for (std::size_t i = 0; i < index; i++) {
            temp = temp->next;
        }
        return temp->data;
    }

    T& operator[](std::size_t index) {
        Node* temp = head;
        for (std::size_t i = 0; i < index; i++) {
            temp = temp->next;
        }
        return temp->data;
    }

    const T& operator[](std::size_t index) const {
        Node* temp = head;
        for (std::size_t i = 0; i < index; i++) {
            temp = temp->next;
        }
        return temp->data;
    }

    void push_front(T value) {
        Node* newNode = new Node(value);

        if (_size == 0) {
            head = newNode;
            tail = newNode;
        }
        else {
            head->prev = newNode;
            newNode->next = head;
            head = newNode;
        }

        _size += 1;
    }

    void push_back(T value) {
        Node* newNode = new Node(value);

        if (_size == 0) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        _size += 1;
    }

    void pop_front() {
        if (_size == 0) {
            throw std::out_of_range("Empty list");
        }
        Node* temp = head;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        else {
            head->prev = nullptr;
        }
        delete temp;
        _size -= 1;
    }

    void pop_back() {
        if (_size == 0) {
            throw std::out_of_range("Empty list");
        }
        Node* temp = tail;
        tail = tail->prev;
        if (tail == nullptr) {
            head = nullptr;
        }
        else {
            tail->next = nullptr;
        }
        delete temp;
        _size -= 1;
    }

    void insert(std::size_t index, T value) {
        if (index > _size) {
            throw std::out_of_range("Index out of range");
        }
        if (index == 0) {
            push_front(value);
            return;
        }
        if (index == _size) {
            push_back(value);
            return;
        }
        Node* newNode = new Node(value);
        Node* temp = head;

        for (std::size_t i = 0; i < index; i++) {
            temp = temp->next;
        }

        newNode->next = temp;
        newNode->prev = temp->prev;
        temp->prev->next = newNode;
        temp->prev = newNode;

        _size += 1;
    }

    void erase(std::size_t index) {
        if (index >= _size) {
            throw std::out_of_range("Index out of range");
        }
        if (index == 0) {
            pop_front();
            return;
        }
        if (index == _size - 1) {
            pop_back();
            return;
        }
        Node* temp = head;
        for (std::size_t i = 0; i < index; i++) {
            temp = temp->next;
        }
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        delete temp;
        _size -= 1;
    }

    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* temp = current->next;
            delete current;
            current = temp;
        }
        head = nullptr;
        tail = nullptr;
        _size = 0;
    }

    int find(const T& value) const {
        Node* temp = head;
        int index = 0;
        
        while (temp != nullptr) {
            if (temp->data == value) {
                return index;
            }

            temp = temp->next;
            index++;
        }
        return -1;
    }
};
