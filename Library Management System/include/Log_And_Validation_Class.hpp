#pragma once
#include "include/User_Managment_Class.hpp"
#include "include/Enums_Class.hpp"
#include <string>
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <mutex>
#include <QListWidget>
using namespace std;

class Logger {
public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    void setLevel(LogLevel newLevel);

    void log(LogLevel level, const string& module, const string& message);

    void showLogs(QListWidget* listText, UserLevel filter);

    Logger(const Logger&) = delete;
    void operator=(const Logger&) = delete;

private:
    Logger();
    ~Logger();

    std::mutex logMutex;

    void newFileIfNeeded();

    ofstream logFile;
    LogLevel cLevel;
    const string logFilePath = "CSVs Files/Logs/app.log";
    const long maxFileSize = 10 * 1024 * 1024;

    string levelConvertString(LogLevel level);
};


class Validation {
    public:
        static bool isValidString(const string& str);
        static bool isValidUserName(const string& username);
        static bool isValidPassword(const string& password);
        static bool isValidDate(const string& dateStr);
        static bool isValidLevel(const string& l_level);
        static bool isValidIssue(const string& issue);
        static bool isValidPages(const string& page);
        static bool isValidDouble(const string& str_to_check);
};
