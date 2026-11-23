#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <filesystem>
#include <fstream>

using namespace std;

#define endl '\n'

class DatabaseApi
{
private:
    filesystem::path rootPath = "./databases";
    string currentDatabase;
    fstream dataFile;
    bool opened = false;

public:
    DatabaseApi() {};
    bool create(const string &name) {};
    bool open(const string &name) {};
    void close() {};

    // bool isOpen() const;
};