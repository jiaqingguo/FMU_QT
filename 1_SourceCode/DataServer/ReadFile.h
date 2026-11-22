#pragma once
#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include <io.h>
#include <tchar.h>
#include <sstream>
#include <map>
#include <algorithm>
#include <cctype>
#include "UDP.h"

#ifdef _WIN32
    #include <windows.h>
    #include <direct.h>  // 用于_getcwd
#define getcwd _getcwd
#define chdir _chdir
#else
    #include <unistd.h>  // 用于getcwd, chdir
#endif

#ifdef _DEBUG
#define BUILD_MODE "Debug"
#else
#define BUILD_MODE "Release"
#endif
using namespace std;
class ConfigParser {
private:
    std::map<std::string, std::string> m_config;
    std::string m_filePath;
    bool m_loaded = false;

public:
    ConfigParser() = default;
    explicit ConfigParser(const std::string& filePath) : m_filePath(filePath) {}

    // 加载配置文件
    bool load(const std::string& filePath = "")
    {
        if (!filePath.empty())
        {
            m_filePath = filePath;
        }
        //错误: 未指定配置文件路径
        if (m_filePath.empty())
        {
            m_loaded = false;
            return false;
        }

        std::ifstream file(m_filePath);
        //错误: 无法打开配置文件
        if (!file.is_open())
        {
            m_loaded = false;
            return false;
        }

        m_config.clear();
        std::string line;
        int lineNumber = 0;

        while (std::getline(file, line))
        {
            lineNumber++;
            // 去除字符串两端空白
            line = trim(line);
            // 跳过空行
            if (line.empty())
            {
                continue;
            }
            // 跳过注释行（以#开头）
            if (line[0] == '#')
            {
                continue;
            }
            // 查找等号位置
            size_t eqPos = line.find('=');
            if (eqPos == std::string::npos)
            {
                std::cerr << "Warning: invalid format at line " << lineNumber << ": " << line << std::endl;
                continue;
            }
            // 提取键和值
            std::string key = trim(line.substr(0, eqPos));
            std::string value = trim(line.substr(eqPos + 1));
            if (key.empty())
            {
                std::cerr << "Warning: empty key at line " << lineNumber << std::endl;
                continue;
            }
            // 存储配置
            m_config[key] = value;
        }
        file.close();
        m_loaded = true;
        return true;
    }

    // 检查是否已加载配置文件
    bool isLoaded() const
    {
        return m_loaded;
    }

    // 获取字符串值（从配置文件中读取）
    std::string getString(const std::string& key, const std::string& defaultValue = "") const
    {
        if (!m_loaded)
        {
            return defaultValue;
        }

        auto it = m_config.find(key);
        if (it != m_config.end())
        {
            return it->second;
        }
        else
        {
            return defaultValue;  // 键不存在，返回默认值
        }
    }

    // 获取整数值（从配置文件中读取）
    int getInt(const std::string& key, int defaultValue = 0) const
    {
        std::string value = getString(key, "");
        if (value.empty())
        {
            return defaultValue;
        }
        try {
            return std::stoi(value);
        }
        catch (...)
        {
            return defaultValue;
        }
    }

    // 获取布尔值
    bool getBool(const std::string& key, bool defaultValue = false) const
    {
        std::string value = toLower(getString(key, ""));

        if (value.empty())
        {
            return defaultValue;
        }

        if (value == "true" || value == "1" || value == "yes" || value == "on")
        {
            return true;
        }
        else if (value == "false" || value == "0" || value == "no" || value == "off")
        {
            return false;
        }

        return defaultValue;
    }

    // 检查键是否存在
    bool hasKey(const std::string& key) const
    {
        return m_config.find(key) != m_config.end();
    }

    // 获取所有配置
    const std::map<std::string, std::string>& getAll() const
    {
        return m_config;
    }

