#ifndef BST_H
#define BST_H

#include "Student.h"

struct BSTNode {
    Student data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(const Student& s) : data(s), left(nullptr), right(nullptr) {}
};

class StudentBST {
private:
    BSTNode* root;

    BSTNode* insert(BSTNode* node, const Student& s);
    BSTNode* searchByID(BSTNode* node, const std::string& id) const;
    BSTNode* findMin(BSTNode* node) const;
    BSTNode* remove(BSTNode* node, const std::string& id, bool& deleted);
    void findInRange(BSTNode* node, float minScore, float maxScore) const;
    void destroy(BSTNode* node);

public:
    StudentBST();
    ~StudentBST();

    void insert(const Student& s);
    bool removeByID(const std::string& id);
    BSTNode* searchByID(const std::string& id) const;
    void findStudentsInScoreRange(float minScore, float maxScore) const;
    void displayInOrder() const;
};

#endif