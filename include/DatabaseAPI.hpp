#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <filesystem>
#include <fstream>
#include <unordered_map>

using namespace std;

#define endl '\n'

class DatabaseApi
{
private:
    filesystem::path rootPath = "./databases";
    string currentDatabase;
    fstream dataFile;
    bool opened = false;
    unordered_map<string, uint64_t> index;

public:
    DatabaseApi();
    void create(const string &name);
    void open(const string &name);
    void get(const string &key);
    void put(const string &key, const string &value);
    void close();

    // bool isOpen() const;
};