#include "../third_party/httplib.h"
#include "../third_party/json.hpp"
#include <bits/stdc++.h>
#include "../include/models/Record.h"
#include "../include/dsa/AVLTree.h"
// Uncomment as teammates merge their branches:
// #include "../include/dsa/HashTable.h"
// #include "../include/dsa/BST.h"
// #include "../include/dsa/LinkedList.h"
// #include "../include/database/MongoHandler.h"

using namespace std;
using json = nlohmann::json;

json recordToJson(const Record& r) {
    return json{
        {"id", r.id}, {"type", r.type}, {"name", r.name},
        {"phone", r.phone}, {"email", r.email},
        {"filePath", r.filePath}, {"category", r.category},
        {"accessCount", r.accessCount}
    };
}

int main() {
    httplib::Server svr;

    AVLTree avlTree;
    // HashTable hashTable;
    // BST bst;
    // LinkedList recentList;
    // const char* uri = getenv("MONGODB_URI");
    // MongoHandler db(uri ? uri : "mongodb://localhost:27017");

    // 1. STARTUP LOAD FROM MONGODB
    // for (const auto& rec : db.loadAllRecords()) {
    //     hashTable.insert(rec);
    //     avlTree.insert(rec);
    //     bst.insert(rec);
    // }

    svr.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });

    svr.Options(".*", [](const httplib::Request&, httplib::Response& res) {
        res.status = 204;
    });

    // 2. CREATE RECORD (POST /api/records)
    svr.Post("/api/records", [&](const httplib::Request& req, httplib::Response& res) {
        auto body = json::parse(req.body, nullptr, false);
        if (body.is_discarded() || !body.contains("name") || body["name"].get<string>().empty()) {
            res.status = 400;
            res.set_content(R"({"error": "Name is required"})", "application/json");
            return;
        }

        Record rec{
            "REC-" + to_string(time(nullptr)),
            body.value("type", "contact"),
            body["name"].get<string>(),
            body.value("phone", ""),
            body.value("email", ""),
            body.value("filePath", ""),
            body.value("category", "General"),
            0
        };

        // if (!hashTable.insert(rec)) {
        //     res.status = 409;
        //     res.set_content(R"({"error": "Duplicate phone number or email already exists"})", "application/json");
        //     return;
        // }

        avlTree.insert(rec);
        // bst.insert(rec);
        // recentList.addRecent(rec);
        // db.insertRecord(rec);

        res.status = 201;
        res.set_content(recordToJson(rec).dump(), "application/json");
    });

    // 3. UPDATE RECORD (PUT /api/records/:id)
    svr.Put(R"(/api/records/([A-Za-z0-9\-]+))", [&](const httplib::Request& req, httplib::Response& res) {
        string id = req.matches[1];
        auto body = json::parse(req.body, nullptr, false);
        if (body.is_discarded() || !body.contains("name") || body["name"].get<string>().empty()) {
            res.status = 400;
            res.set_content(R"({"error": "Valid JSON and non-empty name are required"})", "application/json");
            return;
        }

        string oldName = body.value("oldName", "");
        Record updated{
            id,
            body.value("type", "contact"),
            body["name"].get<string>(),
            body.value("phone", ""),
            body.value("email", ""),
            body.value("filePath", ""),
            body.value("category", "General"),
            body.value("accessCount", 0)
        };

        // Remove old name key from AVL & BST, then re-insert updated record
        if (!oldName.empty()) {
            avlTree.remove(oldName, id);
            // bst.remove(oldName, id);
        }
        avlTree.insert(updated);
        // bst.insert(updated);
        // hashTable.remove(id);
        // hashTable.insert(updated);
        // recentList.addRecent(updated);
        // db.updateRecord(updated);

        res.status = 200;
        res.set_content(recordToJson(updated).dump(), "application/json");
    });

    // 4. DELETE RECORD (DELETE /api/records/:id?name=...)
    svr.Delete(R"(/api/records/([A-Za-z0-9\-]+))", [&](const httplib::Request& req, httplib::Response& res) {
        string id = req.matches[1];
        string name = req.has_param("name") ? req.get_param_value("name") : "";

        if (!name.empty()) {
            avlTree.remove(name, id);
            // bst.remove(name, id);
        }
        // hashTable.remove(id);
        // recentList.remove(id);
        // db.deleteRecord(id);

        res.status = 200;
        res.set_content(R"({"status": "deleted"})", "application/json");
    });

    // 5. AVL PREFIX SEARCH (GET /api/records/prefix?q=...)
    svr.Get("/api/records/prefix", [&](const httplib::Request& req, httplib::Response& res) {
        string query = req.has_param("q") ? req.get_param_value("q") : "";
        vector<Record> matches = avlTree.prefixSearch(query);

        json result = json::array();
        for (const auto& r : matches) result.push_back(recordToJson(r));
        res.set_content(result.dump(), "application/json");
    });

    // 6. HASH EXACT LOOKUP (GET /api/records/exact?q=...)
    svr.Get("/api/records/exact", [&](const httplib::Request& req, httplib::Response& res) {
        string query = req.has_param("q") ? req.get_param_value("q") : "";
        // Record* found = hashTable.findById(query);
        // if (!found) found = hashTable.findByPhoneOrEmail(query);
        // if (!found) {
        //     res.status = 404;
        //     res.set_content(R"({"error": "No matching record found"})", "application/json");
        //     return;
        // }
        // found->accessCount++;
        // recentList.addRecent(*found);
        // res.set_content(recordToJson(*found).dump(), "application/json");

        res.status = 501;
        res.set_content(R"({"error": "HashTable module not yet linked"})", "application/json");
    });

    // 7. BST SORTED A-Z VIEW (GET /api/records/sorted)
    svr.Get("/api/records/sorted", [&](const httplib::Request&, httplib::Response& res) {
        // Fallback to avlTree.getAllSorted() until Member 3 merges BST.h
        vector<Record> sorted = avlTree.getAllSorted();
        json result = json::array();
        for (const auto& r : sorted) result.push_back(recordToJson(r));
        res.set_content(result.dump(), "application/json");
    });

    // 8. LINKED LIST RECENT HISTORY (GET /api/records/recent)
    svr.Get("/api/records/recent", [&](const httplib::Request&, httplib::Response& res) {
        json result = json::array();
        // for (const auto& r : recentList.getRecent(10)) result.push_back(recordToJson(r));
        res.set_content(result.dump(), "application/json");
    });

    cout << "Server running at http://localhost:8080" << endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}