#include "Searching.h"
#include <iostream>

int linearSearchByID(const Student* arr, int size, const std::string& targetID) {
    for (int i = 0; i < size; ++i) {
        if (arr[i].studentID == targetID) {
            return i;
        }
    }
    return -1;
}

void linearSearchByName(const Student* arr, int size, const std::string& keyword) {
    int count = 0;
    std::cout << "\n=== KET QUA TIM KIEM THEO TEN: \"" << keyword << "\" ===\n";
    for (int i = 0; i < size; ++i) {
        if (arr[i].fullName.find(keyword) != std::string::npos) {
            arr[i].print();
            ++count;
        }
    }
    if (count == 0) std::cout << "Khong tim thay sinh vien nao!\n";
}

int binarySearchByID(const Student* arr, int size, const std::string& targetID) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid].studentID == targetID) return mid;
        if (arr[mid].studentID < targetID) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

void findByScoreRange(const Student* arr, int size, float minScore, float maxScore) {
    int count = 0;
    std::cout << "\n=== SINH VIEN CO DIEM TB TU " << minScore << " DEN " << maxScore << " ===\n";
    for (int i = 0; i < size; ++i) {
        if (arr[i].averageScore >= minScore && arr[i].averageScore <= maxScore) {
            arr[i].print();
            ++count;
        }
    }
    if (count == 0) std::cout << "Khong co sinh vien nao trong khoang diem nay!\n";
}