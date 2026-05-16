#pragma once
#include <fstream>
#include <string>
#include <chrono>
#include <mutex>
#include <sstream>
#include <iomanip>
#include <Windows.h>

// Конвертация UTF-8 <-> wide
inline std::string WStringToUTF8(const std::wstring& wstr)
{
    if (wstr.empty()) return std::string();
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], static_cast<int>(wstr.size()), NULL, 0, NULL, NULL);
    std::string result(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], static_cast<int>(wstr.size()), &result[0], size_needed, NULL, NULL);
    return result;
}

inline std::wstring UTF8ToWString(const std::string& str)
{
    if (str.empty()) return std::wstring();
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], static_cast<int>(str.size()), NULL, 0);
    std::wstring result(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], static_cast<int>(str.size()), &result[0], size_needed);
    return result;
}

class Logger
{
public:
    enum class Level { Info, Warning, Error };

    static void Init(const std::wstring& filePath, CWnd* pLogWindow = nullptr);
    static void Log(Level level, const std::string& message);
    static void Info(const std::string& msg) { Log(Level::Info, msg); }
    static void Warning(const std::string& msg) { Log(Level::Warning, msg); }
    static void Error(const std::string& msg) { Log(Level::Error, msg); }

private:
    static std::ofstream m_file;   // обычный ofstream, пишем UTF-8
    static std::mutex m_mutex;
    static CWnd* m_pLogWnd;
    static std::wstring LevelToString(Level level);
};