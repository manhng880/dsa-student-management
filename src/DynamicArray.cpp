#include "DynamicArray.h"
#include <iostream>
#include <iomanip>

DynamicArray::DynamicArray(int initialCapacity) : size(0), capacity(initialCapacity) {
    data = new Student[capacity];
}

DynamicArray::~DynamicArray() {
    delete[] data;
}

void DynamicArray::resize(int newCapacity) {
    Student* newData = new Student[newCapacity];
    for (int i = 0; i < size; ++i) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void DynamicArray::pushBack(const Student& s) {
    if (size >= capacity) {
        resize(capacity * 2);
    }
    data[size++] = s;
}

bool DynamicArray::updateByID(const std::string& id, const Student& updated) {
    for (int i = 0; i < size; ++i) {
        if (data[i].studentID == id) {
            data[i] = updated;
            data[i].calculateResult();
            return true;
        }
    }
    return false;
}

bool DynamicArray::removeByID(const std::string& id) {
    int idx = -1;
    for (int i = 0; i < size; ++i) {
        if (data[i].studentID == id) {
            idx = i;
            break;
        }
    }
    if (idx == -1) return false;
    for (int i = idx; i < size - 1; ++i) {
        data[i] = data[i + 1];
    }
    --size;
    return true;
}

void DynamicArray::displayAll(int limit) const {
    int showCount = (limit > 0 && limit < size) ? limit : size;
    std::cout << std::left << std::setw(10) << "Ma SV"
              << std::setw(25) << "Ho Ten"
              << std::setw(12) << "Lop"
              << std::setw(7) << "Mon 1"
              << std::setw(7) << "Mon 2"
              << std::setw(7) << "Mon 3"
              << std::setw(8) << "DTB"
              << "Xep Loai\n";
    std::cout << std::string(85, '-') << "\n";
    for (int i = 0; i < showCount; ++i) {
        data[i].print();
    }
    if (size > showCount) {
        std::cout << "... (Dang hien thi " << showCount << "/" << size << " sinh vien)\n";
    }
}

void DynamicArray::statByAcademicRank() const {
    int gioi = 0, kha = 0, tb = 0, yeu = 0;
    for (int i = 0; i < size; ++i) {
        if (data[i].academicRank == "Gioi") ++gioi;
        else if (data[i].academicRank == "Kha") ++kha;
        else if (data[i].academicRank == "Trung binh") ++tb;
        else ++yeu;
    }
    std::cout << "\n=== THONG KE XEP LOAI HOC TAP (Tong: " << size << " SV) ===\n";
    std::cout << "Gioi       : " << gioi << "\n";
    std::cout << "Kha        : " << kha << "\n";
    std::cout << "Trung binh : " << tb << "\n";
    std::cout << "Yeu        : " << yeu << "\n";
}

void DynamicArray::findHighestInEachClass() const {
    if (size == 0) return;
    std::string* classList = new std::string[size];
    Student* bestStudent = new Student[size];
    int classCount = 0;

    for (int i = 0; i < size; ++i) {
        int found = -1;
        for (int j = 0; j < classCount; ++j) {
            if (classList[j] == data[i].className) {
                found = j;
                break;
            }
        }
        if (found == -1) {
            classList[classCount] = data[i].className;
            bestStudent[classCount] = data[i];
            ++classCount;
        } else if (data[i].averageScore > bestStudent[found].averageScore) {
            bestStudent[found] = data[i];
        }
    }

    std::cout << "\n=== SINH VIEN DIEM TB CAO NHAT TUNG LOP ===\n";
    for (int i = 0; i < classCount; ++i) {
        bestStudent[i].print();
    }
    delete[] classList;
    delete[] bestStudent;
}