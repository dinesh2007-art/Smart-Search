#include <bits/stdc++.h>
#include "../../include/dsa/AVLTree.h"
using namespace std;

AVLTree::AVLTree() : root(nullptr) {}

AVLTree::~AVLTree() {
    destroyTree(root);
}

void AVLTree::destroyTree(AVLNode* node) {
    if (!node) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

int AVLTree::getHeight(AVLNode* node) {
    return node ? node->height : 0;
}

int AVLTree::getBalance(AVLNode* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

string AVLTree::toLower(const string& str) {
    string lowerStr = str;
    transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
              [](unsigned char c) { return tolower(c); });
    return lowerStr;
}

AVLNode* AVLTree::rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* AVLTree::leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

AVLNode* AVLTree::insertNode(AVLNode* node, const Record& rec) {
    if (!node) return new AVLNode(rec);

    string key = toLower(rec.name) + "_" + rec.id;
    string nodeKey = toLower(node->data.name) + "_" + node->data.id;

    if (key < nodeKey)
        node->left = insertNode(node->left, rec);
    else if (key > nodeKey)
        node->right = insertNode(node->right, rec);
    else
        return node;

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    // Left Left Case
    if (balance > 1 && key < (toLower(node->left->data.name) + "_" + node->left->data.id))
        return rightRotate(node);

    // Right Right Case
    if (balance < -1 && key > (toLower(node->right->data.name) + "_" + node->right->data.id))
        return leftRotate(node);

    // Left Right Case
    if (balance > 1 && key > (toLower(node->left->data.name) + "_" + node->left->data.id)) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && key < (toLower(node->right->data.name) + "_" + node->right->data.id)) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void AVLTree::insert(const Record& rec) {
    root = insertNode(root, rec);
}

AVLNode* AVLTree::minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left != nullptr)
        current = current->left;
    return current;
}

AVLNode* AVLTree::deleteNode(AVLNode* node, const string& name, const string& id) {
    if (!node) return node;

    string targetKey = toLower(name) + "_" + id;
    string nodeKey = toLower(node->data.name) + "_" + node->data.id;

    if (targetKey < nodeKey)
        node->left = deleteNode(node->left, name, id);
    else if (targetKey > nodeKey)
        node->right = deleteNode(node->right, name, id);
    else {
        if (!node->left || !node->right) {
            AVLNode* temp = node->left ? node->left : node->right;
            if (!temp) {
                temp = node;
                node = nullptr;
            } else {
                *node = *temp;
            }
            delete temp;
        } else {
            AVLNode* temp = minValueNode(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data.name, temp->data.id);
        }
    }

    if (!node) return node;

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0)
        return rightRotate(node);
    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && getBalance(node->right) <= 0)
        return leftRotate(node);
    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void AVLTree::remove(const string& name, const string& id) {
    root = deleteNode(root, name, id);
}

void AVLTree::collectPrefixMatches(AVLNode* node, const string& prefix, vector<Record>& results) {
    if (!node) return;

    string nodeNameLower = toLower(node->data.name);
    string nodePrefix = nodeNameLower.substr(0, prefix.size());

    if (prefix <= nodePrefix) {
        collectPrefixMatches(node->left, prefix, results);
    }

    if (nodeNameLower.rfind(prefix, 0) == 0) {
        results.push_back(node->data);
    }

    if (prefix >= nodePrefix) {
        collectPrefixMatches(node->right, prefix, results);
    }
}

vector<Record> AVLTree::prefixSearch(const string& prefix) {
    vector<Record> results;
    if (prefix.empty()) return getAllSorted();
    collectPrefixMatches(root, toLower(prefix), results);
    return results;
}

void AVLTree::inOrder(AVLNode* node, vector<Record>& results) {
    if (!node) return;
    inOrder(node->left, results);
    results.push_back(node->data);
    inOrder(node->right, results);
}

vector<Record> AVLTree::getAllSorted() {
    vector<Record> results;
    inOrder(root, results);
    return results;
}