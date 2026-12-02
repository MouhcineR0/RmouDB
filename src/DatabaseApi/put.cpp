#include "../../include/DatabaseAPI.hpp"

void DatabaseApi::put(const string &key, const string &value)
{
    if (!opened)
        throw runtime_error("Open a database first");
    if (key.empty() || value.empty())
        throw runtime_error("Key and value cannot be empty");
    if (key.size() > 1024 || value.size() > 1024 * 1024)
        throw runtime_error("Key or value is too large");

    streamoff offset = this->PushRecord(PUT_MODE, key, value);

    index[key] = static_cast<uint64_t>(offset);
    cout << "OK!" << endl;
}