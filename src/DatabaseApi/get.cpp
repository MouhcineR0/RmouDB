#include "../../include/DatabaseAPI.hpp"

static uint32_t readUint32(const char *bytes)
{
    uint32_t n = 0;
    for (int i = 0; i < 4; i++)
        n |= static_cast<uint32_t>(static_cast<unsigned char>(bytes[i])) << (8 * i);
    return n;
}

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
    dataFile.read(header, sizeof(header));
    
    // cout << header << endl;
    // for (size_t i = 0; i < sizeof(header); i++)
    // {
    //     cout << (int)header[i] << "-";
    // }

    size_t KeySize = readUint32(header + 1);
    size_t ValueSize = readUint32(header + 5);

    // read value insert it into string .. progress

    cout << readUint32(header + 1) << " " << readUint32(header + 5) << endl;
    
    
}
