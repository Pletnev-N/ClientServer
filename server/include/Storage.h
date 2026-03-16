#pragma once

#include <unordered_map>
#include <shared_mutex>
#include <thread>
#include <chrono>

class Storage
{
public:
    Storage();
    bool Init(const std::string& file, int saveIntervalInSec = 1);
    bool Get(const std::string& key, std::string& val);
    void Set(const std::string& key, const std::string& val);

private:
    bool ReadFile();
    void WriteFile();

    std::shared_mutex mutex;
    std::unordered_map<std::string, std::string> data;
    std::jthread saveThread;
    std::string filePath;
    bool needSave;
    int saveInterval;
};