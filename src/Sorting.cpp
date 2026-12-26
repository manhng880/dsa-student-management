#include "Sorting.h"
#include <iostream>

bool compareStudents(const Student& a, const Student& b, SortCriteria criteria, bool ascending) {
    bool less = false;
    switch (criteria) {
        case BY_AVERAGE_SCORE: less = (a.averageScore < b.averageScore); break;
        case BY_FULL_NAME:     less = (a.fullName < b.fullName); break;
        case BY_STUDENT_ID:    less = (a.studentID < b.studentID); break;
    }
    return ascending ? less : !less;
}

static void swapStudent(Student& a, Student& b) {
    Student temp = a;
    a = b;
    b = temp;
}

void selectionSort(Student* arr, int size, SortCriteria criteria, bool ascending) {
    for (int i = 0; i < size - 1; ++i) {
        int bestIdx = i;
        for (int j = i + 1; j < size; ++j) {
            if (compareStudents(arr[j], arr[bestIdx], criteria, ascending)) {
                bestIdx = j;
            }
        }
        if (bestIdx != i) {
            swapStudent(arr[i], arr[bestIdx]);
        }
    }
}

static void merge(Student* arr, int left, int mid, int right, SortCriteria criteria, bool ascending) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Student* L = new Student[n1];
    Student* R = new Student[n2];

    for (int i = 0; i < n1; ++i) L[i] = arr[left + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (compareStudents(L[i], R[j], criteria, ascending)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(Student* arr, int left, int right, SortCriteria criteria, bool ascending) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid, criteria, ascending);
    mergeSort(arr, mid + 1, right, criteria, ascending);
    merge(arr, left, mid, right, criteria, ascending);
}

static int partition(Student* arr, int low, int high, SortCriteria criteria, bool ascending) {
    Student pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (compareStudents(arr[j], pivot, criteria, ascending)) {
            ++i;
            swapStudent(arr[i], arr[j]);
        }
    }
    swapStudent(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(Student* arr, int low, int high, SortCriteria criteria, bool ascending) {
    if (low < high) {
        int pi = partition(arr, low, high, criteria, ascending);
        quickSort(arr, low, pi - 1, criteria, ascending);
        quickSort(arr, pi + 1, high, criteria, ascending);
    }
}

void displayTop10(Student* arr, int size) {
    if (size == 0) return;
    Student* copy = new Student[size];
    for (int i = 0; i < size; ++i) copy[i] = arr[i];

    quickSort(copy, 0, size - 1, BY_AVERAGE_SCORE, false);
    int top = (size < 10) ? size : 10;
    std::cout << "\n=== TOP " << top << " SINH VIEN DIEM TB CAO NHAT ===\n";
    for (int i = 0; i < top; ++i) {
        copy[i].print();
    }
    delete[] copy;
}