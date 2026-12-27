#include<iostream>
#include <vector>
#include "sorting.h"
#include <algorithm>

static void reportSwap(int i, int j) {

    selectedIdx = i;
    otherIdx = j;
    ready.release();
    value.acquire();
}

static void finishSort() {

    completed = true;
    ready.release();
}

// --- BUBBLE SORT ---

void bubble_sort(std::vector<int>& vec) {

    for (auto it = vec.begin(); it != vec.end() - 1; it++) {
        bool isSwap = false;

        for (auto jt = vec.begin(); jt != vec.end() - (it - vec.begin()) - 1; jt++) {
            if (*jt > *(jt + 1)) {

                reportSwap(jt - vec.begin(), (jt + 1) - vec.begin());
                std::swap(*jt, *(jt + 1));
                isSwap = true;
            }
        }
        if (!isSwap) {
            break;
        }
    }

    finishSort();
}

// --- SELECTION SORT ---

void selection_sort(std::vector<int>& vec) {

    for (auto it = vec.begin(); it != vec.end() - 1; it++) {
        auto min = it;

        for (auto jt = it + 1; jt != vec.end(); jt++) {
            if (*jt < *min)
                min = jt;
        }

        if (min != it) {
            reportSwap(it - vec.begin(), min - vec.begin());
            std::swap(*it, *min);
        }
    }

    finishSort();
}

// --- INSERTION SORT ---

void insertion_sort(std::vector<int>& vec) {

    for (auto it = vec.begin() + 1; it != vec.end(); it++) {

        int curr = *it;
        auto prev = it;

        while (prev != vec.begin() && *(prev - 1) > curr) {
            reportSwap((prev - 1) - vec.begin(), prev - vec.begin());
            
            *prev = *(prev - 1);
            prev--;
        }

        *prev = curr;
    }

    finishSort();
}

// --- MERGE SORT ---

static void merge(std::vector<int>& vec, int st, int mid, int end) {
    std::vector<int> temp;
    int i = st;
    int j = mid + 1;

    while (i <= mid && j <= end) {
        if (vec[i] <= vec[j]) {
            temp.push_back(vec[i]);
            i++;
        } else {
            temp.push_back(vec[j]);
            j++;
        }
    }
    while (i <= mid) {
        temp.push_back(vec[i]);
        i++;
    }
    while (j <= end) {
        temp.push_back(vec[j]);
        j++;
    }
    for (int idx = 0; idx < temp.size(); idx++) {
        reportSwap(idx + st, idx + st);
        vec[idx + st] = temp[idx];
    }
}

static void mergeSort(std::vector<int>& vec, int st, int end) {
    if (st < end) {
        int mid = st + (end - st) / 2;
        mergeSort(vec, st, mid);
        mergeSort(vec, mid + 1, end);
        merge(vec, st, mid, end);
    }
}

void merge_sort(std::vector<int>& vec) {
    if (!vec.empty()) {
        mergeSort(vec, 0, vec.size() - 1);
    }
    finishSort();
}

// --- QUICK SORT ---

static int partition(std::vector<int>& vec, int st, int end) {
    int idx = st - 1;
    int pivot = vec[end];

    for (int j = st; j < end; j++) {
        if (vec[j] <= pivot) {
            idx++;
            reportSwap(j, idx);
            std::swap(vec[j], vec[idx]);
        }
    }
    idx++;
    reportSwap(end, idx);
    std::swap(vec[end], vec[idx]);
    return idx;
}

static void quickSort(std::vector<int>& vec, int st, int end) {
    if (st < end) {
        int pivIdx = partition(vec, st, end);
        quickSort(vec, st, pivIdx - 1);
        quickSort(vec, pivIdx + 1, end);
    }
}

void quick_sort(std::vector<int>& vec) {
    if (!vec.empty()) {
        quickSort(vec, 0, vec.size() - 1);
    }
    finishSort();
}