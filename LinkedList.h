#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
using namespace std;

template <typename T>
struct ListNode {
    T data;
    ListNode* next;
    ListNode(const T& value) : data(value), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    ListNode<T>* head;
    int size;

public:
    LinkedList() : head(nullptr), size(0) {}

    ~LinkedList() { clear(); }

    void pushBack(const T& value) {
        ListNode<T>* newNode = new ListNode<T>(value);
        if (!head) {
            head = newNode;
        } else {
            ListNode<T>* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newNode;
        }
        size++;
    }

    bool empty() const { return size == 0; }
    int getSize() const { return size; }

    void clear() {
        while (head) {
            ListNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
        size = 0;
    }
    
    T* getAt(int index) {
        if (index < 0 || index >= size) {
            return nullptr;
        }
        
        ListNode<T>* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return &(current->data);
    }

    class Iterator {
        ListNode<T>* current;
    public:
        Iterator(ListNode<T>* node) : current(node) {}
        T& operator*() { 
            return current->data;
        }
        Iterator& operator++() {
            if (current) current = current->next;
            return *this;
        }
        bool operator==(const Iterator& other) const { return current == other.current; }
        bool operator!=(const Iterator& other) const { return current != other.current; }
    };

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }

    class ConstIterator {
        const ListNode<T>* current;
    public:
        ConstIterator(const ListNode<T>* node) : current(node) {}
        const T& operator*() const {
            return current->data;
        }
        ConstIterator& operator++() {
            if (current) current = current->next;
            return *this;
        }
        bool operator==(const ConstIterator& other) const { return current == other.current; }
        bool operator!=(const ConstIterator& other) const { return current != other.current; }
    };

    ConstIterator begin() const { return ConstIterator(head); }
    ConstIterator end() const { return ConstIterator(nullptr); }
};

#endif