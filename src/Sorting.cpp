#include "Sorting.h"
#include <iostream>
#include <cstdlib>

bool compareStudents(const Student& a, const Student& b, SortCriteria criteria, bool ascending) {
    const Student& x = ascending ? a : b;
    const Student& y = ascending ? b : a;
    switch (criteria) {
        case BY_AVERAGE_SCORE: return x.averageScore < y.averageScore;
        case BY_FULL_NAME:     return x.fullName < y.fullName;
        case BY_STUDENT_ID:    return x.studentID < y.studentID;
    }
    return false;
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
        // Bằng nhau thì lấy bên trái trước (sắp xếp ổn định)
        if (!compareStudents(R[j], L[i], criteria, ascending)) {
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

// Quick Sort chia 3 phần (nhỏ hơn, bằng, lớn hơn pivot), pivot ngẫu nhiên
void quickSort(Student* arr, int low, int high, SortCriteria criteria, bool ascending) {
    if (low >= high) return;
    Student pivot = arr[low + std::rand() % (high - low + 1)];
    int lt = low, i = low, gt = high;
    while (i <= gt) {
        if (compareStudents(arr[i], pivot, criteria, ascending))
            swapStudent(arr[lt++], arr[i++]);
        else if (compareStudents(pivot, arr[i], criteria, ascending))
            swapStudent(arr[i], arr[gt--]);
        else
            ++i;
    }
    quickSort(arr, low, lt - 1, criteria, ascending);
    quickSort(arr, gt + 1, high, criteria, ascending);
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