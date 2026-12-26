#include <iostream>
#include <chrono>
#include <iomanip>
#include "Student.h"
#include "DynamicArray.h"
#include "BST.h"
#include "Sorting.h"
#include "Searching.h"

void runBenchmark() {
    int sizes[] = {100, 1000, 10000};
    std::cout << "\n================ BENCHMARK HIEU NANG (Don vi: microsecond) ================\n";
    std::cout << std::left << std::setw(10) << "N"
              << std::setw(15) << "SelectionSort"
              << std::setw(12) << "MergeSort"
              << std::setw(12) << "QuickSort"
              << std::setw(14) << "LinearSearch"
              << std::setw(14) << "BinarySearch"
              << "BST Search\n";
    std::cout << std::string(88, '-') << "\n";

    for (int n : sizes) {
        std::string filename = "data/students_" + std::to_string(n) + ".csv";
        generateRandomCSV(filename, n);

        int cap = n, size = 0;
        Student* base = new Student[cap];
        loadFromCSV(filename, base, size, cap);

        auto copyArr = [&](Student*& dst) {
            dst = new Student[size];
            for (int i = 0; i < size; ++i) dst[i] = base[i];
        };

        Student *a1, *a2, *a3;
        copyArr(a1); copyArr(a2); copyArr(a3);

        auto t1 = std::chrono::high_resolution_clock::now();
        selectionSort(a1, size, BY_AVERAGE_SCORE, false);
        auto t2 = std::chrono::high_resolution_clock::now();
        auto selTime = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

        t1 = std::chrono::high_resolution_clock::now();
        mergeSort(a2, 0, size - 1, BY_AVERAGE_SCORE, false);
        t2 = std::chrono::high_resolution_clock::now();
        auto merTime = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

        t1 = std::chrono::high_resolution_clock::now();
        quickSort(a3, 0, size - 1, BY_AVERAGE_SCORE, false);
        t2 = std::chrono::high_resolution_clock::now();
        auto quiTime = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

        std::string target = base[size - 1].studentID;
        t1 = std::chrono::high_resolution_clock::now();
        linearSearchByID(base, size, target);
        t2 = std::chrono::high_resolution_clock::now();
        auto linTime = std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count() / 1000.0;

        quickSort(base, 0, size - 1, BY_STUDENT_ID, true);
        t1 = std::chrono::high_resolution_clock::now();
        binarySearchByID(base, size, target);
        t2 = std::chrono::high_resolution_clock::now();
        auto binTime = std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count() / 1000.0;

        StudentBST bst;
        for (int i = 0; i < size; ++i) bst.insert(base[i]);
        t1 = std::chrono::high_resolution_clock::now();
        bst.searchByID(target);
        t2 = std::chrono::high_resolution_clock::now();
        auto bstTime = std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count() / 1000.0;

        std::cout << std::left << std::setw(10) << n
                  << std::setw(15) << selTime
                  << std::setw(12) << merTime
                  << std::setw(12) << quiTime
                  << std::setw(14) << std::fixed << std::setprecision(2) << linTime
                  << std::setw(14) << binTime
                  << bstTime << "\n";

        delete[] base; delete[] a1; delete[] a2; delete[] a3;
    }
}

