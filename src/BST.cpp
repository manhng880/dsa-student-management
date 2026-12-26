#include "BST.h"
#include <iostream>

StudentBST::StudentBST() : root(nullptr) {}

StudentBST::~StudentBST() {
    destroy(root);
}

void StudentBST::destroy(BSTNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

BSTNode* StudentBST::insert(BSTNode* node, const Student& s) {
    if (!node) return new BSTNode(s);
    if (s.studentID < node->data.studentID) {
        node->left = insert(node->left, s);
    } else if (s.studentID > node->data.studentID) {
        node->right = insert(node->right, s);
    } else {
        node->data = s; // Cập nhật nếu trùng mã SV
    }
    return node;
}

void StudentBST::insert(const Student& s) {
    root = insert(root, s);
}

BSTNode* StudentBST::findMin(BSTNode* node) const {
    while (node && node->left) {
        node = node->left;
    }
    return node;
}

BSTNode* StudentBST::remove(BSTNode* node, const std::string& id, bool& deleted) {
    if (!node) return nullptr;

    if (id < node->data.studentID) {
        node->left = remove(node->left, id, deleted);
    } else if (id > node->data.studentID) {
        node->right = remove(node->right, id, deleted);
    } else {
        deleted = true;
        // Trường hợp 1 & 2: Nút lá hoặc chỉ có 1 con
        if (!node->left) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        } else if (!node->right) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        // Trường hợp 3: Nút có 2 con
        BSTNode* temp = findMin(node->right);
        node->data = temp->data;
        bool dummy = false;
        node->right = remove(node->right, temp->data.studentID, dummy);
    }
    return node;
}

bool StudentBST::removeByID(const std::string& id) {
    bool deleted = false;
    root = remove(root, id, deleted);
    return deleted;
}

BSTNode* StudentBST::searchByID(BSTNode* node, const std::string& id) const {
    if (!node) return nullptr;
    if (id == node->data.studentID) return node;
    if (id < node->data.studentID) return searchByID(node->left, id);
    return searchByID(node->right, id);
}

BSTNode* StudentBST::searchByID(const std::string& id) const {
    return searchByID(root, id);
}

void StudentBST::findInRange(BSTNode* node, float minScore, float maxScore) const {
    if (!node) return;
    findInRange(node->left, minScore, maxScore);
    if (node->data.averageScore >= minScore && node->data.averageScore <= maxScore) {
        node->data.print();
    }
    findInRange(node->right, minScore, maxScore);
}

void StudentBST::findStudentsInScoreRange(float minScore, float maxScore) const {
    std::cout << "\n=== SINH VIEN CO DIEM TB TU " << minScore << " DEN " << maxScore << " (BST) ===\n";
    findInRange(root, minScore, maxScore);
}

static void inOrderHelper(BSTNode* node, int& printed, int limit) {
    if (!node || (limit > 0 && printed >= limit)) return;
    inOrderHelper(node->left, printed, limit);
    if (limit <= 0 || printed < limit) {
        node->data.print();
        ++printed;
    }
    inOrderHelper(node->right, printed, limit);
}

void StudentBST::displayInOrder() const {
    int printed = 0;
    inOrderHelper(root, printed, 20);
}