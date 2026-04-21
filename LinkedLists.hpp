#ifndef LINKEDLISTS_HPP
#define LINKEDLISTS_HPP

#include <iostream>
#include <memory>
#include <stdexcept>

// ПУНКТ 3: Окрема структура Node
template <typename T>
struct Node {
    T data;
    std::unique_ptr<Node<T>> next;
    Node(T val) : data(val), next(nullptr) {}
};

// Вузол для двозв'язного списку
template <typename T>
struct DNode {
    T data;
    std::shared_ptr<DNode<T>> next;
    std::weak_ptr<DNode<T>> prev;
    DNode(T val) : data(val), next(nullptr) {}
};

// ПУНКТ 1, 4, 5: Однозв'язний список
template <typename T>
class SinglyLinkedList {
private:
    std::unique_ptr<Node<T>> head;
    size_t listSize = 0;

public:
    SinglyLinkedList() : head(nullptr), listSize(0) {}

    // 6a. Додавання
    void pushFront(T val) {
        auto newNode = std::make_unique<Node<T>>(val);
        newNode->next = std::move(head);
        head = std::move(newNode);
        listSize++;
    }

    void pushBack(T val) {
        auto newNode = std::make_unique<Node<T>>(val);
        if (!head) {
            head = std::move(newNode);
        } else {
            Node<T>* curr = head.get();
            while (curr->next) curr = curr->next.get();
            curr->next = std::move(newNode);
        }
        listSize++;
    }

    // 6b. Вилучення
    void popFront() {
        if (isEmpty()) throw std::underflow_error("List is empty");
        head = std::move(head->next);
        listSize--;
    }

    // 6c. Доступ за індексом
    T& operator[](size_t index) {
        if (index >= listSize) throw std::out_of_range("Index out of range");
        Node<T>* curr = head.get();
        for (size_t i = 0; i < index; ++i) curr = curr->next.get();
        return curr->data;
    }

    // 6d. Вилучення за індексом
    void removeAt(size_t index) {
        if (index >= listSize) throw std::out_of_range("Index error");
        if (index == 0) return popFront();
        Node<T>* curr = head.get();
        for (size_t i = 0; i < index - 1; ++i) curr = curr->next.get();
        curr->next = std::move(curr->next->next);
        listSize--;
    }

    size_t size() const { return listSize; }
    bool isEmpty() const { return listSize == 0; }

    // 6g. Пошук
    int find(const T& val) {
        Node<T>* curr = head.get();
        for (size_t i = 0; i < listSize; ++i) {
            if (curr->data == val) return static_cast<int>(i);
            curr = curr->next.get();
        }
        return -1;
    }

    // 6h. Виведення
    friend std::ostream& operator<<(std::ostream& os, const SinglyLinkedList& list) {
        Node<T>* curr = list.head.get();
        while (curr) {
            os << curr->data << " -> ";
            curr = curr->next.get();
        }
        os << "nullptr";
        return os;
    }
};

// ПУНКТ 2, 4, 5: Двозв'язний список
template <typename T>
class DoublyLinkedList {
private:
    std::shared_ptr<DNode<T>> head;
    std::shared_ptr<DNode<T>> tail;
    size_t listSize = 0;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), listSize(0) {}

    bool isEmpty() const { return listSize == 0; }

    void pushBack(T val) {
        auto newNode = std::make_shared<DNode<T>>(val);
        if (!head) {
            head = tail = newNode;
        } else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        listSize++;
    }

    void popBack() {
        if (isEmpty()) throw std::underflow_error("List is empty");
        if (head == tail) {
            head = tail = nullptr;
        } else {
            tail = tail->prev.lock();
            tail->next = nullptr;
        }
        listSize--;
    }

    friend std::ostream& operator<<(std::ostream& os, const DoublyLinkedList& list) {
        auto curr = list.head;
        while (curr) {
            os << curr->data << " <-> ";
            curr = curr->next;
        }
        os << "nullptr";
        return os;
    }
};

#endif // LINKEDLISTS_HPP