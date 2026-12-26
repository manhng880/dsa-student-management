#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>
#include <iomanip>

struct Student
{
    std::string studentID;    // VD: SV00001
    std::string fullName;     // VD: Nguyen Van A
    std::string className;    // VD: IT1-K68
    float subject1;           // Điểm môn 1
    float subject2;           // Điểm môn 2
    float subject3;           // Điểm môn 3
    float averageScore;       // Điểm trung bình
    std::string academicRank; // Xếp loại: Gioi, Kha, Trung binh, Yeu

    // Tự động tính điểm TB và xếp loại
    void calculateResult()
    {
        averageScore = (subject1 + subject2 + subject3) / 3.0f;
        if (averageScore >= 8.0f)
            academicRank = "Gioi";
        else if (averageScore >= 6.5f)
            academicRank = "Kha";
        else if (averageScore >= 5.0f)
            academicRank = "Trung binh";
        else
            academicRank = "Yeu";
    }

    // In 1 dòng thông tin sinh viên
    void print() const
    {
        std::cout << std::left << std::setw(10) << studentID
                  << std::setw(25) << fullName
                  << std::setw(12) << className
                  << std::setw(7) << std::fixed << std::setprecision(2) << subject1
                  << std::setw(7) << subject2
                  << std::setw(7) << subject3
                  << std::setw(8) << averageScore
                  << academicRank << "\n";
    }
};

// Các hàm tiện ích đọc/ghi CSV và sinh dữ liệu test
void loadFromCSV(const std::string &filename, Student *&arr, int &size, int &capacity);
void saveToCSV(const std::string &filename, const Student *arr, int size);
void generateRandomCSV(const std::string &filename, int count);

#endif