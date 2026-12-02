#include "../../include/DatabaseAPI.hpp"

// loading WAL records into the hashmap

void DatabaseApi::LoadRecords()
{
    try
    {
        dataFile.seekg(0, ios::end);
        streamoff end = dataFile.tellg();
        if (end < 0)
            throw runtime_error("Cannot determine data file size");

        const uint64_t fileSize = static_cast<uint64_t>(end);
        uint64_t offset = 0;

        while (offset < fileSize)
        {
            if (fileSize - offset < 9)
                throw runtime_error("Corrupted data file: incomplete record header");

            dataFile.clear();
            dataFile.seekg(static_cast<streamoff>(offset));

            char header[9];
            if (!dataFile.read(header, sizeof(header)))
                throw runtime_error("Corrupted data file: cannot read record header");

            uint32_t keySize = readUint32(header + 1);
            uint32_t valueSize = readUint32(header + 5);

            if (header[0] != PUT_MODE && header[0] != DELETE_MODE)
                throw runtime_error("Corrupted data file: unknown record type");
            if (keySize == 0 || keySize > 1024 || valueSize > 1024 * 1024)
                throw runtime_error("Corrupted data file: invalid record size");

            uint64_t recordSize = 9ULL + keySize + valueSize;
            if (recordSize > fileSize - offset)
                throw runtime_error("Corrupted data file: record runs past end of file");

            string key(keySize, '\0');
            if (!dataFile.read(&key[0], keySize))
                throw runtime_error("Corrupted data file: cannot read key");

            if (header[0] == DELETE_MODE && valueSize != 0)
                throw runtime_error("error: Corrupted data file: DELETE_MODE has value");
            if (header[0] == PUT_MODE)
                index[key] = offset;
            if (header[0] == DELETE_MODE)
                index.erase(key);
            offset += recordSize; // jumps over the value without reading it
        }
        cout << "WAL records loaded!" << endl;
    }
    catch (exception &err)
    {
        dataFile.close();
        index.clear();
        throw runtime_error(err.what());
    }
}

// put single record into WAL

streamoff DatabaseApi::PushRecord(int type, const string &key, const string &value)
{
    string record;

    record.push_back(type);
    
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
    return offset;
}