int main() {
    DynamicArray arr;
    StudentBST bst;
    int choice;

    do {
        std::cout << "\n===== QUAN LY KET QUA HOC TAP SINH VIEN =====\n";
        std::cout << "1. Sinh du lieu ngau nhien (100 / 1000 / 10000 SV)\n";
        std::cout << "2. Doc du lieu tu file CSV\n";
        std::cout << "3. Hien thi danh sach (toi da 20 dong)\n";
        std::cout << "4. Them sinh vien moi\n";
        std::cout << "5. Cap nhat thong tin sinh vien theo Ma SV\n";
        std::cout << "6. Xoa sinh vien theo Ma SV\n";
        std::cout << "7. Tim kiem theo Ma SV (BST / Linear / Binary)\n";
        std::cout << "8. Tim kiem theo Ten (Linear Search)\n";
        std::cout << "9. Tim sinh vien theo khoang diem TB [min, max]\n";
        std::cout << "10. Sap xep theo DTB giam dan (Quick Sort) & Top 10\n";
        std::cout << "11. Thong ke xep loai & SV DTB cao nhat tung lop\n";
        std::cout << "12. Chay Benchmark do hieu nang (100 - 1.000 - 10.000)\n";
        std::cout << "0. Thoat\n";
        std::cout << "Chon chuc nang: ";
        std::cin >> choice;

        if (choice == 1) {
            generateRandomCSV("data/students_100.csv", 100);
            generateRandomCSV("data/students_1000.csv", 1000);
            generateRandomCSV("data/students_10000.csv", 10000);
        } else if (choice == 2) {
            std::string file;
            std::cout << "Nhap ten file (VD: data/students_100.csv): ";
            std::cin >> file;
            Student* temp = new Student[100];
            int size = 0, cap = 100;
            loadFromCSV(file, temp, size, cap);
            for (int i = 0; i < size; ++i) {
                arr.pushBack(temp[i]);
                bst.insert(temp[i]);
            }
            delete[] temp;
            std::cout << "Da nap " << size << " sinh vien vao DynamicArray & BST.\n";
        } else if (choice == 3) {
            arr.displayAll(20);
        } else if (choice == 4) {
            Student s;
            std::cout << "Ma SV: "; std::cin >> s.studentID;
            std::cin.ignore();
            std::cout << "Ho ten: "; std::getline(std::cin, s.fullName);
            std::cout << "Lop: "; std::cin >> s.className;
            std::cout << "Diem 3 mon: "; std::cin >> s.subject1 >> s.subject2 >> s.subject3;
            s.calculateResult();
            arr.pushBack(s);
            bst.insert(s);
            std::cout << "Them thanh cong!\n";
        } else if (choice == 5) {
            std::string id;
            std::cout << "Nhap Ma SV can cap nhat: "; std::cin >> id;
            if (!bst.searchByID(id)) {
                std::cout << "Khong tim thay sinh vien co Ma SV: " << id << "\n";
            } else {
                Student updated;
                updated.studentID = id;
                std::cin.ignore();
                std::cout << "Ho ten moi: "; std::getline(std::cin, updated.fullName);
                std::cout << "Lop moi: "; std::cin >> updated.className;
                std::cout << "Diem 3 mon moi: "; std::cin >> updated.subject1 >> updated.subject2 >> updated.subject3;
                updated.calculateResult();
                arr.updateByID(id, updated);
                bst.insert(updated); // BST::insert tu dong cap nhat neu trung studentID
                std::cout << "Cap nhat thanh cong!\n";
            }
        } else if (choice == 6) {
            std::string id;
            std::cout << "Nhap Ma SV can xoa: "; std::cin >> id;
            bool okArr = arr.removeByID(id);
            bool okBst = bst.removeByID(id);
            if (okArr || okBst) {
                std::cout << "Da xoa sinh vien " << id << " khoi DynamicArray & BST.\n";
            } else {
                std::cout << "Khong tim thay sinh vien de xoa!\n";
            }
        } else if (choice == 7) {
            std::string id;
            std::cout << "Nhap Ma SV can tim: "; std::cin >> id;
            BSTNode* node = bst.searchByID(id);
            if (node) node->data.print();
            else std::cout << "Khong tim thay!\n";
        } else if (choice == 8) {
            std::string kw;
            std::cin.ignore();
            std::cout << "Nhap ten can tim: "; std::getline(std::cin, kw);
            linearSearchByName(arr.getData(), arr.getSize(), kw);
        } else if (choice == 9) {
            float minScore, maxScore;
            std::cout << "Nhap diem min va max (VD: 7.0 9.0): ";
            std::cin >> minScore >> maxScore;
            bst.findStudentsInScoreRange(minScore, maxScore);
        } else if (choice == 10) {
            quickSort(arr.getData(), 0, arr.getSize() - 1, BY_AVERAGE_SCORE, false);
            displayTop10(arr.getData(), arr.getSize());
        } else if (choice == 11) {
            arr.statByAcademicRank();
            arr.findHighestInEachClass();
        } else if (choice == 12) {
            runBenchmark();
        }
    } while (choice != 0);

    return 0;
}