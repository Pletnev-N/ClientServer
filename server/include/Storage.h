#pragma once

#include <unordered_map>
#include <shared_mutex>

class Storage
{
public:
    Storage();
    std::string Get(const std::string& key);
    void Set(const std::string& key, const std::string& val);

private:
    std::shared_mutex mutex;
    std::unordered_map<std::string, std::string> data;
};