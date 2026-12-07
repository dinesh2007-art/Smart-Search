#ifndef MONGOHANDLER_H
#define MONGOHANDLER_H

#include <bits/stdc++.h>
#include "../models/Record.h"
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
using namespace std;

class MongoHandler {
private:
    mongocxx::instance instance{};
    mongocxx::client client;
    mongocxx::collection collection;

public:
    MongoHandler(const string& uri, const string& dbName = "smart_search_db", const string& collName = "records");

    vector<Record> loadAllRecords();
    bool insertRecord(const Record& rec);
    bool updateRecord(const Record& rec);
    bool deleteRecord(const string& id);
};

#endif // MONGOHANDLER_H