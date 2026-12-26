#ifndef SORTING_H
#define SORTING_H

#include "Student.h"

// Tiêu chí sắp xếp theo yêu cầu Đề tài 02
enum SortCriteria {
    BY_AVERAGE_SCORE, // Điểm trung bình
    BY_FULL_NAME,     // Họ tên (A-Z)
    BY_STUDENT_ID     // Mã sinh viên
};

// Hàm so sánh 2 sinh viên theo tiêu chí và thứ tự (ascending = true: tăng dần, false: giảm dần)
bool compareStudents(const Student& a, const Student& b, SortCriteria criteria, bool ascending);

// 3 thuật toán sắp xếp bắt buộc của Đề tài 02 (tự cài đặt, không dùng std::sort)
void selectionSort(Student* arr, int size, SortCriteria criteria, bool ascending = true);
void mergeSort(Student* arr, int left, int right, SortCriteria criteria, bool ascending = true);
void quickSort(Student* arr, int low, int high, SortCriteria criteria, bool ascending = true);

// Hỗ trợ hiển thị Top 10 sinh viên có điểm trung bình cao nhất
void displayTop10(Student* arr, int size);

#endif