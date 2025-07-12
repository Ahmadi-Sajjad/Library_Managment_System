#include "include/Log_And_Validation_Class.hpp"
#include <iostream>
#include <filesystem>
#include <regex>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;


int getLogFileNumber(const string& filename, const string& baseName) {
    if (filename.rfind(baseName, 0) == 0) {
        string suffix = filename.substr(baseName.length() + 1);
        try {
            return stoi(suffix);
        } catch (const invalid_argument& ia) {
        }
    }
    return 0;
}

string Logger::levelConvertString(LogLevel level) {
    switch (level) {
    case DEBUG:    return "DEBUG";
    case INFO:     return "INFO";
    case WARNING:  return "WARNING";
    case ERROR:    return "ERROR";
    case CRITICAL: return "CRITICAL";
    default:       return "UNKNOWN";
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// log class functions
Logger::Logger() : cLevel(INFO) {
    logFile.open(logFilePath, ios::out | ios::app);
    if (!logFile.is_open()) {
        cout << "CRITICAL: Failed to open log file." << endl;
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Logger::setLevel(LogLevel newLevel) {
    cLevel = newLevel;
}

void Logger::log(LogLevel level, const string& module, const string& message) {

    std::lock_guard<std::mutex> lock(logMutex);

    if (level < cLevel) { return; }
    newFileIfNeeded();

    if (!logFile.is_open()) { return; }

    auto now = chrono::system_clock::now();
    auto in_time_t = chrono::system_clock::to_time_t(now);
    stringstream time_ss;
    time_ss << put_time(localtime(&in_time_t), "%Y-%m-%d %X");

    string logEntry = time_ss.str() + " [" + levelConvertString(level) + "]" + " [" + module + "]: " + message;

    logFile << logEntry << endl;
}

void Logger::newFileIfNeeded() {
    if (logFile.tellp() <= maxFileSize) {
        return;
    }
    logFile.close();

    try {
        int last_num = 0;
        string logPath = "CSVs Files/Logs/";
        string baseName = "app";

        for (const auto& entry : filesystem::directory_iterator(logPath)) {
            if (entry.is_regular_file()) {
                string filename = entry.path().filename().string();
                last_num = max(last_num, getLogFileNumber(filename, baseName));
            }
        }
        string backupPath = baseName + "_" + to_string(last_num + 1) + ".log";

        if (filesystem::exists(logFilePath)) {
            filesystem::rename(logFilePath, (logPath + backupPath));
        }

    } catch (const filesystem::filesystem_error& e) {
        cerr << "CRITICAL: Failed to rotate log file: " << e.what() << endl;
    }

    logFile.open(logFilePath, ios::out | ios::app);
}




std::vector<std::string> getLevelFilters(LogFilter filter) {
    switch (filter) {
    case DEBUG_FILTER:   return {"[DEBUG]", "[INFO]", "[WARNING]", "[ERROR]", "[CRITICAL]"};
    case INFO_FILTER:    return {"[INFO]", "[WARNING]", "[ERROR]", "[CRITICAL]"};
    case WARNING_FILTER: return {"[WARNING]", "[ERROR]", "[CRITICAL]"};
    case ERROR_FILTER:   return {"[ERROR]", "[CRITICAL]"};
    default:             return {}; // No level filtering for ALL or TIME
    }
}

void Logger::showLogs(QPlainTextEdit* plainText, LogFilter filter) {
    if (!plainText) return;
    plainText->clear();
    lock_guard<mutex> lock(logMutex);

    string logDir = "CSVs Files/Logs/";
    vector<filesystem::path> logFiles;
    try {
        if (filesystem::exists(logDir)) {
            for (const auto& entry : filesystem::directory_iterator(logDir)) {
                if (entry.is_regular_file() && entry.path().extension() == ".log") {
                    logFiles.push_back(entry.path());
                }
            }
        }
    } catch (const filesystem::filesystem_error& e) {
        plainText->setPlainText(QString("CRITICAL: Failed to access log directory: %1").arg(e.what()));
        return;
    }

    sort(logFiles.begin(), logFiles.end(), [&](const auto& a, const auto& b) {
        string filenameA = a.filename().string();
        string filenameB = b.filename().string();

        // Use your getLogFileNumber helper. Treat "app.log" specially.
        int numA = (filenameA == "app.log") ? numeric_limits<int>::max() : getLogFileNumber(filenameA, "app");
        int numB = (filenameB == "app.log") ? numeric_limits<int>::max() : getLogFileNumber(filenameB, "app");

        if (filter == TIME) {
            // For TIME, sort descending (newest first)
            return numA > numB;
        } else {
            // For all other filters, sort ascending (oldest first)
            return numA < numB;
        }
    });

    // 4. Read files and display content
    std::vector<std::string> levelFilters = getLevelFilters(filter);

    for (const auto& filePath : logFiles) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            plainText->appendPlainText(QString("--> ERROR: Could not open: %1\n").arg(filePath.string().c_str()));
            continue;
        }

        // Read all lines from the current file into a vector
        std::vector<std::string> lines;
        std::string line;
        while (getline(file, line)) {
            lines.push_back(line);
        }

        // --- The core logic change is here ---
        if (filter == TIME) {
            // For TIME, iterate backwards through the lines of the file
            for (auto it = lines.rbegin(); it != lines.rend(); ++it) {
                plainText->appendPlainText(QString::fromStdString(*it));
            }
        } else {
            // For all other filters, iterate forwards as normal
            for (const auto& forward_line : lines) {
                if (levelFilters.empty()) { // For ALL filter
                    plainText->appendPlainText(QString::fromStdString(forward_line));
                } else { // For level-specific filters
                    for (const auto& level : levelFilters) {
                        if (forward_line.find(level) != std::string::npos) {
                            plainText->appendPlainText(QString::fromStdString(forward_line));
                            break;
                        }
                    }
                }
            }
        }
    }
}




/* -------------------------------------------------------------------------------------------------------*/
// validation class functions
bool Validation::isValidString(const string& str) {
    regex pattern(R"(^[a-zA-Z\s\-]+$)");
    return regex_match(str, pattern);
}

bool Validation::isValidUserName(const string& username) {
    regex pattern("^.{5,16}$");
    return regex_match(username, pattern);
}

bool Validation::isValidPassword(const string& password) {
    regex pattern(R"(^.{5,}$)");
    return regex_match(password, pattern);
}

bool Validation::isValidDate(const string& dateStr) {
    regex datePattern(R"(^\d{4}-(0[1-9]|1[0-2])-(0[1-9]|[12]\d|3[01])$)");
    
    if (!regex_match(dateStr, datePattern)) {
        return false;
    }

    int year, month, day;
    char dash1, dash2;
    std::stringstream ss(dateStr);
    ss >> year >> dash1 >> month >> dash2 >> day;

    if (dash1 != '-' || dash2 != '-' || ss.fail()) {
        return false;
    }

    if ((month < 1) || (month > 12)) {
        return false;
    }

    time_t now = time(nullptr);
    tm* currentTime = localtime(&now);
    int currentYear = currentTime->tm_year + 1900;
    int currentMonth = currentTime->tm_mon + 1;
    int currentDay = currentTime->tm_mday;

    if (year > currentYear || 
        (year == currentYear && month > currentMonth) || 
        (year == currentYear && month == currentMonth && day > currentDay)) {
        return false;
    }

    return true;
}

bool Validation::isValidLevel(const string& l_level) {
    regex pattern(R"(^10|[1-9]$)");
    return regex_match(l_level, pattern);
}

bool Validation::isValidIssue(const string& issue) {
    regex pattern(R"(^(?:[1-9]|[1-9][0-9]|[1-9][0-9]{2}|1000)$)");
    return regex_match(issue, pattern);
}

bool Validation::isValidPages(const string& page) {
    regex pattern(R"(^\d+$)");
    return regex_match(page, pattern);
}

bool Validation::isValidDouble(const string& str_to_check) {
    regex pattern(R"(^\+?(\d+(\.\d*)?|\.\d+)$)");
    return regex_match(str_to_check, pattern);
}
