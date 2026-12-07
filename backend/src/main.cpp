#include "../third_party/httplib.h"
#include "../third_party/json.hpp"
#include <bits/stdc++.h>
#include "../include/models/Record.h"
#include "../include/dsa/AVLTree.h"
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

    svr.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });

    svr.Options(".*", [](const httplib::Request&, httplib::Response& res) {
        res.status = 204;
    });

    // ADD RECORD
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

        avlTree.insert(rec);
        // bst.insert(rec);
        // recentList.addRecent(rec);
        // db.insertRecord(rec);

        res.status = 201;
        res.set_content(recordToJson(rec).dump(), "application/json");
    });

    // PREFIX SEARCH (AVL TREE)
    svr.Get("/api/records/prefix", [&](const httplib::Request& req, httplib::Response& res) {
        string query = req.has_param("q") ? req.get_param_value("q") : "";
        vector<Record> matches = avlTree.prefixSearch(query);

        json result = json::array();
        for (const auto& r : matches) result.push_back(recordToJson(r));
        res.set_content(result.dump(), "application/json");
    });

    // DELETE RECORD
    svr.Delete(R"(/api/records/([A-Za-z0-9\-]+))", [&](const httplib::Request& req, httplib::Response& res) {
        string id = req.matches[1];
        // db.deleteRecord(id);
        res.set_content(R"({"status": "deleted"})", "application/json");
    });

    cout << "Server running at http://localhost:8080" << endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}