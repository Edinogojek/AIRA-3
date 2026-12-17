#pragma once

#include <cstddef>
#include <utility>

constexpr std::ptrdiff_t INSERTION_SORT_THRESHOLD = 16;

template <typename T, typename Compare>
void insertion_sort(T* first, T* last, Compare comp) {
    if (last - first <= 1) {
        return;
    }
    for (T* i = first + 1; i < last; ++i) {
        T key = std::move(*i);
        T* j = i;
        while (j > first && comp(key, *(j - 1))) {
            *j = std::move(*(j - 1));
            --j;
        }
        *j = std::move(key);
    }
}

template <typename T, typename Compare>
T* safe_hoare_partition(T* first, T* last, Compare comp) {
    T* last_elem = last - 1;
    T* mid = first + (last_elem - first) / 2;

    if (comp(*mid, *first)) std::swap(*first, *mid);
    if (comp(*last_elem, *first)) std::swap(*first, *last_elem);
    if (comp(*last_elem, *mid)) std::swap(*mid, *last_elem);

    T* pivot_pos = mid;
    T* i = first - 1;
    T* j = last;

    while (true) {
        do {
            ++i;
        } while (comp(*i, *pivot_pos));

        do {
            --j;
        } while (comp(*pivot_pos, *j));

        if (i >= j) {
            return j + 1;
        }

        std::swap(*i, *j);
        if (pivot_pos == i) {
            pivot_pos = j;
        }
        else if (pivot_pos == j) {
            pivot_pos = i;
        }
    }
}

template <typename T, typename Compare>
void quick_sort_pure(T* first, T* last, Compare comp) {
    while (last - first > 1) {
        T* cut = safe_hoare_partition(first, last, comp);
        if (cut - first < last - cut) {
            quick_sort_pure(first, cut, comp);
            first = cut;
        }
        else {
            quick_sort_pure(cut, last, comp);
            last = cut;
        }
    }
}

template <typename T, typename Compare>
void sort(T* first, T* last, Compare comp) {
    if (first == nullptr || last == nullptr || last - first <= 1) {
        return;
    }

    while (last - first > INSERTION_SORT_THRESHOLD) {
        T* cut = safe_hoare_partition(first, last, comp);

        if (cut - first < last - cut) {
            sort(first, cut, comp);
            first = cut;
        }
        else {
            sort(cut, last, comp);
            last = cut;
        }
    }
    insertion_sort(first, last, comp);
}
