#ifndef MINHEAP_H
#define MINHEAP_H

#include <vector>
#include <iostream>
using namespace std;

template <typename T>
struct HeapNode {
    double priority;
    T data;
    HeapNode() : priority(0.0), data(T()) {}
    HeapNode(double priority, T data) : priority(priority), data(data) {}
};

template <typename T>
class MinHeap {
private:
    vector<HeapNode<T>> heap;
    int heapSize;
    
    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }
    
    void swap(int i, int j) {
        HeapNode<T> temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }
    
    void heapifyUp(int index) {
        while (index > 0 && heap[parent(index)].priority > heap[index].priority) {
            swap(index, parent(index));
            index = parent(index);
        }
    }
    
    void heapifyDown(int index) {
        int smallest = index;
        int left = leftChild(index);
        int right = rightChild(index);
        
        if (left < heapSize && heap[left].priority < heap[smallest].priority) {
            smallest = left;
        }
        if (right < heapSize && heap[right].priority < heap[smallest].priority) {
            smallest = right;
        }
        if (smallest != index) {
            swap(index, smallest);
            heapifyDown(smallest);
        }
    }
    
public:
    MinHeap() : heapSize(0) {
        heap.reserve(100);
    }
    
    void insert(double priority, T data) {
        heap.push_back(HeapNode<T>(priority, data));
        heapSize++;
        heapifyUp(heapSize - 1);
    }
    
    HeapNode<T> extractMin() {
        if (heapSize == 0) {
            cout << "MinHeap is empty!" << endl;
            return HeapNode<T>();
        }
        
        HeapNode<T> minNode = heap[0];
        heap[0] = heap[heapSize - 1];
        heapSize--;
        heap.pop_back();
        
        if (heapSize > 0) {
            heapifyDown(0);
        }
        return minNode;
    }
    
    bool empty() const { return heapSize == 0; }
    int size() const { return heapSize; }
    
    void clear() {
        heap.clear();
        heapSize = 0;
    }
};

#endif