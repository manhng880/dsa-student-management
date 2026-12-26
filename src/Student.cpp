#include "Student.h"
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

void generateRandomCSV(const std::string& filename, int count) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Khong the mo file de ghi: " << filename << "\n";
        return;
    }

    const char* firstNames[] = {"Nguyen", "Tran", "Le", "Pham", "Hoang", "Huynh", "Phan", "Vu", "Vo", "Dang"};
    const char* middleNames[] = {"Van", "Thi", "Minh", "Duc", "Quang", "Ngoc", "Anh", "Gia", "Hai", "Tuan"};
    const char* lastNames[] = {"An", "Binh", "Cuong", "Dung", "Em", "Giang", "Ha", "Hung", "Khanh", "Linh", "Nam", "Phuc", "Quan", "Thao", "Trang"};
    const char* classes[] = {"IT1-K68", "IT2-K68", "IT3-K68", "CS1-K68", "DS1-K68", "SE1-K68"};

    std::srand(static_cast<unsigned>(std::time(nullptr)) + count);
    out << "StudentID,FullName,ClassName,Subject1,Subject2,Subject3,AverageScore,AcademicRank\n";

    for (int i = 1; i <= count; ++i) {
        Student s;
        std::ostringstream idStream;
        idStream << "SV" << std::setw(5) << std::setfill('0') << i;
        s.studentID = idStream.str();

        std::string f = firstNames[std::rand() % 10];
        std::string m = middleNames[std::rand() % 10];
        std::string l = lastNames[std::rand() % 15];
        s.fullName = f + " " + m + " " + l;
        s.className = classes[std::rand() % 6];

        s.subject1 = static_cast<float>(std::rand() % 101) / 10.0f;
        s.subject2 = static_cast<float>(std::rand() % 101) / 10.0f;
        s.subject3 = static_cast<float>(std::rand() % 101) / 10.0f;
        s.calculateResult();

        out << s.studentID << ","
            << s.fullName << ","
            << s.className << ","
            << std::fixed << std::setprecision(2)
            << s.subject1 << ","
            << s.subject2 << ","
            << s.subject3 << ","
            << s.averageScore << ","
            << s.academicRank << "\n";
    }
    out.close();
    std::cout << "Da sinh thanh cong " << count << " sinh vien vao file: " << filename << "\n";
}

void loadFromCSV(const std::string& filename, Student*& arr, int& size, int& capacity) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Khong the mo file de doc: " << filename << "\n";
        return;
    }

    size = 0;
    std::string line;
    std::getline(in, line); // Bỏ qua dòng tiêu đề

    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string token;
        Student s;

        std::getline(ss, s.studentID, ',');
        std::getline(ss, s.fullName, ',');
        std::getline(ss, s.className, ',');

        std::getline(ss, token, ','); s.subject1 = std::stof(token);
        std::getline(ss, token, ','); s.subject2 = std::stof(token);
        std::getline(ss, token, ','); s.subject3 = std::stof(token);
        std::getline(ss, token, ','); s.averageScore = std::stof(token);
        std::getline(ss, s.academicRank, ',');

        if (size >= capacity) {
            int newCap = (capacity == 0) ? 100 : capacity * 2;
            Student* newArr = new Student[newCap];
            for (int i = 0; i < size; ++i) newArr[i] = arr[i];
            delete[] arr;
            arr = newArr;
            capacity = newCap;
        }
        arr[size++] = s;
    }
    in.close();
}

void saveToCSV(const std::string& filename, const Student* arr, int size) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Khong the mo file de ghi: " << filename << "\n";
        return;
    }
    out << "StudentID,FullName,ClassName,Subject1,Subject2,Subject3,AverageScore,AcademicRank\n";
    for (int i = 0; i < size; ++i) {
        out << arr[i].studentID << ","
            << arr[i].fullName << ","
            << arr[i].className << ","
            << std::fixed << std::setprecision(2)
            << arr[i].subject1 << ","
            << arr[i].subject2 << ","
            << arr[i].subject3 << ","
            << arr[i].averageScore << ","
            << arr[i].academicRank << "\n";
    }
    out.close();
}