#include <bits/stdc++.h>
#include "../../include/database/MongoHandler.h"
#include <bsoncxx/builder/stream/document.hpp>
#include <bsoncxx/json.hpp>

using namespace std;
using bsoncxx::builder::stream::document;
using bsoncxx::builder::stream::finalize;

MongoHandler::MongoHandler(const string& uri, const string& dbName, const string& collName)
    : client(mongocxx::uri{uri}) {
    collection = client[dbName][collName];
}

vector<Record> MongoHandler::loadAllRecords() {
    vector<Record> records;
    try {
        auto cursor = collection.find({});
        for (auto&& doc : cursor) {
            Record r;
            if (doc["id"]) r.id = string(doc["id"].get_string().value);
            if (doc["type"]) r.type = string(doc["type"].get_string().value);
            if (doc["name"]) r.name = string(doc["name"].get_string().value);
            if (doc["phone"]) r.phone = string(doc["phone"].get_string().value);
            if (doc["email"]) r.email = string(doc["email"].get_string().value);
            if (doc["filePath"]) r.filePath = string(doc["filePath"].get_string().value);
            if (doc["category"]) r.category = string(doc["category"].get_string().value);
            if (doc["accessCount"]) r.accessCount = doc["accessCount"].get_int32().value;
            records.push_back(r);
        }
    } catch (const exception& e) {
        cerr << "MongoDB Load Error: " << e.what() << endl;
    }
    return records;
}

bool MongoHandler::insertRecord(const Record& rec) {
    try {
        auto doc = document{}
            << "id" << rec.id
            << "type" << rec.type
            << "name" << rec.name
            << "phone" << rec.phone
            << "email" << rec.email
            << "filePath" << rec.filePath
            << "category" << rec.category
            << "accessCount" << rec.accessCount
            << finalize;
        collection.insert_one(doc.view());
        return true;
    } catch (const exception& e) {
        cerr << "MongoDB Insert Error: " << e.what() << endl;
        return false;
    }
}

bool MongoHandler::updateRecord(const Record& rec) {
    try {
        auto filter = document{} << "id" << rec.id << finalize;
        auto update = document{} << "$set" << bsoncxx::builder::stream::open_document
            << "name" << rec.name
            << "phone" << rec.phone
            << "email" << rec.email
            << "filePath" << rec.filePath
            << "category" << rec.category
            << "accessCount" << rec.accessCount
            << bsoncxx::builder::stream::close_document << finalize;
        collection.update_one(filter.view(), update.view());
        return true;
    } catch (const exception& e) {
        cerr << "MongoDB Update Error: " << e.what() << endl;
        return false;
    }
}

bool MongoHandler::deleteRecord(const string& id) {
    try {
        auto filter = document{} << "id" << id << finalize;
        collection.delete_one(filter.view());
        return true;
    } catch (const exception& e) {
        cerr << "MongoDB Delete Error: " << e.what() << endl;
        return false;
    }
}