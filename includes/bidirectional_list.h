#ifndef BIDIRECTIONAL_LIST_H
#define BIDIRECTIONAL_LIST_H

#include <memory_resource>
#include <iterator>

template<typename T>
class bidirectional_list {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        
        template<typename... Args>
        Node(Args&&... args) : data(std::forward<Args>(args)...), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t size_;
    std::pmr::polymorphic_allocator<Node> allocator;

public:
    class iterator {
    private:
        Node* current;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator(Node* node = nullptr) : current(node) {}

        reference operator*() const { return current->data; }
        pointer operator->() const { return &current->data; }

        iterator& operator++() {
            current = current->next;
            return *this;
        }

        iterator operator++(int) {
            iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const iterator& other) const { return current == other.current; }
        bool operator!=(const iterator& other) const { return current != other.current; }

        friend class bidirectional_list;
    };

    bidirectional_list(std::pmr::memory_resource* resource = std::pmr::get_default_resource())
        : head(nullptr), tail(nullptr), size_(0), allocator(resource) {}

    ~bidirectional_list() {
        clear();
    }

    void push_back(const T& value) {
        Node* new_node = allocator.allocate(1);
        allocator.construct(new_node, value);
        
        if (!head) {
            head = tail = new_node;
        } else {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
        size_++;
    }

    template<typename... Args>
    void emplace_back(Args&&... args) {
        Node* new_node = allocator.allocate(1);
        allocator.construct(new_node, std::forward<Args>(args)...);
        
        if (!head) {
            head = tail = new_node;
        } else {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
        size_++;
    }

    void push_front(const T& value) {
        Node* new_node = allocator.allocate(1);
        allocator.construct(new_node, value);
        
        if (!head) {
            head = tail = new_node;
        } else {
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }
        size_++;
    }

    void pop_back() {
        if (!tail) return;
        
        Node* to_delete = tail;
        tail = tail->prev;
        if (tail) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
        
        allocator.destroy(to_delete);
        allocator.deallocate(to_delete, 1);
        size_--;
    }

    void pop_front() {
        if (!head) return;
        
        Node* to_delete = head;
        head = head->next;
        if (head) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        
        allocator.destroy(to_delete);
        allocator.deallocate(to_delete, 1);
        size_--;
    }

    void clear() {
        while (head) {
            pop_front();
        }
    }

    iterator begin() { return iterator(head); }
    iterator end() { return iterator(nullptr); }

    bool empty() const { return size_ == 0; }
    size_t size() const { return size_; }

    T& front() { return head->data; }
    T& back() { return tail->data; }
};

#endif