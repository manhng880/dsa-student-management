#include <iostream>
#include <chrono>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <limits>
#include "Student.h"
#include "DynamicArray.h"
#include "BST.h"
#include "Sorting.h"
#include "Searching.h"

// Nạp vào BST theo thứ tự ngẫu nhiên (Fisher-Yates) để cây không bị suy biến
void insertShuffled(StudentBST& bst, const Student* data, int size) {
    int* order = new int[size];
    for (int i = 0; i < size; ++i) order[i] = i;
    for (int i = size - 1; i > 0; --i) {
        int j = std::rand() % (i + 1);
        int t = order[i]; order[i] = order[j]; order[j] = t;
    }
    for (int i = 0; i < size; ++i) bst.insert(data[order[i]]);
    delete[] order;
}

// Thời gian trung bình một lần gọi (microsecond)
template <typename Func>
double averageTime(int runs, Func f) {
    auto t1 = std::chrono::steady_clock::now();
    for (int i = 0; i < runs; ++i) f(i);
    auto t2 = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::micro>(t2 - t1).count() / runs;
}

void runBenchmark() {
    const int sizes[] = {100, 1000, 10000};
    const int SEARCHES = 1000; // số lần tìm để lấy trung bình

    for (int n : sizes)
        generateRandomCSV("data/students_" + std::to_string(n) + ".csv", n);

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
        int cap = n, size = 0;
        Student* base = new Student[cap];
        loadFromCSV("data/students_" + std::to_string(n) + ".csv", base, size, cap);
        if (size == 0) {
            std::cout << "Khong co du lieu cho N = " << n << "\n";
            delete[] base;
            continue;
        }

        auto copyArr = [&]() {
            Student* dst = new Student[size];
            for (int i = 0; i < size; ++i) dst[i] = base[i];
            return dst;
        };
        Student* a1 = copyArr();
        Student* a2 = copyArr();
        Student* a3 = copyArr();

        double selTime = averageTime(1, [&](int) { selectionSort(a1, size, BY_AVERAGE_SCORE, false); });
        double merTime = averageTime(1, [&](int) { mergeSort(a2, 0, size - 1, BY_AVERAGE_SCORE, false); });
        double quiTime = averageTime(1, [&](int) { quickSort(a3, 0, size - 1, BY_AVERAGE_SCORE, false); });

        // Cả 3 thuật toán tìm kiếm dùng chung một bộ mã ngẫu nhiên
        std::string* targets = new std::string[SEARCHES];
        for (int i = 0; i < SEARCHES; ++i) targets[i] = base[std::rand() % size].studentID;

        StudentBST bst;
        insertShuffled(bst, base, size);
        double linTime = averageTime(SEARCHES, [&](int i) { linearSearchByID(base, size, targets[i]); });
        double bstTime = averageTime(SEARCHES, [&](int i) { bst.searchByID(targets[i]); });

        quickSort(base, 0, size - 1, BY_STUDENT_ID, true);
        double binTime = averageTime(SEARCHES, [&](int i) { binarySearchByID(base, size, targets[i]); });

        std::cout << std::left << std::fixed << std::setprecision(2)
                  << std::setw(10) << n
                  << std::setw(15) << selTime
                  << std::setw(12) << merTime
                  << std::setw(12) << quiTime
                  << std::setw(14) << linTime
                  << std::setw(14) << binTime
                  << bstTime << "\n";

        delete[] base; delete[] a1; delete[] a2; delete[] a3; delete[] targets;
    }
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Đọc 3 điểm, bắt nhập lại nếu sai kiểu hoặc ngoài [0, 10]
bool readScores(Student& s) {
    while (true) {
        std::cout << "Diem 3 mon (0 - 10): ";
        if (std::cin >> s.subject1 >> s.subject2 >> s.subject3 &&
            s.subject1 >= 0 && s.subject1 <= 10 &&
            s.subject2 >= 0 && s.subject2 <= 10 &&
            s.subject3 >= 0 && s.subject3 <= 10) return true;
        if (std::cin.eof()) return false;
        std::cout << "Diem khong hop le!\n";
        clearInput();
    }
}

