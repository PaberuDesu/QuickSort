#pragma once

#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <new>
#include <utility>

template <typename T>
class Array final {
public:
    Array() : Array(8) {}

    explicit Array(int capacity) : capacity_(capacity) {
        static_assert(alignof(T) <= alignof(std::max_align_t),
                      "malloc cannot guarantee extended alignment");
        if (capacity < 0 || static_cast<std::size_t>(capacity) >
                                std::numeric_limits<std::size_t>::max() / sizeof(T))
            throw std::bad_array_new_length();
        if (capacity == 0) return;
        data_ = static_cast<T*>(std::malloc(sizeof(T) * capacity));
        if (!data_) throw std::bad_alloc();
    }

    Array(const Array& other) : Array(other.capacity_) {
        for (; size_ < other.size_; ++size_)
            ::new (data_ + size_) T(other[size_]);
    }

    Array(Array&& other) noexcept { swap(other); }

    Array& operator=(Array other) noexcept {
        swap(other);
        return *this;
    }

    ~Array() {
        while (size_ > 0) data_[--size_].~T();
        std::free(data_);
    }

    int size() const { return size_; }

    T& operator[](int index) {
        assert(index >= 0 && index < size_);
        return data_[index];
    }

    const T& operator[](int index) const {
        assert(index >= 0 && index < size_);
        return data_[index];
    }

    int insert(const T& value) { return insert(size_, value); }

    int insert(int index, const T& value) {
        assert(index >= 0 && index <= size_);
        if (index == size_ && size_ < capacity_) {
            ::new (data_ + size_) T(value);
            return size_++;
        }

        // value may refer to an element about to move.
        T saved(value);
        if (size_ == capacity_) grow();

        int hole = size_;
        try {
            for (; hole > index; --hole) relocate(hole, hole - 1);
            ::new (data_ + index) T(std::move_if_noexcept(saved));
        } catch (...) {
            discardAfterHole(hole, size_ + 1);
            throw;
        }
        ++size_;
        return index;
    }

    void remove(int index) {
        assert(index >= 0 && index < size_);
        data_[index].~T();
        int hole = index;
        try {
            for (; hole < size_ - 1; ++hole) relocate(hole, hole + 1);
        } catch (...) {
            discardAfterHole(hole, size_);
            throw;
        }
        --size_;
    }

    class ConstIterator {
    public:
        ConstIterator(const Array& array, bool reverse)
            : array_(array), index_(reverse ? array.size() - 1 : 0),
              step_(reverse ? -1 : 1) {}

        const T& get() const { return array_[index_]; }
        void next() { index_ += step_; }
        bool hasNext() const { return index_ >= 0 && index_ < array_.size(); }

    protected:
        const Array& array_;
        int index_;
        int step_;
    };

    class Iterator final : public ConstIterator {
    public:
        Iterator(Array& array, bool reverse)
            : ConstIterator(array, reverse), writable_(array) {}

        void set(const T& value) { writable_[this->index_] = value; }

    private:
        Array& writable_;
    };

    Iterator iterator() { return Iterator(*this, false); }
    ConstIterator iterator() const { return ConstIterator(*this, false); }
    Iterator reverseIterator() { return Iterator(*this, true); }
    ConstIterator reverseIterator() const { return ConstIterator(*this, true); }

private:
    T* data_ = nullptr;
    int size_ = 0;
    int capacity_ = 0;

    void swap(Array& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    void grow() {
        if (capacity_ > std::numeric_limits<int>::max() / 2)
            throw std::bad_array_new_length();
        Array larger(capacity_ == 0 ? 1 : capacity_ * 2);
        for (int i = 0; i < size_; ++i) {
            ::new (larger.data_ + i) T(std::move_if_noexcept(data_[i]));
            ++larger.size_;
        }
        swap(larger);
    }

    void relocate(int to, int from) {
        ::new (data_ + to) T(std::move_if_noexcept(data_[from]));
        data_[from].~T();
    }

    // If a shift throws, keep only the contiguous prefix of live objects.
    void discardAfterHole(int hole, int end) {
        for (int i = hole + 1; i < end; ++i) data_[i].~T();
        size_ = hole;
    }
};
