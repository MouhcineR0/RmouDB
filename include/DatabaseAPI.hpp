#pragma once

#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include <unordered_set>
#include <sstream>

using namespace std;

#define endl '\n'

class DatabaseApi
{
private:
    std::string currentDatabase;
    bool opened = false;

public:
    DatabaseApi();
    bool create(const std::string &name);
    bool open(const std::string &name);
    void close();

    bool isOpen() const;
};