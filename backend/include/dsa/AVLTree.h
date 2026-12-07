#ifndef AVLTREE_H
#define AVLTREE_H

#include <bits/stdc++.h>
#include "../models/Record.h"
using namespace std;

struct AVLNode {
    Record data;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(const Record& rec)
        : data(rec), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    int getHeight(AVLNode* node);
    int getBalance(AVLNode* node);
    string toLower(const string& str);

    AVLNode* rightRotate(AVLNode* y);
    AVLNode* leftRotate(AVLNode* x);

    AVLNode* insertNode(AVLNode* node, const Record& rec);
    AVLNode* deleteNode(AVLNode* node, const string& name, const string& id);
    AVLNode* minValueNode(AVLNode* node);

    void collectPrefixMatches(AVLNode* node, const string& prefix, vector<Record>& results);
    void inOrder(AVLNode* node, vector<Record>& results);
    void destroyTree(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();

    void insert(const Record& rec);
    void remove(const string& name, const string& id);
    vector<Record> prefixSearch(const string& prefix);
    vector<Record> getAllSorted();
};

#endif // AVLTREE_H