    //// 打印所有配置
    //void printAll() const
    //{
    //	if (!m_loaded)
    //	{
    //		std::cout << "配置文件未加载" << std::endl;
    //		return;
    //	}
    //	// 使用迭代器代替结构化绑定
    //	std::map<std::string, std::string>::const_iterator it;
    //	for (it = m_config.begin(); it != m_config.end(); ++it)
    //	{
    //		std::cout << it->first << "=" << it->second << std::endl;
    //	}
    //}

private:
    // 辅助函数：去除字符串两端空白
    static std::string trim(const std::string& str)
    {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";

        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, last - first + 1);
    }

    // 转换为小写
    static std::string toLower(const std::string& str)
    {
        std::string result = str;
        std::transform(result.begin(), result.end(), result.begin(),
            [](unsigned char c) { return std::tolower(c); });
        return result;
    }
};
class GetConfigData
{
private:
    // 获取可执行文件所在目录（不含尾随反斜杠）
    std::string getExeDirectory()
    {
        char buffer[MAX_PATH] = {0};
        DWORD len = GetModuleFileNameA(NULL, buffer, MAX_PATH);
        if (len > 0 && len < MAX_PATH)
        {
            std::string fullPath(buffer);
            size_t pos = fullPath.find_last_of("\\/");
            if (pos != std::string::npos)
            {
                return fullPath.substr(0, pos);
            }
        }
        return "";
    }

    std::string getCurrentDirectory()
    {
        char buffer[1024];
        if (getcwd(buffer, sizeof(buffer)) != nullptr)
        {
            return std::string(buffer);
        }
        return "";
    }

    // 按优先级查找 Config.ini：1) exe 目录  2) exe 父目录  3) 工作目录
    std::string findConfigPath()
    {
        const std::string fileName = "Config.ini";

        // 辅助 lambda：检查文件是否存在
        auto fileExists = [](const std::string& path) -> bool {
            std::ifstream test(path);
            return test.good();
        };

        std::string exeDir = getExeDirectory();

        // 1) 先查 exe 所在目录
        if (!exeDir.empty())
        {
            std::string path = exeDir + "\\" + fileName;
            if (fileExists(path))
                return path;
        }

        // 2) 再查 exe 父目录（常见：Config.ini 在项目根，exe 在 debug/ 子目录）
        if (!exeDir.empty())
        {
            size_t pos = exeDir.find_last_of("\\/");
            if (pos != std::string::npos)
            {
                std::string parentDir = exeDir.substr(0, pos);
                std::string path = parentDir + "\\" + fileName;
                if (fileExists(path))
                    return path;
            }
        }

        // 3) 再查工作目录
        std::string cwd = getCurrentDirectory();
        if (!cwd.empty())
        {
            std::string path = cwd + "\\" + fileName;
            if (fileExists(path))
                return path;
        }

        // 都找不到则返回 exe 目录下的路径（用于创建新文件）
        if (!exeDir.empty())
            return exeDir + "\\" + fileName;
        if (!cwd.empty())
            return cwd + "\\" + fileName;
        return fileName;
    }
public:
    //当配置文件中添加其它键值对数据时，在此添加变量即可
    std::string protocol;
    std::string sendIp;
    int sendPort;
    std::string localIp;
    int localPort;


    int readIniFile()
    {
        // 按优先级查找 Config.ini：exe 目录 → 工作目录
        std::string configPath = findConfigPath();

        ConfigParser config;
        if (config.load(configPath))
        {
            // 注意：这里的默认值只在文件里没有值时使用
            protocol = config.getString("Protocol", "UDP");
            sendIp = config.getString("SendIpAddress", "0.0.0.0");
            sendPort = config.getInt("SendPortAddress", 0000);
            localIp = config.getString("LocalIpAddress", "0.0.0.0");
            localPort = config.getInt("LocalPortAddress", 0000);
        }
        else
        {
            //配置文件不存在，会自动创建配置文件，但是文件中的内容需要自己填充
            std::ofstream file(configPath);
            if (file.is_open())
            {
                file.close();
            }
            else
            {
                std::cerr << "Failed to create config file: " << configPath << std::endl;
            }
        }
        return 0;
    }
};

