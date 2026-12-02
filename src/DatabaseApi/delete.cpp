#include "../../include/DatabaseAPI.hpp"

void DatabaseApi::delete_key(const string &key)
{
    if (this->index.find(key) == index.end())
        throw invalid_argument("key not exist");
    this->PushRecord(DELETE_MODE, key, "");
    this->index.erase(key);
    cout << "OK!" << endl;
}