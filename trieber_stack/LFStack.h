#pragma once

#include <atomic>
#include <optional>
#include <cstdint>

template <typename T>
class LockFreeStack {
private:
    struct Node {
        T value;
        Node* next;

        explicit Node(const T& v)
            : value(v), next(nullptr) {}
    };

    struct TaggedPtr {
        Node* ptr;
        uint64_t tag;

        bool operator==(const TaggedPtr& other) const {
            return ptr == other.ptr && tag == other.tag;
        }
    };

    std::atomic<TaggedPtr> head;

public:
    LockFreeStack() {
        head.store({nullptr, 0}, std::memory_order_relaxed);
    }

    ~LockFreeStack() {
        while (pop());
    }

    void push(const T& value) {
        Node* new_node = new Node(value);

        TaggedPtr old_head = head.load(std::memory_order_relaxed);
        TaggedPtr new_head;

        do {
            new_node->next = old_head.ptr;
            new_head.ptr = new_node;
            new_head.tag = old_head.tag + 1;

        } while (!head.compare_exchange_weak(
            old_head,
            new_head,
            std::memory_order_release,
            std::memory_order_relaxed
        ));
    }

    std::optional<T> pop() {
        TaggedPtr old_head = head.load(std::memory_order_acquire);
        TaggedPtr new_head;

        while (old_head.ptr) {
            Node* node = old_head.ptr;

            new_head.ptr = node->next;
            new_head.tag = old_head.tag + 1;

            if (head.compare_exchange_weak(
                old_head,
                new_head,
                std::memory_order_acquire,
                std::memory_order_relaxed
            )) {
                T value = node->value;
                delete node;
                return value;
            }
        }

        return std::nullopt;
    }
};