int main() {
    DynamicArray arr;
    StudentBST bst;
    int choice = -1;

    do {
        std::cout << "\n===== QUAN LY KET QUA HOC TAP SINH VIEN =====\n";
        std::cout << "1. Sinh du lieu ngau nhien (100 / 1000 / 10000 SV)\n";
        std::cout << "2. Doc du lieu tu file CSV\n";
        std::cout << "3. Hien thi danh sach (toi da 20 dong)\n";
        std::cout << "4. Them sinh vien moi\n";
        std::cout << "5. Cap nhat thong tin sinh vien theo Ma SV\n";
        std::cout << "6. Xoa sinh vien theo Ma SV\n";
        std::cout << "7. Tim kiem theo Ma SV (BST)\n";
        std::cout << "8. Tim kiem theo Ten (Linear Search)\n";
        std::cout << "9. Tim sinh vien theo khoang diem TB [min, max]\n";
        std::cout << "10. Sap xep theo DTB giam dan (Quick Sort) & Top 10\n";
        std::cout << "11. Thong ke xep loai & SV DTB cao nhat tung lop\n";
        std::cout << "12. Chay Benchmark do hieu nang (100 - 1.000 - 10.000)\n";
        std::cout << "0. Thoat\n";
        std::cout << "Chon chuc nang: ";
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            clearInput();
            choice = -1;
        }

        if (choice == 1) {
            generateRandomCSV("data/students_100.csv", 100);
            generateRandomCSV("data/students_1000.csv", 1000);
            generateRandomCSV("data/students_10000.csv", 10000);
        } else if (choice == 2) {
            std::string file;
            std::cout << "Nhap ten file (VD: data/students_100.csv): ";
            std::cin >> file;
            int size = 0, cap = 100;
            Student* temp = new Student[cap];
            loadFromCSV(file, temp, size, cap);
            // Chỉ giữ các mã chưa có, tránh trùng khi nạp nhiều lần
            StudentBST seen;
            Student* fresh = new Student[size > 0 ? size : 1];
            int added = 0;
            for (int i = 0; i < size; ++i) {
                const std::string& id = temp[i].studentID;
                if (bst.searchByID(id) || seen.searchByID(id)) continue;
                fresh[added++] = temp[i];
                seen.insert(temp[i]);
            }
            // Mảng động giữ thứ tự trong file, BST nạp ngẫu nhiên
            for (int i = 0; i < added; ++i) arr.pushBack(fresh[i]);
            insertShuffled(bst, fresh, added);
            delete[] temp;
            delete[] fresh;
            std::cout << "Da nap " << added << " sinh vien vao DynamicArray & BST.\n";
        } else if (choice == 3) {
            arr.displayAll(20);
        } else if (choice == 4) {
            Student s;
            std::cout << "Ma SV: "; std::cin >> s.studentID;
            if (bst.searchByID(s.studentID)) {
                std::cout << "Ma SV da ton tai!\n";
                continue;
            }
            clearInput();
            std::cout << "Ho ten: "; std::getline(std::cin, s.fullName);
            std::cout << "Lop: "; std::cin >> s.className;
            if (!readScores(s)) break;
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
                clearInput();
                std::cout << "Ho ten moi: "; std::getline(std::cin, updated.fullName);
                std::cout << "Lop moi: "; std::cin >> updated.className;
                if (!readScores(updated)) break;
                updated.calculateResult();
                arr.updateByID(id, updated);
                bst.insert(updated); // BST::insert tự cập nhật nếu trùng studentID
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
            clearInput();
            std::cout << "Nhap ten can tim: "; std::getline(std::cin, kw);
            linearSearchByName(arr.getData(), arr.getSize(), kw);
        } else if (choice == 9) {
            float minScore, maxScore;
            std::cout << "Nhap diem min va max (VD: 7.0 9.0): ";
            if (std::cin >> minScore >> maxScore && minScore <= maxScore) {
                bst.findStudentsInScoreRange(minScore, maxScore);
            } else {
                std::cout << "Khoang diem khong hop le!\n";
                clearInput();
            }
        } else if (choice == 10) {
            quickSort(arr.getData(), 0, arr.getSize() - 1, BY_AVERAGE_SCORE, false);
            displayTop10(arr.getData(), arr.getSize());
        } else if (choice == 11) {
            arr.statByAcademicRank();
            arr.findHighestInEachClass();
        } else if (choice == 12) {
            runBenchmark();
        } else if (choice != 0) {
            std::cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);

    return 0;
}