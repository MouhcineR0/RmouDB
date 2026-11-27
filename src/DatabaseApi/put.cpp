#include "../../include/DatabaseAPI.hpp"

static void appendUint32(string &buffer, uint32_t n)
{
    for (int i = 0; i < 4; i++)
        buffer.push_back(static_cast<char>((n >> (8 * i)) & 0xFF));
}

void DatabaseApi::put(const string &key, const string &value)
{
    if (!opened)
        throw runtime_error("Open a database first");
    if (key.empty() || value.empty())
        throw runtime_error("Key and value cannot be empty");
    if (key.size() > 1024 || value.size() > 1024 * 1024)
        throw runtime_error("Key or value is too large");

    
    string record;
    record.push_back(1); 
    appendUint32(record, static_cast<uint32_t>(key.size()));
    appendUint32(record, static_cast<uint32_t>(value.size()));
    record += key;
    record += value;

    
    dataFile.clear();
    dataFile.seekp(0, ios::end);
    streamoff offset = dataFile.tellp();
    if (offset < 0)
        throw runtime_error("Cannot find the end of the data file");

    
    dataFile.write(record.data(), record.size());
    dataFile.flush();
    if (!dataFile)
        throw runtime_error("Write failed");

    
    index[key] = static_cast<uint64_t>(offset);
}