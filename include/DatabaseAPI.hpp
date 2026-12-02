#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <filesystem>
#include <fstream>
#include <unordered_map>

using namespace std;

#define endl '\n'

uint32_t readUint32(const char *bytes);
void appendUint32(string &buffer, uint32_t n);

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
    void LoadRecords();
    void create(const string &name);
    void open(const string &name);
    void get(const string &key);
    void put(const string &key, const string &value);
    void close();

    // bool isOpen() const;
};