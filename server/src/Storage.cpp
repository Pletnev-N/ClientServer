#include "Storage.h"

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <mutex>

Storage::Storage()
    : needSave(false)
    , filePath("")
    , saveInterval(1)
{
}

bool Storage::Init(const std::string& file, int saveIntervalInSec)
{
    filePath = file;
    saveInterval = saveIntervalInSec;

    if (!ReadFile())
    {
        std::cerr << "ERROR: can't read storage file" << std::endl;
        return false;
    }

    saveThread = std::jthread([this]()
        {
            while (true)
            {
                std::this_thread::sleep_for(std::chrono::seconds(saveInterval));
                WriteFile();
            }
        });
    return true;
}

bool Storage::Get(const std::string& key, std::string& val)
{
    std::shared_lock lock(mutex);

    auto it = data.find(key);
    if (it == data.end())
    {
        return false;
    }
    val = it->second;
    return true;
}

void Storage::Set(const std::string& key, const std::string& val)
{
    std::unique_lock lock(mutex);
    data[key] = val;
    needSave = true;
}

bool Storage::ReadFile()
{
    std::fstream file(filePath, std::ios::in | std::ios::out | std::ios::app);

    if (!file.is_open())
    {
        return false;
    }

    file.seekg(0);

    std::string line;
    while (std::getline(file, line))
    {
        size_t pos = line.find('=');
        if (pos != std::string::npos)
        {
            data[line.substr(0, pos)] = line.substr(pos + 1);
        }
        else
        {
            file.close();
            return false;
        }
    }

    file.close();
    return true;
}

void Storage::WriteFile()
{
    std::shared_lock lock(mutex);
    if (needSave)
    {
        std::ofstream outFile(filePath, std::ios::out | std::ios::trunc);
        if (!outFile)
        {
            std::cerr << "ERROR: can't open storage file for writing" << std::endl;
        }

        for (const auto& [key, value] : data)
        {
            outFile << key << "=" << value << "\n";
        }

        outFile.close();
        needSave = false;
    }
}
