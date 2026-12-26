#ifndef SEARCHING_H
#define SEARCHING_H

#include "Student.h"
#include <string>

// Linear Search: trả về chỉ số (index) tìm thấy đầu tiên, hoặc -1 nếu không thấy
int linearSearchByID(const Student* arr, int size, const std::string& targetID);

// Linear Search theo họ tên (in ra tất cả sinh viên có tên khớp hoặc chứa chuỗi tìm kiếm)
void linearSearchByName(const Student* arr, int size, const std::string& keyword);

// Binary Search theo mã sinh viên (LƯU Ý: mảng arr phải được sắp xếp tăng dần theo studentID trước)
int binarySearchByID(const Student* arr, int size, const std::string& targetID);

// Tìm tất cả sinh viên có điểm trung bình trong khoảng [minScore, maxScore]
void findByScoreRange(const Student* arr, int size, float minScore, float maxScore);

#endif