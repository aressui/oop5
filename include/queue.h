#pragma once
#include <memory>
#include <iterator>
#include <stdexcept>

using namespace std;

template <class T>
struct QueueNode {
    T value;
    QueueNode* next_node;

    template<typename... Args>
    QueueNode(Args&&... args) 
        : value(forward<Args>(args)...), next_node(nullptr) {}
};

template <class T, class Allocator>
class QueueIterator {
public:
    using iterator_category = forward_iterator_tag;
    using value_type = T;
    using difference_type = ptrdiff_t;
    using pointer = T*;
    using reference = T&;

private:
    QueueNode<T>* current_node;

public:
    QueueIterator(QueueNode<T>* start_node) : current_node(start_node) {}

    reference operator*() const {
        return current_node->value;
    }

    pointer operator->() const {
        return &current_node->value;
    }

    QueueIterator& operator++() {
        current_node = current_node->next_node;
        return *this;
    }

    QueueIterator operator++(int) {
        QueueIterator temp = *this;
        ++(*this);
        return temp;
    }

    bool operator==(const QueueIterator& other) const {
        return current_node == other.current_node;
    }

    bool operator!=(const QueueIterator& other) const {
        return current_node != other.current_node;
    }
};

template <class T, class Allocator = pmr::polymorphic_allocator<T>>
class CustomQueue {
private:
    using NodeType = QueueNode<T>;
    using NodeAllocator = typename allocator_traits<Allocator>::template rebind_alloc<NodeType>;
    
    NodeType* head_node;
    NodeType* tail_node;
    size_t element_count;
    NodeAllocator node_allocator;

public:
    using iterator = QueueIterator<T, Allocator>;

    CustomQueue(const Allocator& alloc = {})
        : head_node(nullptr), tail_node(nullptr), element_count(0), node_allocator(alloc) {}

    template<typename U>
    void enqueue(U&& item) {
        NodeType* new_node = allocator_traits<NodeAllocator>::allocate(node_allocator, 1);
        
        try {
            allocator_traits<NodeAllocator>::construct(node_allocator, new_node, forward<U>(item));
        } catch (...) {
            allocator_traits<NodeAllocator>::deallocate(node_allocator, new_node, 1);
            throw;
        }

        if (!tail_node) {
            head_node = tail_node = new_node;
        } else {
            tail_node->next_node = new_node;
            tail_node = new_node;
        }
        element_count++;
    }

    void dequeue() {
        if (!head_node) {
            throw runtime_error("dequeue empty");
        }

        NodeType* old_head = head_node;
        head_node = head_node->next_node;
        
        if (!head_node) {
            tail_node = nullptr;
        }

        allocator_traits<NodeAllocator>::destroy(node_allocator, old_head);
        allocator_traits<NodeAllocator>::deallocate(node_allocator, old_head, 1);
        element_count--;
    }

    T& front() {
        if (!head_node) throw runtime_error("front empty");
        return head_node->value;
    }

    const T& front() const {
        if (!head_node) throw runtime_error("front empty");
        return head_node->value;
    }

    T& back() {
        if (!tail_node) throw runtime_error("back empty");
        return tail_node->value;
    }

    const T& back() const {
        if (!tail_node) throw runtime_error("back empty");
        return tail_node->value;
    }

    size_t size() const { 
        return element_count; 
    }

    bool empty() const { 
        return element_count == 0; 
    }

    iterator begin() { 
        return iterator(head_node); 
    }

    iterator end() { 
        return iterator(nullptr); 
    }

    ~CustomQueue() {
        while (!empty()) {
            dequeue();
        }
    }

    CustomQueue(const CustomQueue&) = delete;
    CustomQueue& operator=(const CustomQueue&) = delete;
};