#include "../../include/DatabaseAPI.hpp"

void DatabaseApi::get(const string &key)
{
    if (!opened || !currentDatabase.length())
        throw invalid_argument("error: no database selected");
    if (!key.length())
        throw invalid_argument("error: empty key given");
    
    auto log_position = index.find(key);
    if (log_position == index.end())
        throw invalid_argument("error: key " + key + " not found");
    
    // reset pointer
    dataFile.clear();
    dataFile.seekg(log_position->second);

    // start destructing only the first 3 bytes (TYPE OF QUERY - KEY LENGTH - VALUE LENGTH)
    char header[9];
    if (!dataFile.read(header, sizeof(header)))
        throw runtime_error("error: Corrupted data file, cannot read record header");

    if (header[0] != PUT_MODE)
        throw invalid_argument("error: getting query instead of PUT");

    size_t KeySize = readUint32(header + 1);
    size_t ValueSize = readUint32(header + 5);

    if (ValueSize > 1024 * 1024)
        throw runtime_error("error: " + key + "'s value > 1MB");
    if (KeySize > 1024)
        throw runtime_error("error: key > 1KB");
    
    dataFile.seekg(KeySize, ios::cur);
    string value(ValueSize, '\0');
    dataFile.read(&value[0], ValueSize);
    
    cout << value << endl;
}
