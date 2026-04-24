#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace maumau {

/**
 * Minimal LIFO stack backed by a manually-managed dynamic array.
 *
 * Implemented from scratch (no std::stack) to satisfy the project's
 * requirement of providing a custom stack used by both the draw pile
 * (monte) and the discard pile (lixo).
 *
 * Complexity: push / pop / top — amortized O(1).
 */
template <typename T>
class Stack {
public:
    Stack() = default;

    Stack(const Stack& other) { copy_from(other); }
    Stack& operator=(const Stack& other) {
        if (this != &other) { clear(); release(); copy_from(other); }
        return *this;
    }
    Stack(Stack&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = other.capacity_ = 0;
    }
    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            clear(); release();
            data_ = other.data_; size_ = other.size_; capacity_ = other.capacity_;
            other.data_ = nullptr; other.size_ = other.capacity_ = 0;
        }
        return *this;
    }
    ~Stack() { clear(); release(); }

    void push(const T& value) { ensure_capacity(size_ + 1); new (data_ + size_) T(value); ++size_; }
    void push(T&& value)      { ensure_capacity(size_ + 1); new (data_ + size_) T(std::move(value)); ++size_; }

    T pop() {
        if (size_ == 0) throw std::out_of_range("Stack::pop on empty stack");
        T value = std::move(data_[size_ - 1]);
        data_[size_ - 1].~T();
        --size_;
        return value;
    }

    const T& top() const {
        if (size_ == 0) throw std::out_of_range("Stack::top on empty stack");
        return data_[size_ - 1];
    }

    bool   empty() const noexcept { return size_ == 0; }
    std::size_t size() const noexcept { return size_; }

    void clear() noexcept {
        for (std::size_t i = 0; i < size_; ++i) data_[i].~T();
        size_ = 0;
    }

    /** Destructive: pops everything into `out` in reverse order (bottom first). */
    template <typename Fn>
    void drain_reverse(Fn visit) {
        for (std::size_t i = 0; i < size_; ++i) visit(data_[i]);
        clear();
    }

    /** Random access from the bottom — used to rebuild the draw pile. */
    const T& at(std::size_t i) const { return data_[i]; }

private:
    T*          data_     = nullptr;
    std::size_t size_     = 0;
    std::size_t capacity_ = 0;

    void ensure_capacity(std::size_t needed) {
        if (needed <= capacity_) return;
        std::size_t new_cap = capacity_ == 0 ? 16 : capacity_ * 2;
        while (new_cap < needed) new_cap *= 2;
        T* new_data = static_cast<T*>(::operator new(new_cap * sizeof(T)));
        for (std::size_t i = 0; i < size_; ++i) {
            new (new_data + i) T(std::move(data_[i]));
            data_[i].~T();
        }
        ::operator delete(data_);
        data_ = new_data;
        capacity_ = new_cap;
    }

    void release() noexcept {
        ::operator delete(data_);
        data_ = nullptr;
        capacity_ = 0;
    }

    void copy_from(const Stack& other) {
        ensure_capacity(other.size_);
        for (std::size_t i = 0; i < other.size_; ++i) new (data_ + i) T(other.data_[i]);
        size_ = other.size_;
    }
};

} // namespace maumau
