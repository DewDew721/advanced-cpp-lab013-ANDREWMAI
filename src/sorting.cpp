#include "project/sorting.h"

#include <algorithm>
#include <stdexcept>

std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int>& values) {
    if (values.empty()) {
        return {};
    }

    int size = static_cast<int>(values.size());
    std::vector<int> sorted_values = values;
    mergeSortRecursive(sorted_values, 0, size - 1);
    return sorted_values;
}

std::vector<int> SortingAlgorithms::quickSort(const std::vector<int>& values) {
    if (values.empty()) {
        return {};
    }

    int size = static_cast<int>(values.size());
    std::vector<int> sorted_values = values;
    quickSortRecursive(sorted_values, 0, size - 1);
    return sorted_values;
}

bool SortingAlgorithms::isSorted(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

void SortingAlgorithms::mergeSortRecursive(std::vector<int>& values, std::size_t left, std::size_t right) {
    if (left >= right) {
        return;
    }

    if (left < right) {
        std::size_t mid = left + (right - left) / 2;
        mergeSortRecursive(values, left, mid);
        mergeSortRecursive(values, mid + 1, right);
        merge(values, left, mid, right);
    }
}

void SortingAlgorithms::merge(std::vector<int>& values, std::size_t left, std::size_t mid, std::size_t right) {
    std::size_t n1 = mid - left + 1;
    std::size_t n2 = right - mid;

    std::vector<int> left_arr(n1);
    std::vector<int> right_arr(n2);

    for (std::size_t i = 0; i < n1; ++i) {
        left_arr[i] = values[left + i];
    }
    for (std::size_t i = 0; i < n2; ++i) {
        right_arr[i] = values[mid + 1 + i];
    }

    std::size_t i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (left_arr[i] <= right_arr[j]) {
            values[k] = left_arr[i];
            ++i;
        } else {
            values[k] = right_arr[j];
            ++j;
        }
        ++k;
    }

    while (i < n1) {
        values[k] = left_arr[i];
        ++i;
        ++k;
    }

    while (j < n2) {
        values[k] = right_arr[j];
        ++j;
        ++k;
    }
}

void SortingAlgorithms::quickSortRecursive(std::vector<int>& values, int low, int high) {
    if (low < high)
    {
        int pivot_index = partition(values, low, high);
        quickSortRecursive(values, low, pivot_index - 1);
        quickSortRecursive(values, pivot_index + 1, high);
    }
}

int SortingAlgorithms::partition(std::vector<int>& values, int low, int high) {
    int pivot = values[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (values[j] <= pivot) {
            ++i;
            std::swap(values[i], values[j]);
        }
    }
    std::swap(values[i + 1], values[high]);
    return i + 1;
}
