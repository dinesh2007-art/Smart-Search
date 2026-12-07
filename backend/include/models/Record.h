#ifndef RECORD_H
#define RECORD_H

#include <bits/stdc++.h>
using namespace std;

struct Record {
    string id;          // Unique identifier (e.g., "REC-1001")
    string type;        // "contact" or "document"
    string name;        // Full name or Document title (Key for AVL & BST)
    string phone;       // Phone number (for contacts)
    string email;       // Email address (for contacts)
    string filePath;    // File path or URL (for documents)
    string category;    // Tag or category
    int accessCount = 0;
};

#endif // RECORD_H