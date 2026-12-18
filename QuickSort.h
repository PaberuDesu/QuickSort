#pragma once

#include <memory>
#include <utility>

namespace quick_sort {
constexpr int insertionLimit = 80;

template<typename T>
void exchangeValues(T& a, T& b) {
    if (std::addressof(a) == std::addressof(b)) return;
    T temp = std::move(a);
    a = std::move(b);
    b = std::move(temp);
}

template<typename T, typename Compare>
void insertionSort(T* first, T* last, Compare& comp) {
    for (T* p = first + 1; p < last; ++p) {
        T value = std::move(*p);
        T* hole = p;
        while (hole > first && comp(value, hole[-1])) {
            *hole = std::move(hole[-1]);
            --hole;
        }
        *hole = std::move(value);
    }
}

// Для трёх и более элементов. Границы служат ограничителями поиска.
template<typename T, typename Compare>
T* partitionRange(T* first, T* last, Compare& comp) {
    T* middle = first + (last - first) / 2;
    T* end = last - 1;
    if (comp(*middle, *first)) exchangeValues(*middle, *first);
    if (comp(*end, *first)) exchangeValues(*end, *first);
    if (comp(*end, *middle)) exchangeValues(*end, *middle);

    // Медиана остаётся на месте до завершения обоих проходов.
    T* pivot = end - 1;
    exchangeValues(*middle, *pivot);
    T* left = first;
    T* right = pivot;
    while (true) {
        do { ++left; } while (comp(*left, *pivot));
        do { --right; } while (comp(*pivot, *right));
        if (left >= right) break;
        exchangeValues(*left, *right);
    }
    exchangeValues(*left, *pivot);
    return left;
}

template<typename T, typename Compare>
void quickSort(T* first, T* last, Compare& comp, int limit) {
    while (last - first > limit) {
        T* pivot = partitionRange(first, last, comp);
        if (pivot - first < last - (pivot + 1)) {
            quickSort(first, pivot, comp, limit);
            first = pivot + 1;
        } else {
            quickSort(pivot + 1, last, comp, limit);
            last = pivot;
        }
    }
    if (last - first == 2) {
        if (comp(first[1], first[0])) exchangeValues(first[0], first[1]);
    } else if (last - first > 2) {
        insertionSort(first, last, comp);
    }
}
} // namespace quick_sort

template<typename T, typename Compare>
void sort(T* first, T* last, Compare comp) {
    if (first != last)
        quick_sort::quickSort(first, last, comp, quick_sort::insertionLimit);
}

// Дополнительное задание. Array из второй работы хранит элементы подряд.
template<typename T> class Array;

template<typename T, typename Compare>
void sort(Array<T>& array, Compare comp) {
    if (array.size() > 1)
        ::sort(std::addressof(array[0]), std::addressof(array[0]) + array.size(), comp);
}

