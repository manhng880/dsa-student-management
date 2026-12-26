#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "Student.h"

class DynamicArray
{
private:
    Student *data;
    int size;     // Số lượng phần tử hiện tại
    int capacity; // Sức chứa tối đa hiện tại

    void resize(int newCapacity); // Cấp phát lại khi đầy

public:
    DynamicArray(int initialCapacity = 100);
    ~DynamicArray();

    // CRUD cơ bản
    void pushBack(const Student &s);
    bool updateByID(const std::string &id, const Student &updated);
    bool removeByID(const std::string &id);
    void displayAll(int limit = 20) const;

    // Getter hỗ trợ Sorting, Searching & Benchmark
    Student *getData() { return data; }
    const Student *getData() const { return data; }
    int getSize() const { return size; }
    void setSize(int s) { size = s; }

    // Thống kê theo yêu cầu đề tài 02
    void statByAcademicRank() const;
    void findHighestInEachClass() const;
};

#endif