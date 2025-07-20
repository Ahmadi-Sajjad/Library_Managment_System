#include "include/User_Managment_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "include/Mainwindow_Class.hpp"
#include "include/Log_And_Validation_Class.hpp"
#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <QHeaderView>
#include <QLineEdit>
#include <filesystem>
#include <QSettings>

using namespace std;
namespace fs = std::filesystem;

string cleanString(const string &s);

string get_timestamp() {

    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);

    tm buf;
    localtime_s(&buf, &now_time);

    stringstream ss;
    ss << put_time(&buf, "%Y-%m-%d_%H-%M-%S");

    return ss.str();
}

double timeDiff(const string& past_timestamp) {
    tm tm = {};
    stringstream ss(past_timestamp);
    ss >> get_time(&tm, "%Y-%m-%d_%H-%M-%S");

    auto past_time_point = chrono::system_clock::from_time_t(mktime(&tm));
    auto now = chrono::system_clock::now();

    chrono::duration<double> difference_in_seconds = now - past_time_point;

    // Convert the difference from seconds to hours
    double difference_in_hours = difference_in_seconds.count() / 3600.0;

    return difference_in_hours;
}

const string getRate(const string& p_sum, const string& p_count) {
    double sum_val = 0.0;
    double count_val = 0.0;
    double average_rate = 0.0;

    try {
        sum_val = stod(cleanString(p_sum));
        count_val = stod(cleanString(p_count));
    } catch (const invalid_argument& ia) {
        cout << "error conveting stoi in getRate function \n";
        return "0";
    }

    if (count_val > 0) {
        average_rate = sum_val / count_val;
    }

    stringstream ss;
    ss << average_rate;
    string result = ss.str();

    if (result.length() > 4) {
        result = result.substr(0, 4);
        if (result.back() == '.') {
            result.pop_back();
        }
    }
    return result;
}

string doubleFormat(const string& number_string) {

    double number;
    try {
        number = std::stod(number_string);
    } catch (const std::invalid_argument& e) {
        return number_string;
    }

    std::stringstream ss;
    ss << number;

    return ss.str();
}

bool containsCaseInsensitive(const string& t_title, const string& search);

string levelToString(UserLevel level) {
    switch (level) {
    case HEAD_LIBRARIAN: return "HeadLibrarian";
    case TECHNICIAN:     return "Technician";
    case MANAGER:        return "Manager";
    case ASSISTANT:      return "Assistant";
    case ACCOUNTANT:     return "Accountant";
    default:             return "Unknown";
    }
}

chrono::system_clock::time_point stringToTime(const string& timestamp_str) {
    tm tm = {};
    stringstream ss(timestamp_str);
    ss >> get_time(&tm, "%Y-%m-%d_%H-%M-%S");
    return chrono::system_clock::from_time_t(mktime(&tm));
}

int countReservationsInFile(const string& filePath) {
    fstream file(filePath, ios::in);
    if (!file.is_open()) { return -1; }
    string line;
    int count = 0;
    while (getline(file, line)) { if (!line.empty()) { count++; } }
    file.close();
    return (count - 2);
}

/*======================================================================================*/
// General
int RegularUser::UID = 1000;

void RegularUser::setFirstName(const string &input) { this->firstName = input; }

void RegularUser::setLastName(const string &input) { this->lastName = input; }

void RegularUser::setUserName(const string &input) { this->username = input; }

void RegularUser::setPassword(const string &input) { this->password = input;}

void RegularUser::setBalance(const double &input) { this->balance = input; }

void RegularUser::setFine(const double &input) { this->fine = input; }

///complete
bool RegularUser::doseUserNameExist(const string &usernameInput, const int& choice) {
    bool check = false;
    QSettings settings("settings.ini", QSettings::IniFormat);
    string librarianPath = settings.value("Paths/LibrarianFile", "CSVs Files/General/Librarians.csv").toString().toStdString();
    string regularUserPath = settings.value("Paths/UserFile", "CSVs Files/General/RegularUsers.csv").toString().toStdString();

    if(choice == 1) {
        fstream inputFile_L(librarianPath, ios::in);
        if (inputFile_L.is_open()) {
            bool isFirstLine = true;
            string line,first_name, last_name, user_name, pass_word;
            while (getline(inputFile_L, line)) {
                if (isFirstLine) {
                    isFirstLine = false;
                    continue;
                }

                stringstream ss(line);
                getline(ss, id, ',');
                getline(ss, first_name, ',');
                getline(ss, last_name, ',');
                getline(ss, user_name, ',');
                getline(ss, pass_word, ',');

                if (cleanString(user_name) == cleanString(usernameInput)) { check = true; }
            }
            inputFile_L.close();
        } else {
            Logger::getInstance().log(CRITICAL, "UserDB", "Failed to open Librarian user file at path: " + librarianPath);
            return false;
        }
    } else if(choice == 2) {
        fstream inputFile_RU(regularUserPath, ios::in);
        if (inputFile_RU.is_open()) {
            bool isFirstLine = true;
            string line, first_name, last_name, user_name, pass_word;
            while (getline(inputFile_RU, line)) {
                if (isFirstLine) {
                    isFirstLine = false;
                    continue;
                }

                stringstream ss(line);
                getline(ss, id, ',');
                getline(ss, first_name, ',');
                getline(ss, last_name, ',');
                getline(ss, user_name, ',');
                getline(ss, pass_word, ',');

                if (cleanString(user_name) == cleanString(usernameInput)) { check = true; }
            }
            inputFile_RU.close();
        } else {
            Logger::getInstance().log(CRITICAL, "UserDB", "Failed to open Regular User file at path: " + regularUserPath);
            return false;
        }
    }
    return check;
}

///complete
string RegularUser::getUserID(const string& user_Name) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/UserFile").toString().toStdString();

    Logger::getInstance().log(INFO, "UserIDLookup", "Attempting to find User ID for regular user: '" + user_Name + "'.");

    fstream inputFile_RU(filePath, ios::in);
    if (!inputFile_RU.is_open()) {
        Logger::getInstance().log(ERROR, "UserIDLookup", "Failed to open regular user data file: " + filePath);
        return "";
    }

    string line;
    getline(inputFile_RU, line);

    while (getline(inputFile_RU, line)) {
        stringstream ss(line);
        string current_id, first_name, last_name, current_user_name;

        getline(ss, current_id, ',');
        getline(ss, first_name, ',');
        getline(ss, last_name, ',');
        getline(ss, current_user_name, ',');

        if (cleanString(current_user_name) == cleanString(user_Name)) {
            inputFile_RU.close();
            string foundId = cleanString(current_id);
            Logger::getInstance().log(INFO, "UserIDLookup", "Found match. Username: '" + user_Name + "' corresponds to ID: '" + foundId + "'.");
            return foundId;
        }
    }
    inputFile_RU.close();

    Logger::getInstance().log(WARNING, "UserIDLookup", "Regular user '" + user_Name + "' not found in the system.");
    return "";
}

/*====================================================================================================================*/
// Regular user
///complete
bool RegularUser::addUser(const string& p_name, const string& p_lastName, const string& p_userName, const string& p_password) {
    bool pass = false;
    bool pass_1 = false;
    bool pass_2 = false;
    setUserID("UI");
    setFirstName(p_name);
    setLastName(p_lastName);
    setUserName(p_userName);
    setPassword(p_password);
    setBalance(0);
    setFine(0);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string userFilePath = settings.value("Paths/UserFile", "CSVs Files/General/RegularUsers.csv").toString().toStdString();
    string borrowDirPath = settings.value("Paths/BorrowDir", "CSVs Files/Regular Users/Borrow/").toString().toStdString();
    string reserveDirPath = settings.value("Paths/ReserveDir", "CSVs Files/Regular Users/Reserve/").toString().toStdString();
    Logger::getInstance().log(INFO, "AccountCreation", "Adding new regular user '" + username + "' with generated ID: " + id);

    fstream outputFile_main(userFilePath, ios::in);
    bool empty_main = (outputFile_main.peek() == ifstream::traits_type::eof());
    outputFile_main.close();

    fstream outputFileAdd_main(userFilePath, ios::app);
    if (outputFileAdd_main.is_open()) {
        if (empty_main) {
            outputFileAdd_main << "User_ID,FirstName,LastName,UserName,Password,Balance,Fines\n";
            outputFileAdd_main << string(89, '-') << '\n';
        }
        outputFileAdd_main << id << ","
                           << firstName << ","
                           << lastName << ","
                           << username << ","
                           << password << ","
                           << to_string(balance) << ","
                           << to_string(fine) << "\n";

        outputFileAdd_main.close();
        pass = true;
        Logger::getInstance().log(DEBUG, "AccountCreation", "Successfully wrote to RegularUsers.csv for user " + id);
    } else {
        Logger::getInstance().log(ERROR, "AccountCreation", "Failed to open RegularUsers.csv for user " + id);
    }

    fstream outputFileAdd_B(borrowDirPath + id + ".csv", ios::app);
    if (outputFileAdd_B.is_open()) {

        outputFileAdd_B << id << ","
                      << firstName << ","
                      << lastName << ","
                      << username << ","
                      << password << "\n";

        outputFileAdd_B << string(64, '-') << '\n';
        outputFileAdd_B.close();
        pass_1 = true;
        Logger::getInstance().log(DEBUG, "AccountCreation", "Successfully created Borrow file for user " + id);
    } else {
        Logger::getInstance().log(ERROR, "AccountCreation", "Failed to create Borrow file for user " + id);
    }

    fstream outputFileAdd_R(reserveDirPath + id + ".csv", ios::app);
    if (outputFileAdd_R.is_open()) {

        outputFileAdd_R << id << ","
                      << firstName << ","
                      << lastName << ","
                      << username << ","
                      << password << "\n";

        outputFileAdd_R << string(64, '-') << '\n';
        outputFileAdd_R.close();
        pass_2 = true;
        Logger::getInstance().log(DEBUG, "AccountCreation", "Successfully created Reserve file for user " + id);
    } else {
        Logger::getInstance().log(ERROR, "AccountCreation", "Failed to create Reserve file for user " + id);
    }

    if(pass && pass_1 && pass_2) {
        Logger::getInstance().log(INFO, "AccountCreation", "All files for user '" + username + "' (ID: " + id + ") created successfully.");
        return true;
    } else {
        Logger::getInstance().log(ERROR, "AccountCreation", "User creation failed for '" + username + "' (ID: " + id + "). One or more files could not be created.");
        return false;
    }
}

///complete
bool RegularUser::dosePasswordMatch(const string &usernameInput, const string &passwordInput) {
    bool check = false;
    QSettings settings("settings.ini", QSettings::IniFormat);
    string regularUserPath = settings.value("Paths/UserFile", "CSVs Files/General/RegularUsers.csv").toString().toStdString();

    fstream inputFile_RU(regularUserPath, ios::in);
    if (inputFile_RU.is_open()) {
        bool isFirstLine = true;
        string line, id, first_name, last_name, user_name, pass_word;
        while (getline(inputFile_RU, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            stringstream ss(line);
            getline(ss, id, ',');
            getline(ss, first_name, ',');
            getline(ss, last_name, ',');
            getline(ss, user_name, ',');
            getline(ss, pass_word, ',');

            if (cleanString(user_name) == cleanString(usernameInput)) {
                if(cleanString(pass_word) == cleanString(passwordInput)) {
                    check = true;
                }
                break;
            }
        }
        inputFile_RU.close();
    } else {
        Logger::getInstance().log(CRITICAL, "UserDB", "Failed to open Regular User file at path: " + regularUserPath);
        return false;
    }
    return check;
}

///complete
void RegularUser::showBorrow(const string& UID, QTableWidget *table) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string borrowDirPath = settings.value("Paths/BorrowDir", "CSVs Files/Regular Users/Borrow/").toString().toStdString();
    string userPathFile = borrowDirPath + UID + ".csv";

    fstream inputFile(userPathFile, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(ERROR, "UserActivity", "Could not open borrow file for user: " + UID);
        return;
    }

    table->setRowCount(0);

    string h1, h2, line;
    getline(inputFile, h1);
    getline(inputFile, h2);

    while (getline(inputFile, line)) {
        stringstream ss(line);
        string time, id, title, writer, category, published, pages, issue, major, view, borrow, sum, count;

        getline(ss, time, ',');
        getline(ss, id, ',');
        getline(ss, title, ',');
        getline(ss, writer, ',');
        getline(ss, category, ',');
        getline(ss, published, ',');
        getline(ss, pages, ',');

        string path = Book::findFileForBID(id);
        if (path.find("AddTextBook.csv") != string::npos) {
            getline(ss, major, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');
        } else if (path.find("AddMagazine.csv") != string::npos) {
            getline(ss, issue, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');
        }

        string rate = getRate(sum, count);
        rate += " ⭐";
        int row = table->rowCount();
        table->insertRow(row);

        if (path.find("AddTextBook.csv") != string::npos) {
            table->setItem(row, 0, new QTableWidgetItem("Text Book"));
        } else if (path.find("AddMagazine.csv") != string::npos) {
            table->setItem(row, 0, new QTableWidgetItem("Magazine"));
        }

        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
        table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
        table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
        table->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
    }
    inputFile.close();
}

///complete
void RegularUser::showReservations(const string& UID, QTableWidget *table) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string reserveDirPath = settings.value("Paths/ReserveDir", "CSVs Files/Regular Users/Reserve/").toString().toStdString();
    string userPathFile = reserveDirPath + UID + ".csv";

    Logger::getInstance().log(INFO, "UserActivity", "Loading reservation list for user: " + UID);

    table->setRowCount(0);
    fstream inputFile(userPathFile, ios::in);
    if (inputFile.is_open()) {
        string h1, h2, line, id, timeStamp, title, writer, category, published;
        getline(inputFile, h1);
        getline(inputFile, h2);

        while (getline(inputFile, line)) {

            stringstream ss(line);
            getline(ss, id, ',');
            getline(ss, timeStamp, ',');
            string type = Book::findFileForBID(id);

            string info = Book::getBookInfo(id);
            stringstream tt(info);
            getline(tt, id, ',');
            getline(tt, title, ',');
            getline(tt, writer, ',');
            getline(tt, category, ',');
            getline(tt, published, ',');

            string date = "N/A", time = "N/A";
            if (timeStamp.length() >= 16) {
                date = timeStamp.substr(0, 10);
                time = timeStamp.substr(11, 2) + ":" + timeStamp.substr(14, 2);
            }

            int row = table->rowCount();
            table->insertRow(row);

            if (type == "CSVs Files/Book/AddTextBook.csv") {
                table->setItem(row, 0, new QTableWidgetItem("Text Book"));
            } else if (type == "CSVs Files/Book/AddMagazine.csv") {
                table->setItem(row, 0, new QTableWidgetItem("Magazine"));
            }

            table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
            table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
            table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
            table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
            table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
            table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(date))));
            table->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(time))));

        }
    } else {
        Logger::getInstance().log(WARNING, "UserActivity", "No reservation file found for user: " + UID);
        table->setRowCount(0);
        return;
    }
}

///complete
int RegularUser::showLoanHistory(const string& UID, QTableWidget *table) {
    int count = 0;
    QSettings settings("settings.ini", QSettings::IniFormat);
    string historyDirPath = settings.value("Paths/LoanHistoryDir", "CSVs Files/Regular Users/Loan History/").toString().toStdString();
    string historyFilePath = historyDirPath + UID + ".csv";

    fstream inputFile(historyFilePath, ios::in);
    if (!inputFile.is_open()) {
         Logger::getInstance().log(ERROR, "UserActivity", "Could not open loan history for user: " + UID);
        return -1;
    }
    string line, b_time, r_time, id, title, writer, category, pDate, pages, dump;

    while (getline(inputFile, line)) {
        count++;

        stringstream ss(line);
        getline(ss, b_time, ',');
        getline(ss, id, ',');
        getline(ss, title, ',');
        getline(ss, writer, ',');
        getline(ss, category, ',');
        getline(ss, pDate, ',');
        getline(ss, pages, ',');
        getline(ss, dump, ',');
        getline(ss, dump, ',');
        getline(ss, dump, ',');
        getline(ss, dump, ',');
        getline(ss, dump, ',');
        getline(ss, r_time, ',');

        string Rdate;
        string Bdate = b_time.substr(0, 10);
        if (!r_time.empty()) {
            Rdate = r_time.substr(0, 10);
        } else {
            Rdate = "Not Returned Yet.";
        }


        int row = table->rowCount();
        table->insertRow(row);

        string type = Book::findFileForBID(id);
        if (type.find("AddTextBook.csv") != string::npos) {
            table->setItem(row, 0, new QTableWidgetItem("Text Book"));
        } else if (type.find("AddMagazine.csv") != string::npos) {
            table->setItem(row, 0, new QTableWidgetItem("Magazine"));
        }

        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
        table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pDate))));
        table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(Bdate))));
        table->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(Rdate))));
    }
    return count;
}

///complete
string RegularUser::getAvgLoan() {

    QSettings settings("settings.ini", QSettings::IniFormat);
    string path = settings.value("Paths/LoanHistoryDir", "CSVs Files/Regular Users/Loan History/").toString().toStdString();

    Logger::getInstance().log(INFO, "Analytics", "Generating loan analytics report from directory: " + path);

    double total_duration_seconds = 0;
    int completed_loans_count = 0;
    int on_time_returns = 0;

    for (const auto& entry : fs::directory_iterator(path)) {
        if (entry.is_regular_file() && entry.path().extension() == ".csv") {
            fstream historyFile(entry.path(), ios::in);
            if (!historyFile.is_open()) {
                Logger::getInstance().log(WARNING, "Analytics", "Could not open loan history file: " + entry.path().string());
                continue;
            }

            string line;
            while (getline(historyFile, line)) {
                if (line.empty()) continue;

                stringstream ss(line);
                string part;
                vector<string> parts;
                while (getline(ss, part, ',')) {
                    parts.push_back(part);
                }

                if (parts.size() > 11) {
                    string borrow_time_str = parts[0];
                    string return_time_str = parts.back();

                    auto borrow_time = stringToTime(borrow_time_str);
                    auto return_time = stringToTime(return_time_str);

                    if (return_time > borrow_time) {
                        chrono::duration<double> difference = return_time - borrow_time;
                        total_duration_seconds += difference.count();
                        completed_loans_count++;

                        string book_id = parts[1];
                        if (Book::fineCalculator(book_id, borrow_time_str) == 0.0) {
                            on_time_returns++;
                        }
                    }
                }
            }
            historyFile.close();
        }
    }

    if (completed_loans_count == 0) {
        Logger::getInstance().log(WARNING, "Analytics", "No completed loan records found to generate report.");
        return "0.00%,No completed loans found.";
    }

    double on_time_rate = (static_cast<double>(on_time_returns) / completed_loans_count) * 100.0;
    stringstream rate_ss;
    rate_ss << fixed << setprecision(2) << on_time_rate << "%,";

    double avg_seconds = total_duration_seconds / completed_loans_count;

    long long total_s = static_cast<long long>(avg_seconds);
    long long s = total_s % 60;
    long long m = (total_s / 60) % 60;
    long long h = (total_s / 3600) % 24;
    long long d = (total_s / 86400) % 7;
    long long w = (total_s / 604800) % 4;
    long long mo = total_s / 2629746;

    stringstream result_ss;

    if (mo > 0) { result_ss << mo << " Months"; }
    if (w > 0) { result_ss << ", " << w << " Weeks"; }
    if (d > 0) { result_ss << ", " << d << " Days"; }
    if (h > 0) { result_ss << ", " << h << " Hours"; }
    if (m > 0) { result_ss << ", " << m << " Minutes"; }
    if (s > 0) { result_ss << ", " << s << " Seconds"; }

    string result = result_ss.str();

    if (result.rfind(", ", 0) == 0) {
        result = result.substr(2);
    }

    if (result.empty()) {
        return "Less than a second.";
    }

    Logger::getInstance().log(DEBUG, "Analytics", "Loan report generated. On-time rate: " + to_string(on_time_rate) + "%, Avg duration: " + result);

    return rate_ss.str() + result;
}

///complete
void RegularUser::reserveQueueCount(QTableWidget *table) {
    table->setRowCount(0);
    QSettings settings("settings.ini", QSettings::IniFormat);
    std::string path = settings.value("Paths/BookIDs", "CSVs Files/Book/BIDs/").toString().toStdString();

    Logger::getInstance().log(INFO, "Report", "Generating book reservation queue report from: " + path);

    for (const auto& entry : fs::directory_iterator(path)) {
        if (entry.is_regular_file() && entry.path().extension() == ".csv") {

            fstream userFile(entry.path(), ios::in);
            if (!userFile.is_open()) { continue; }

            string header;
            getline(userFile, header);
            userFile.close();
            if (header.empty()) { continue; }

            int reservationCount = countReservationsInFile(entry.path().string());
            string count = "     " + to_string(reservationCount);

            stringstream ss(header);
            string  type,id, title, writer, category, published;
            getline(ss, type, ',');
            getline(ss, id, ',');

            string info = Book::getBookInfo(id);
            if (info.empty()) {
                Logger::getInstance().log(WARNING, "Report", "Could not find book details for a reservation file with ID: " + id);
                continue;
            }

            stringstream tt(info);
            getline(tt, id, ',');
            getline(tt, title, ',');
            getline(tt, writer, ',');
            getline(tt, category, ',');
            getline(tt, published, ',');

            int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(type))));
            table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
            table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
            table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
            table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
            table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
            table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(count)));
        }
    }
    Logger::getInstance().log(DEBUG, "Report", "Reservation queue report generated successfully.");
}

//========================================================
// borrow and reservation section
///complete
bool RegularUser::reserveBook(const string& BID, const string& UID) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string bookFilePath = settings.value("Paths/BookIDs").toString().toStdString() + BID + ".csv";
    string userFilePath = settings.value("Paths/ReserveDir").toString().toStdString() + UID + ".csv";

    string infoLine_book = UID + "," + get_timestamp();
    string infoLine_user = BID + "," + get_timestamp();

    ifstream bookCheck(bookFilePath);
    if (!bookCheck.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookReserve", "Failed to open book file: " + bookFilePath);
        return false;
    }
    bookCheck.close();

    ifstream userCheck(userFilePath);
    if (!userCheck.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookReserve", "Failed to open user file: " + userFilePath);
        return false;
    }
    userCheck.close();

    ofstream bookFile(bookFilePath, ios::app);
    if (!bookFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookReserve", "Failed to open book file for writing: " + bookFilePath);
        return false;
    }

    ofstream userFile(userFilePath, ios::app);
    if (!userFile.is_open()) {
        bookFile.close();
        Logger::getInstance().log(CRITICAL, "BookReserve", "Failed to open user file for writing: " + userFilePath);
        return false;
    }

    bookFile << infoLine_book << "\n";
    userFile << infoLine_user << "\n";

    bookFile.close();
    userFile.close();
    return true;
}

///complete
bool RegularUser::loadReservations(const string& BID, const string& UID) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string bookReservePath = settings.value("Paths/BookIDs").toString().toStdString();
    string userReservePath = settings.value("Paths/ReserveDir").toString().toStdString();

    string bookFilePath = bookReservePath + BID + ".csv";
    string userFilePath = userReservePath + UID + ".csv";

    processReservationFile(bookFilePath, true);
    processReservationFile(userFilePath, false);

    return true;
}

///complete
void RegularUser::processReservationFile(const string& filePath, const bool& loadToQueue) {
    vector<string> reservations;
    string header1, header2;

    QSettings settings("settings.ini", QSettings::IniFormat);
    int expiryHours = settings.value("LibraryRules/ReservationExpiryHours", 24).toInt();

    ifstream inputFile(filePath);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(ERROR, "Reservations", "Could not open reservation file for reading: " + filePath);
        return;
    }

    getline(inputFile, header1);
    getline(inputFile, header2);
    string line;
    while (getline(inputFile, line)) {
        if (!line.empty()) {
            reservations.push_back(line);
        }
    }
    inputFile.close();

    while (!reservations.empty()) {
        stringstream ss(reservations.front());
        string id, timestamp;
        getline(ss, id, ',');
        getline(ss, timestamp);

        if (timeDiff(timestamp) > expiryHours) {
            reservations.erase(reservations.begin());
            Logger::getInstance().log(INFO, "Reservations", "Removed expired reservation for user '" + id + "' from file: " + filePath);
        } else {
            break;
        }
    }

    for (size_t i = 0; i < reservations.size(); ++i) {
        stringstream line_ss(reservations[i]);
        string current_id;
        getline(line_ss, current_id, ',');
        reservations[i] = current_id + "," + get_timestamp();
    }

    ofstream outputFile(filePath);
    if (!outputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "Reservations", "Could not open reservation file for writing: " + filePath);
        return;
    }

    outputFile << header1 << "\n";
    outputFile << header2 << "\n";
    for (const auto& reservationLine : reservations) {
        outputFile << reservationLine << "\n";
    }
    outputFile.close();


    if (loadToQueue) {
        while(!this->reserve_queue.empty()) { this->reserve_queue.pop(); }

        for (const auto& reservationLine : reservations) {
            std::stringstream ss(reservationLine);
            std::string id;
            getline(ss, id, ',');
            this->reserve_queue.push(id);
        }
        Logger::getInstance().log(INFO, "Reservations", "Successfully processed and loaded reservation queue for: " + filePath);
    }
}

///complete
void RegularUser::updateReservationFileAfterBorrow(const string& BID, const string& UID) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string bookReservePath = settings.value("Paths/BookIDs").toString().toStdString();
    string userReservePath = settings.value("Paths/ReserveDir").toString().toStdString();

    {
        string bookFilePath = bookReservePath + BID + ".csv";
        string header_book_1, header_book_2;
        vector<string> reservations_book;

        ifstream inputFile_book(bookFilePath, ios::in);
        if (!inputFile_book.is_open()) {
            Logger::getInstance().log(ERROR, "UpdateReservation", "Could not open book reservation file: " + bookFilePath);
            return;
        }

        getline(inputFile_book, header_book_1);
        getline(inputFile_book, header_book_2);
        string line_book;
        while (getline(inputFile_book, line_book)) {
            if (!line_book.empty()) {
                reservations_book.push_back(line_book);
            }
        }
        inputFile_book.close();

        if (!reservations_book.empty()) {
            reservations_book.erase(reservations_book.begin());
        }

        for (size_t i = 0; i < reservations_book.size(); ++i) {
            stringstream line_ss(reservations_book[i]);
            string current_id;
            getline(line_ss, current_id, ',');
            reservations_book[i] = current_id + "," + get_timestamp();
        }

        ofstream outputFile_book(bookFilePath, ios::out);
        if (!outputFile_book.is_open()) {
            Logger::getInstance().log(CRITICAL, "UpdateReservation", "Could not write to book reservation file: " + bookFilePath);
            return;
        }

        outputFile_book << header_book_1 << "\n";
        outputFile_book << header_book_2 << "\n";
        for (const auto& reservationLine : reservations_book) {
            outputFile_book << reservationLine << "\n";
        }
        outputFile_book.close();
        Logger::getInstance().log(INFO, "UpdateReservation", "Updated book reservation file: " + bookFilePath);
    }

    {
        string userFilePath = userReservePath + UID + ".csv";
        string header_user_1, header_user_2;
        vector<string> reservations_user;

        ifstream inputFile_user(userFilePath, ios::in);
        if (!inputFile_user.is_open()) {
            Logger::getInstance().log(ERROR, "UpdateReservation", "Could not open user reservation file: " + userFilePath);
            return;
        }

        getline(inputFile_user, header_user_1);
        getline(inputFile_user, header_user_2);
        string line_user;
        while (getline(inputFile_user, line_user)) {
            if (!line_user.empty()) {
                reservations_user.push_back(line_user);
            }
        }
        inputFile_user.close();

        reservations_user.erase(remove_if(reservations_user.begin(), reservations_user.end(),
                                [&](const string& line) { return line.rfind(BID, 0) == 0; })
                                , reservations_user.end());

        for (size_t i = 0; i < reservations_user.size(); ++i) {
            stringstream line_ss(reservations_user[i]);
            string current_id;
            getline(line_ss, current_id, ',');
            reservations_user[i] = current_id + "," + get_timestamp();
        }

        ofstream outputFile_user(userFilePath, ios::out);
        if (!outputFile_user.is_open()) {
            Logger::getInstance().log(CRITICAL, "UpdateReservation", "Could not write to user reservation file: " + userFilePath);
            return;
        }

        outputFile_user << header_user_1 << "\n";
        outputFile_user << header_user_2 << "\n";
        for (const auto& reservationLine : reservations_user) {
            outputFile_user << reservationLine << "\n";
        }
        outputFile_user.close();
        Logger::getInstance().log(INFO, "UpdateReservation", "Updated user reservation file: " + userFilePath);
    }
}

///complete
BookStatus RegularUser::borrowBook(const string& UID, const string& BID) {
    QSettings settings("settings.ini", QSettings::IniFormat);

    auto borrow = [&](const string& uid, const string& bid) -> BookStatus {
        double fine = 0.0;
        this->moneyManagement(uid, FINE, fine);
        if (fine > 30) {
            Logger::getInstance().log(WARNING, "BookBorrow", "Borrow failed for user '" + uid + "': Outstanding fine of " + to_string(fine) + " exceeds limit.");
            return FINE;
        }
        string bookInfo = Book::getBookInfo(bid);
        if (bookInfo.empty()) { return FILE_ERROR; }

        string userFilePath = settings.value("Paths/BorrowDir").toString().toStdString() + uid + ".csv";
        string path = settings.value("Paths/LoanHistoryDir").toString().toStdString() + uid + ".csv";

        fstream userFile(userFilePath, ios::app);
        if (!userFile.is_open()) {
            Logger::getInstance().log(CRITICAL, "BookBorrow", "Failed to open user borrow file for writing: " + userFilePath);
            return FILE_ERROR;
        }
        userFile << get_timestamp() << "," << bookInfo << "\n";
        userFile.close();

        fstream userFile_loanHistory(path, ios::app);
        if (!userFile_loanHistory.is_open()) {
            Logger::getInstance().log(CRITICAL, "BookBorrow", "Failed to open loan history file for writing: " + path);

        } else {
            userFile_loanHistory << get_timestamp() << "," << bookInfo << "\n";
            userFile_loanHistory.close();
        }

        Book::change_return_Availiblity(2, bid, false);
        Book::increment_decrement_function(bid, BORROW, ADD);
        if (!this->reserve_queue.empty()) {
            this->updateReservationFileAfterBorrow(bid, uid);
        }

        Logger::getInstance().log(INFO, "BookBorrow", "User '" + uid + "' successfully borrowed book '" + bid + "'.");
        return SUCCESS;
    };

    string type = Book::findFileForBID(BID);
    if (type.find("AddReferenceBook.csv") != string::npos) {
        Logger::getInstance().log(WARNING, "BookBorrow", "Borrow failed for user '" + UID + "': Book '" + BID + "' is a non-borrowable Reference Book.");
        return IMPOSSIBLE;
    }

    int maxBorrows = settings.value("LibraryRules/MaxBorrowAmount").toInt();
    if (Book::getBorrowCountForUser(UID) >= maxBorrows) {
        Logger::getInstance().log(WARNING, "BookBorrow", "Borrow failed for user '" + UID + "': They have reached the maximum borrow limit of " + to_string(maxBorrows) + " books.");
        return BORROW_AMOUNT_EXCEEDED;
    }

    string userFilePath = settings.value("Paths/BorrowDir", "CSVs Files/Regular Users/Borrow/").toString().toStdString() + UID + ".csv";

    fstream inputFile(userFilePath, ios::in);
    if (inputFile.is_open()) {
        string line;
        getline(inputFile, line);
        getline(inputFile, line);

        while (getline(inputFile, line)) {
            stringstream ss(line);
            string timestamp, bookId;

            getline(ss, timestamp, ',');
            getline(ss, bookId, ',');

            if (cleanString(bookId) == cleanString(BID)) {
                inputFile.close();
                Logger::getInstance().log(WARNING, "BookBorrow", "Borrow failed for user '" + UID + "': Book '" + BID + "' is already in their inventory.");
                return INBORROW;
            }
        }
        inputFile.close();
    }

    if (!this->loadReservations(BID, UID)) {
        Logger::getInstance().log(ERROR, "BookBorrow", "Failed to load reservation data for book '" + BID + "'.");
        return FILE_ERROR;
    }

    BookStatus availability = Book::change_return_Availiblity(1, BID);

    if(!this->reserve_queue.empty()) {
        if(this->reserve_queue.front() == UID) {
            if(availability == AVAILABLE) {
                return borrow(UID,BID);
            } else {
                Logger::getInstance().log(WARNING, "BookBorrow", "Borrow failed for user '" + UID + "': Their reserved book '" + BID + "' is not yet available.");
                return RESERVED_NOT_YOUR_TURN;
            }

        } else {
            queue<string> temp_queue = this->reserve_queue;
            bool user_in_queue = false;
            while (!temp_queue.empty()) {
                if (temp_queue.front() == UID) {
                    user_in_queue = true;
                    break;
                }
                temp_queue.pop();
            }

            if (user_in_queue) {
                return RESERVED_NOT_YOUR_TURN;
            } else {
                int maxQueue = settings.value("LibraryRules/MaxReservationQueue", 10).toInt();
                if (Book::getReservationCount(BID) >= maxQueue) {
                    Logger::getInstance().log(WARNING, "BookBorrow", "Borrow failed: Book '" + BID + "' is unavailable and its reservation queue is full.");
                    return RESERVE_QUEUE_FULL;
                }
                return UNAVAILABLE;
            }
        }
    }
    if (availability != AVAILABLE) {
        Logger::getInstance().log(WARNING, "BookBorrow", "Borrow failed for user '" + UID + "': Book '" + BID + "' is currently unavailable.");
        return UNAVAILABLE;
    }
    return borrow(UID,BID);
}

//========================================================
// return and fines section
///complete
BookStatus RegularUser::returnBook(const string& UID, const string& BID, string& input) {

    QSettings settings("settings.ini", QSettings::IniFormat);
    string userFilePath = settings.value("Paths/BorrowDir").toString().toStdString() + UID + ".csv";
    string historyFilePath = settings.value("Paths/LoanHistoryDir").toString().toStdString() + UID + ".csv";

    vector<string> all_borrowed_books;
    string header1, header2, line;
    string timeStamp;

    fstream inputFile(userFilePath, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(ERROR, "BookReturn", "Could not open user borrow file: " + userFilePath);
        return FILE_ERROR;
    }

    getline(inputFile, header1);
    getline(inputFile, header2);
    while (getline(inputFile, line)) {
        if (!line.empty()) {
            all_borrowed_books.push_back(line);
        }
    }
    inputFile.close();

    vector<string> updated_borrow_list;
    bool bookWasFound = false;
    for (const auto& borrowed_line : all_borrowed_books) {
        stringstream ss(borrowed_line);
        string current_timestamp, current_bid;
        getline(ss, current_timestamp, ',');
        getline(ss, current_bid, ',');

        if (cleanString(current_bid) == cleanString(BID)) {
            bookWasFound = true;
            timeStamp = current_timestamp;
        } else {
            updated_borrow_list.push_back(borrowed_line);
        }
    }

    if (!bookWasFound) {
        Logger::getInstance().log(WARNING, "BookReturn", "Return failed: User '" + UID + "' has not borrowed book '" + BID + "'.");
        return NOT_BORROWED;
    }

    vector<string> history_lines;

    fstream inputFile_history(historyFilePath, ios::in);
    if (inputFile_history.is_open()) {
        string line_1;
        while (getline(inputFile_history, line_1)) {
            if (!line_1.empty()) {
                history_lines.push_back(line_1);
            }
        }
        inputFile_history.close();
    }

    for (auto& record : history_lines) {
        if (record.rfind(timeStamp, 0) == 0 && record.find("," + BID + ",") != std::string::npos) {
            record += "," + get_timestamp();
            break;
        }
    }

    fstream outputFile_loanHistory(historyFilePath, ios::out);
    if (outputFile_loanHistory.is_open()) {
        for (const auto& updated_line : history_lines) {
            outputFile_loanHistory << updated_line << "\n";
        }
        outputFile_loanHistory.close();
    }


    fstream outputFile(userFilePath, ios::out);
    if (!outputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookReturn", "Failed to write to user borrow file: " + userFilePath);
        return FILE_ERROR;
    }
    outputFile << header1 << "\n";
    outputFile << header2 << "\n";
    for (const auto& updated_line : updated_borrow_list) {
        outputFile << updated_line << "\n";
    }
    outputFile.close();

    double fineAmount = Book::fineCalculator(BID, timeStamp);
    input = doubleFormat(to_string(fineAmount));
    if (fineAmount > 0) {
        Librarian::add_subtract_fine(UID, ADD, fineAmount);
    }

    Book::change_return_Availiblity(2, BID, true);
    Logger::getInstance().log(INFO, "BookReturn", "User '" + UID + "' successfully returned book '" + BID + "'. Fine assessed: " + input);

    return SUCCESS;
}

///complete
BookStatus RegularUser::moneyManagement(const string& UID, const BookStatus& type, double& returnValue, const BookStatus& choice, const double& amount) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string path = settings.value("Paths/UserFile", "CSVs Files/General/RegularUsers.csv").toString().toStdString();
    vector<string> lines;
    string line;
    bool userFound = false;

    fstream inputFile(path, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "UserDB", "Failed to open Regular User file at path: " + path);
        return FILE_ERROR;
    }
    while (getline(inputFile, line)) {
        lines.push_back(line);
    }
    inputFile.close();

    for (size_t i = 2; i < lines.size(); ++i) {
        stringstream ss(lines[i]);
        string currentId, firstName, lastName, username, password, balanceStr, fineStr;
        getline(ss, currentId, ',');

        if (cleanString(currentId) != UID) {
            continue;
        }

        userFound = true;
        getline(ss, firstName, ',');
        getline(ss, lastName, ',');
        getline(ss, username, ',');
        getline(ss, password, ',');
        getline(ss, balanceStr, ',');
        getline(ss, fineStr, ',');

        double currentBalance = 0.0, currentFine = 0.0;
        try {
            currentBalance = stod(cleanString(balanceStr));
            currentFine = stod(cleanString(fineStr));
        } catch (const exception& e) {
            Logger::getInstance().log(ERROR, "UserDB", "Failed to parse financial data for user " + UID + ". Error: " + e.what());
            return FILE_ERROR;
        }

        switch (choice) {
            case ADD:
                if (type == BALANCE) {
                    Logger::getInstance().log(INFO, "Transaction", "Adding " + to_string(amount) + " to balance for user: " + UID);
                    currentBalance += amount;
                } else if (type == FINE) {
                    Logger::getInstance().log(INFO, "Transaction", "Adding " + to_string(amount) + " to fine for user: " + UID);
                    currentFine += amount;
                }
                break;
            case SUBTRACT:
                if (type == BALANCE) {
                    Logger::getInstance().log(INFO, "Transaction", "Subtracting " + to_string(amount) + " from balance for user: " + UID);
                    currentBalance -= amount;
                } else if (type == FINE) {
                    Logger::getInstance().log(INFO, "Transaction", "Subtracting " + to_string(amount) + " from fine for user: " + UID);
                    currentFine -= amount;
                }
                break;
            case RETURN:
                if (type == BALANCE) {
                    returnValue = currentBalance;
                } else if (type == FINE) {
                    returnValue = currentFine;
                }
                return SUCCESS;
            default:
                return FILE_ERROR;
        }

        if (currentBalance < 0) currentBalance = 0;
        if (currentFine < 0) currentFine = 0;

        stringstream updatedLine;
        updatedLine << currentId << "," << firstName << "," << lastName << ","
                    << username << "," << password << "," << to_string(currentBalance) << ","
                    << to_string(currentFine);
        lines[i] = updatedLine.str();
        break;
    }

    if (!userFound) {
        Logger::getInstance().log(WARNING, "UserDB", "Attempted a financial transaction for a non-existent user: " + UID);
        return NOT_FOUND;
    }

    ofstream outputFile(path, ios::out | ios::trunc);
    if (!outputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "UserDB", "Failed to open Regular User file for writing. Path: " + path);
        return FILE_ERROR;
    }
    for (const auto& l : lines) {
        outputFile << l << endl;
    }
    outputFile.close();

    return SUCCESS;
}

///complete
void RegularUser::showUserFines(QTableWidget *table) {

    QSettings settings("settings.ini", QSettings::IniFormat);
    string path = settings.value("Paths/UserFile", "CSVs Files/General/RegularUsers.csv").toString().toStdString();

    Logger::getInstance().log(INFO, "UserFineReport", "Generating a report of all user fines.");

    vector<UserFineData> users;
    fstream inputFile(path, ios::in);

    if (!inputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "UserFineReport", "Could not open user data file: " + path);
        return;
    }

    string line;
    getline(inputFile, line);
    getline(inputFile, line);

    while (getline(inputFile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        UserFineData userData;
        string password;

        getline(ss, userData.id, ',');
        getline(ss, userData.name, ',');
        getline(ss, userData.lastName, ',');
        getline(ss, userData.userName, ',');
        getline(ss, password, ',');
        getline(ss, userData.balanceStr, ',');
        getline(ss, userData.fineStr, ',');

        try {
            userData.numeric_fine = stod(cleanString(userData.fineStr));
        } catch (const exception& e) {
            Logger::getInstance().log(ERROR, "UserFineReport", "Failed to parse fine for user ID " + userData.id + ". Error: " + e.what());
            userData.numeric_fine = 0.0;
        }

        users.push_back(userData);
    }
    inputFile.close();

    sort(users.begin(), users.end(), [](const UserFineData& a, const UserFineData& b) {
        return a.numeric_fine > b.numeric_fine;
    });

    table->setRowCount(0);
    for (const auto& userData : users) {

        int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(userData.id)));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(userData.name)));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(userData.lastName)));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(userData.userName)));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(doubleFormat(userData.fineStr))) + " $"));
        table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(doubleFormat(userData.balanceStr))) + " $"));
    }
    Logger::getInstance().log(DEBUG, "UserFineReport", "Successfully displayed " + to_string(users.size()) + " users in the fines report.");
}

///complete
bool RegularUser::cancelReservation(const string& BID, const string& UID) {
    QSettings settings("settings.ini", QSettings::IniFormat);

    string bookReservePath = settings.value("Paths/BookIDs").toString().toStdString();
    string userReservePath = settings.value("Paths/ReserveDir").toString().toStdString();

    string bookFilePath = bookReservePath + BID + ".csv";
    string userFilePath = userReservePath + UID + ".csv";

    Logger::getInstance().log(INFO, "CancelReservation", "User '" + UID + "' is attempting to cancel reservation for book '" + BID + "'.");

    bool bookFileUpdated = removeReservationFromFile(bookFilePath, UID);
    bool userFileUpdated = removeReservationFromFile(userFilePath, BID);

    if (bookFileUpdated && userFileUpdated) {
        Logger::getInstance().log(INFO, "CancelReservation", "Successfully canceled reservation for user '" + UID + "' and book '" + BID + "'.");
        return true;
    } else {
        Logger::getInstance().log(ERROR, "CancelReservation", "Failed to cancel reservation. Book file status: " + std::string(bookFileUpdated ? "OK" : "Failed") + ", User file status: " + std::string(userFileUpdated ? "OK" : "Failed"));
        return false;
    }
}

///complete
bool RegularUser::removeReservationFromFile(const string& filePath, const string& idToRemove) {
    vector<string> lines;
    string header1, header2, line;

    ifstream inputFile(filePath);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(ERROR, "CancelReservation", "Helper failed: Could not open file for reading: " + filePath);
        return false;
    }
    getline(inputFile, header1);
    getline(inputFile, header2);
    while (getline(inputFile, line)) {
        if (!line.empty()) {
            lines.push_back(line);
        }
    }
    inputFile.close();

    size_t firstSize = lines.size();
    lines.erase(remove_if(lines.begin(), lines.end(), [&](const string& current_line) {
                                                        return current_line.rfind(idToRemove, 0) == 0;
                                                }), lines.end());

    if (lines.size() == firstSize) {
        Logger::getInstance().log(WARNING, "CancelReservation", "Could not find reservation for '" + idToRemove + "' in file: " + filePath);
        return false;
    }

    ofstream outputFile(filePath);
    if (!outputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "CancelReservation", "Helper failed: Could not open file for writing: " + filePath);
        return false;
    }
    outputFile << header1 << "\n";
    outputFile << header2 << "\n";
    for (const auto& l : lines) {
        outputFile << l << "\n";
    }
    outputFile.close();

    return true;
}

/*====================================================================================================================*/
// Librarian
void Librarian::setRole(const string &input) { this->role = input; }

///complete
bool Librarian::addUser(const string& p_name, const string& p_lastName, const string& p_userName, const string& p_password, const string& p_role) {
    setUserID("LI");
    setFirstName(p_name);
    setLastName(p_lastName);
    setUserName(p_userName);
    setPassword(p_password);
    setRole(p_role);

    Logger::getInstance().log(INFO, "AccountCreation", "Adding new librarian '" + username + "' with generated ID: " + id);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string librarianFilePath = settings.value("Paths/LibrarianFile", "CSVs Files/General/Librarians.csv").toString().toStdString();

    fstream inputFile_main(librarianFilePath, ios::in);
    bool empty_main = (inputFile_main.peek() == ifstream::traits_type::eof());
    inputFile_main.close();

    fstream outputFileAdd_main(librarianFilePath, ios::app);
    if (outputFileAdd_main.is_open()) {
        if (empty_main) {
            outputFileAdd_main << "User_ID,FirstName,LastName,UserName,Password,Role\n";
            outputFileAdd_main << string(64, '-') << '\n';
        }
        outputFileAdd_main << id << ","
                           << firstName << ","
                           << lastName << ","
                           << username << ","
                           << password << ","
                           << role << "\n";

        outputFileAdd_main.close();
        Logger::getInstance().log(INFO, "AccountCreation", "Successfully created librarian account for '" + username + "' (ID: " + id + ")");
        return true;
    } else {
        Logger::getInstance().log(CRITICAL, "AccountCreation", "Failed to open librarian data file for writing. Path: " + librarianFilePath);
        return false;
    }
}

///complete
bool Librarian::dosePasswordMatch(const string &usernameInput, const string &passwordInput) {
    bool check = false;
    QSettings settings("settings.ini", QSettings::IniFormat);
    string librarianPath = settings.value("Paths/LibrarianFile", "CSVs Files/General/Librarians.csv").toString().toStdString();

    fstream inputFile_L(librarianPath, ios::in);
    if (inputFile_L.is_open()) {
        bool isFirstLine = true;
        string line, id, first_name, last_name, user_name, pass_word;
        while (getline(inputFile_L, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            stringstream ss(line);
            getline(ss, id, ',');
            getline(ss, first_name, ',');
            getline(ss, last_name, ',');
            getline(ss, user_name, ',');
            getline(ss, pass_word, ',');

            if (cleanString(user_name) == cleanString(usernameInput)) {
                if(cleanString(pass_word) == cleanString(passwordInput)) {
                    check = true;
                }
                break;
            }
        }
        inputFile_L.close();
    } else {
        Logger::getInstance().log(CRITICAL, "UserDB", "Failed to open Librarian file at path: " + librarianPath);
        return false;
    }
    return check;
}

///complete
void Librarian::searchUser(const General& input_choice, const string& input, QTableWidget *tableWidget) {
    Logger::getInstance().log(INFO, "UserSearch", "Librarian searched for users. Choice: " + to_string(input_choice) + ", Input: '" + input + "'");
    tableWidget->setRowCount(0);
    tableWidget->setColumnCount(8);
    QStringList headers;
    headers << "User Type" << "ID" << "Name" << "Last Name" << "UserName" << "Password" << "Balance" << "Fines";
    tableWidget->setHorizontalHeaderLabels(headers);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> userFiles = {
        settings.value("Paths/UserFile").toString().toStdString(),
        settings.value("Paths/LibrarianFile").toString().toStdString()
    };

    int foundCount = 0;
    for (const auto& filePath : userFiles) {
        fstream inputFile(filePath, ios::in);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(CRITICAL, "UserSearch", "Failed to open user data file: " + filePath);
            continue;
        }

        string line;
        getline(inputFile, line);
        getline(inputFile, line);
        while (getline(inputFile, line)) {
            stringstream ss(line);
            string id, name, lastName, userName, password, balance, fine;

            bool isRegularUser = (filePath.find("RegularUsers") != string::npos);

            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');
            if (isRegularUser) {
                getline(ss, balance, ',');
                getline(ss, fine, ',');
            }

            bool match = false;
            if (input_choice == BY_ID && cleanString(input) == cleanString(id)) {
                match = true;
            } else if (input_choice == BY_NAME && containsCaseInsensitive(name, input)) {
                match = true;
            }

            if (match) {
                foundCount++;
                int row = tableWidget->rowCount();
                tableWidget->insertRow(row);

                tableWidget->setItem(row, 0, new QTableWidgetItem(isRegularUser ? "Regular User" : "Librarian"));
                tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(name))));
                tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(lastName))));
                tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(userName))));
                tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(password))));

                if (isRegularUser) {
                    tableWidget->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(doubleFormat(balance) + " $")));
                    tableWidget->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(doubleFormat(fine) + " $")));
                } else {
                    tableWidget->setItem(row, 6, new QTableWidgetItem("N/A"));
                    tableWidget->setItem(row, 7, new QTableWidgetItem("N/A"));
                }
            }
        }
        inputFile.close();
    }
    Logger::getInstance().log(DEBUG, "UserSearch", "User search found " + to_string(foundCount) + " results.");
}

///complete
void Librarian::searchUserFine(const string& input, QTableWidget *tableWidget) {
    Logger::getInstance().log(INFO, "UserSearch", "Librarian searched for users with name containing: '" + input + "'");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string userFilePath = settings.value("Paths/UserFile", "CSVs Files/General/RegularUsers.csv").toString().toStdString();

    tableWidget->setColumnCount(6);
    QStringList headers;
    headers << "ID" << "Name" << "Last Name" << "User Name" << "Balance" << "Fines";
    tableWidget->setHorizontalHeaderLabels(headers);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    tableWidget->setRowCount(0);

    fstream inputFile_RU(userFilePath, ios::in);
    if (!inputFile_RU.is_open()) {
        Logger::getInstance().log(CRITICAL, "UserSearch", "Failed to open user data file: " + userFilePath);
        return;
    }
    int foundCount = 0;
    string line;
    getline(inputFile_RU, line);
    getline(inputFile_RU, line);

    while (getline(inputFile_RU, line)) {
        stringstream ss(line);
        string id, name, lastName, userName, password, balance, fine;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, lastName, ',');
        getline(ss, userName, ',');
        getline(ss, password, ',');
        getline(ss, balance, ',');
        getline(ss, fine, ',');

        if (containsCaseInsensitive(name, input)) {
            foundCount++;
            int row = tableWidget->rowCount();
            tableWidget->insertRow(row);
            tableWidget->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(" " + cleanString(id))));
            tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(" " + cleanString(name))));
            tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(" " + cleanString(lastName))));
            tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(" " + cleanString(userName))));
            tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(" " + cleanString((doubleFormat(balance) + " $")))));
            tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(" " + cleanString((doubleFormat(fine)  + " $")))));
        }
    }
    inputFile_RU.close();

    Logger::getInstance().log(DEBUG, "UserSearch", "Search found " + to_string(foundCount) + " results.");
}

///complete
void Librarian::listAllUsers(QTableWidget *tableWidget) {
    Logger::getInstance().log(INFO, "UserReport", "Librarian generated a list of all users.");

    tableWidget->setRowCount(0);
    tableWidget->setColumnCount(8);
    QStringList headers;
    headers << "User Type" << "ID" << "Name" << "Last Name" << "UserName" << "Password" << "Balance" << "Fines";
    tableWidget->setHorizontalHeaderLabels(headers);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> userFiles = {
        settings.value("Paths/UserFile", "CSVs Files/General/RegularUsers.csv").toString().toStdString(),
        settings.value("Paths/LibrarianFile", "CSVs Files/General/Librarians.csv").toString().toStdString()
    };

    int userCount = 0;

    for (const auto& filePath : userFiles) {
        fstream inputFile(filePath, ios::in);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(CRITICAL, "UserReport", "Failed to open user data file: " + filePath);
            continue;
        }

        string line;
        getline(inputFile, line);
        getline(inputFile, line);
        while (getline(inputFile, line)) {
            userCount++;
            stringstream ss(line);
            string id, name, lastName, userName, password, balance, fine;

            bool isRegularUser = (filePath.find("RegularUsers") != string::npos);

            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');
            if (isRegularUser) {
                getline(ss, balance, ',');
                getline(ss, fine, ',');
            }

            int row = tableWidget->rowCount();
            tableWidget->insertRow(row);

            tableWidget->setItem(row, 0, new QTableWidgetItem(isRegularUser ? "Regular User" : "Librarian"));
            tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
            tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(name))));
            tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(lastName))));
            tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(userName))));
            tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(password))));

            if (isRegularUser) {
                tableWidget->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(doubleFormat(balance) + " $")));
                tableWidget->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(doubleFormat(fine) + " $")));
            } else {
                tableWidget->setItem(row, 6, new QTableWidgetItem("N/A"));
                tableWidget->setItem(row, 7, new QTableWidgetItem("N/A"));
            }
        }
        inputFile.close();
    }

    Logger::getInstance().log(DEBUG, "UserReport", "Displayed " + to_string(userCount) + " total users.");
}

///complete
int Librarian::deleteUserSearch(const string& UID, QLabel *P_ID, QLabel *P_Name, QLabel *P_LastName, QLabel *P_UserName, QLabel *P_Password, QLabel *P_Balance, QLabel *P_Fine) {

    Logger::getInstance().log(INFO, "UserSearch", "Searching for user with ID: " + UID + " for Deleting.");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string regularUserPath = settings.value("Paths/UserFile", "CSVs Files/General/RegularUsers.csv").toString().toStdString();
    string librarianPath = settings.value("Paths/LibrarianFile", "CSVs Files/General/Librarians.csv").toString().toStdString();

    fstream inputFile_RU(regularUserPath, ios::in);
    if (inputFile_RU.is_open()) {
        string line;
        getline(inputFile_RU, line);
        getline(inputFile_RU, line);
        while (getline(inputFile_RU, line)) {

            stringstream ss(line);
            string id, name, lastName, userName, password, balance, fine;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');
            getline(ss, balance, ',');
            getline(ss, fine, ',');

            if (cleanString(UID) == cleanString(id)) {
                P_ID->setText(QString::fromStdString(cleanString(id)));
                P_Name->setText(QString::fromStdString(cleanString(name)));
                P_LastName->setText(QString::fromStdString(cleanString(lastName)));
                P_UserName->setText(QString::fromStdString(cleanString(userName)));
                P_Password->setText(QString::fromStdString(cleanString(password)));
                P_Balance->setText(QString::fromStdString(cleanString((doubleFormat(balance) + " $"))));
                P_Fine->setText(QString::fromStdString(cleanString((doubleFormat(fine) + " $"))));
                inputFile_RU.close();
                return 1;
            }
        }
        inputFile_RU.close();
    } else {
        Logger::getInstance().log(CRITICAL, "UserSearch", "Failed to open user data file: " + regularUserPath);
    }

    fstream inputFile_LU(librarianPath, ios::in);
    if (inputFile_LU.is_open()) {
        string line;
        getline(inputFile_LU, line);
        getline(inputFile_LU, line);
        while (getline(inputFile_LU, line)) {

            stringstream ss(line);
            string id, name, lastName, userName, password, balance, fine;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');
            balance = "N/A";
            fine = "N/A";

            if (cleanString(UID) == cleanString(id)) {
                P_ID->setText(QString::fromStdString(cleanString(id)));
                P_Name->setText(QString::fromStdString(cleanString(name)));
                P_LastName->setText(QString::fromStdString(cleanString(lastName)));
                P_UserName->setText(QString::fromStdString(cleanString(userName)));
                P_Password->setText(QString::fromStdString(cleanString(password)));
                P_Balance->setText(QString::fromStdString(cleanString(balance)));
                P_Fine->setText(QString::fromStdString(cleanString(fine)));
                inputFile_LU.close();
                return 2;
            }
        }
        inputFile_LU.close();
    } else {
        Logger::getInstance().log(CRITICAL, "UserSearch", "Failed to open librarian data file: " + librarianPath);
    }
    Logger::getInstance().log(WARNING, "UserSearch", "User with ID '" + UID + "' was not found in any file.");
    return 3;
}

///complete
bool Librarian::deleteUser(string& userID, const General& choice) {
    Logger::getInstance().log(INFO, "UserDelete", "Attempting to delete user ID: " + userID);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string mainFilePath;
    if (choice == R_USER) {
        mainFilePath = settings.value("Paths/UserFile").toString().toStdString();
    } else if (choice == L_USER) {
        mainFilePath = settings.value("Paths/LibrarianFile").toString().toStdString();
    } else {
        Logger::getInstance().log(ERROR, "UserDelete", "Invalid user type choice provided.");
        return false;
    }

    if (choice == R_USER) {
        string borrowPath = settings.value("Paths/BorrowDir").toString().toStdString() + userID + ".csv";
        fstream borrowFile(borrowPath, ios::in);
        if (borrowFile.is_open()) {

            string borrow_line;
            getline(borrowFile, borrow_line);
            getline(borrowFile, borrow_line);

            while (getline(borrowFile, borrow_line)) {
                if(borrow_line.empty()) continue;
                stringstream ss(borrow_line);
                string borrow_timestamp, borrowed_book_id;

                getline(ss, borrow_timestamp, ',');
                getline(ss, borrowed_book_id, ',');

                Book::change_return_Availiblity(2, borrowed_book_id, true);
                Logger::getInstance().log(INFO, "BookStatus", "Book " + borrowed_book_id + " returned to stock due to user deletion.");
            }
            borrowFile.close();
        }
        RegularUser::removeUserFromReservationQueues(userID);
    }

    vector<string> lines;
    string line;
    fstream inputFile(mainFilePath, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "UserDelete", "Could not open main user file for deletion: " + mainFilePath);
        return false;
    }
    while (getline(inputFile, line)) {
        lines.push_back(line);
    }
    inputFile.close();

    vector<string> updatedLines;
    bool userFound = false;
    for (const auto& current_line : lines) {
        stringstream ss(current_line);
        string currentId;
        getline(ss, currentId, ',');

        if (cleanString(userID) == cleanString(currentId)) {
            userFound = true;
            continue;
        }
        updatedLines.push_back(current_line);
    }

    if (userFound) {
        ofstream outputFile(mainFilePath, ios::out | ios::trunc);
        if (!outputFile.is_open()) {
            Logger::getInstance().log(CRITICAL, "UserDelete", "Could not open main user file for writing: " + mainFilePath);
            return false;
        }
        for (const auto& l : updatedLines) {
            outputFile << l << endl;
        }
        outputFile.close();

        if (choice == R_USER) {
            string borrowPath = settings.value("Paths/BorrowDir").toString().toStdString() + userID + ".csv";
            string reservePath = settings.value("Paths/ReserveDir").toString().toStdString() + userID + ".csv";
            string historyPath = settings.value("Paths/LoanHistoryDir").toString().toStdString() + userID + ".csv";

            if (fs::remove(borrowPath)) Logger::getInstance().log(DEBUG, "UserDelete", "Deleted borrow file: " + borrowPath);
            if (fs::remove(reservePath)) Logger::getInstance().log(DEBUG, "UserDelete", "Deleted reserve file: " + reservePath);
            if (fs::remove(historyPath)) Logger::getInstance().log(DEBUG, "UserDelete", "Deleted history file: " + historyPath);
        }

        Logger::getInstance().log(INFO, "UserDelete", "Successfully deleted user ID: " + userID);
        return true;
    }

    Logger::getInstance().log(WARNING, "UserDelete", "Could not delete user ID: " + userID + ". User not found.");
    return false;
}

///complete
void RegularUser::removeUserFromReservationQueues(const string& UID) {
    Logger::getInstance().log(INFO, "UserDelete", "Starting removal of user " + UID + " from all reservation queues.");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string reserveDirPath = settings.value("Paths/ReserveDir").toString().toStdString();
    string userReserveFile = reserveDirPath + UID + ".csv";

    vector<string> reservedBookIDs;
    fstream inputFile(userReserveFile, ios::in);
    if (inputFile.is_open()) {
        string line;
        getline(inputFile, line);
        getline(inputFile, line);

        while (getline(inputFile, line)) {
            if (line.empty()) continue;
            reservedBookIDs.push_back(line.substr(0, line.find(',')));
        }
        inputFile.close();
    } else {
        Logger::getInstance().log(WARNING, "UserDelete", "User " + UID + " had no reservation file to process.");
        return;
    }

    if (reservedBookIDs.empty()) {
        Logger::getInstance().log(DEBUG, "UserDelete", "User " + UID + " had no active reservations.");
        return;
    }

    string bookQueuePath = settings.value("Paths/BookIDs").toString().toStdString();

    for (const auto& bookID : reservedBookIDs) {
        string bookQueueFile = bookQueuePath + bookID + ".csv";
        vector<string> lines;
        string line;

        fstream bookInput(bookQueueFile, ios::in);
        if (!bookInput.is_open()) {
            Logger::getInstance().log(WARNING, "UserDelete", "Could not open reservation queue file for book: " + bookID);
            continue;
        }
        while (getline(bookInput, line)) {
            lines.push_back(line);
        }
        bookInput.close();

        ofstream bookOutput(bookQueueFile, ios::out | ios::trunc);
        if (!bookOutput.is_open()) {
            Logger::getInstance().log(ERROR, "UserDelete", "Could not open reservation queue file for writing: " + bookID);
            continue;
        }
        for (const auto& current_line : lines) {
            if (current_line.rfind(UID, 0) != 0) {
                bookOutput << current_line << "\n";
            }
        }
        bookOutput.close();
        Logger::getInstance().log(DEBUG, "UserDelete", "Removed user " + UID + " from reservation queue for book " + bookID);
    }
}

///complete
bool Librarian::search_edit_user(const string& UID, QLabel *P_ID, QLineEdit *P_Name, QLineEdit *P_LastName, QLineEdit *P_UserName, QLineEdit *P_Password, QLineEdit *P_Balance, QLineEdit *P_Fine, QLabel *P_UserType) {
    Logger::getInstance().log(INFO, "UserEdit", "Searching for user with ID: " + UID + " to edit.");

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> userFiles = {
        settings.value("Paths/UserFile", "CSVs Files/General/RegularUsers.csv").toString().toStdString(),
        settings.value("Paths/LibrarianFile", "CSVs Files/General/Librarians.csv").toString().toStdString()
    };

    for (const auto& filePath : userFiles) {
        fstream inputFile(filePath, ios::in);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(CRITICAL, "UserEdit", "Failed to open user data file: " + filePath);
            continue;
        }

        string line;
        getline(inputFile, line);
        getline(inputFile, line);

        while (getline(inputFile, line)) {
            stringstream ss(line);
            string id, name, lastName, userName, password, balance, fine;

            getline(ss, id, ',');
            if (cleanString(UID) != cleanString(id)) {
                continue;
            }

            bool isRegularUser = (filePath.find("RegularUsers") != string::npos);

            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');

            P_ID->setText(QString::fromStdString(cleanString(id)));
            P_Name->setText(QString::fromStdString(cleanString(name)));
            P_LastName->setText(QString::fromStdString(cleanString(lastName)));
            P_UserName->setText(QString::fromStdString(cleanString(userName)));
            P_Password->setText(QString::fromStdString(cleanString(password)));

            if (isRegularUser) {
                getline(ss, balance, ',');
                getline(ss, fine, ',');
                P_UserType->setText("Regular User");
                P_Balance->setText(QString::fromStdString(doubleFormat(cleanString(balance))));
                P_Fine->setText(QString::fromStdString(doubleFormat(cleanString(fine))));
                P_Balance->setReadOnly(false);
                P_Fine->setReadOnly(false);
            } else {
                P_UserType->setText("Librarian");
                P_Balance->setText("N/A");
                P_Fine->setText("N/A");
                P_Balance->setReadOnly(true);
                P_Fine->setReadOnly(true);
            }

            inputFile.close();
            Logger::getInstance().log(DEBUG, "UserEdit", "Found user " + UID + ". Populating UI for edit.");
            return true;
        }
        inputFile.close();
    }

    Logger::getInstance().log(WARNING, "UserEdit", "User with ID '" + UID + "' was not found in any file.");
    return false;
}

///complete
bool Librarian::editUser(string& p_uid, const General& input, const string& p_name, const string& p_lastName, const string& p_userName, const string& p_password, const string& p_balance, const string& p_fine, const UserLevel& p_role) {

    Logger::getInstance().log(INFO, "UserEdit", "Attempting to save edits for user ID: " + p_uid);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath;

    if (input == R_USER) {
        filePath = settings.value("Paths/UserFile").toString().toStdString();
    } else if (input == L_USER) {
        filePath = settings.value("Paths/LibrarianFile").toString().toStdString();
    } else {
        Logger::getInstance().log(ERROR, "UserEdit", "Invalid user type provided for edit operation.");
        return false;
    }

    vector<string> lines;
    string line;
    bool userFound = false;

    fstream inputFile(filePath, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "UserEdit", "Could not open user file for editing: " + filePath);
        return false;
    }
    while (getline(inputFile, line)) {
        lines.push_back(line);
    }
    inputFile.close();

    for (size_t i = 0; i < lines.size(); ++i) {
        stringstream ss(lines[i]);
        string currentId;
        getline(ss, currentId, ',');

        if (cleanString(currentId) == cleanString(p_uid)) {
            userFound = true;

            stringstream updatedLine;
            if (input == R_USER) {
                updatedLine << p_uid << "," << p_name << "," << p_lastName << "," << p_userName << ","
                            << p_password << "," << p_balance << "," << p_fine;
            } else {
                updatedLine << p_uid << "," << p_name << "," << p_lastName << "," << p_userName << "," << p_password << "," << levelToString(p_role);
            }

            lines[i] = updatedLine.str();
            break;
        }
    }

    if (!userFound) {
        Logger::getInstance().log(ERROR, "UserEdit", "Could not save changes. User ID " + p_uid + " not found in file.");
        return false;
    }

    ofstream outputFile(filePath, ios::out | ios::trunc);
    if (!outputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "UserEdit", "Could not open user file for writing changes.");
        return false;
    }
    for (const auto& l : lines) {
        outputFile << l << endl;
    }
    outputFile.close();

    Logger::getInstance().log(INFO, "UserEdit", "Successfully saved changes for user " + p_uid);
    return true;
}

///complete
bool Librarian::add_subtract_fine(const string& userID, const BookStatus& choice, const double& amount) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string path = settings.value("Paths/UserFile").toString().toStdString();

    vector<string> lines;
    string line;
    bool userFound = false;

    fstream inputFile(path, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(ERROR, "FineManagement", "Failed to open user data file for reading: " + path);
        return false;
    }

    while (getline(inputFile, line)) {
        lines.push_back(line);
    }
    inputFile.close();

    for (int i = 0; i < lines.size(); ++i) {
        stringstream ss(lines[i]);
        string uid;
        getline(ss, uid, ',');

        if (cleanString(uid) == cleanString(userID)) {
            userFound = true;
            string firstName, lastName, username, password, balance, fine;
            double currentFine;

            getline(ss, firstName, ',');
            getline(ss, lastName, ',');
            getline(ss, username, ',');
            getline(ss, password, ',');
            getline(ss, balance, ',');
            getline(ss, fine);

            try {
                currentFine = stod(cleanString(fine));
            } catch (const std::invalid_argument& e) {
                Logger::getInstance().log(CRITICAL, "FineManagement", "Could not convert fine '" + fine + "' to a number for user '" + userID + "'.");
                return false;
            }

            if (choice == ADD) {
                currentFine += amount;
            } else if (choice == SUBTRACT) {
                currentFine -= amount;
                if (currentFine < 0) {
                    currentFine = 0.0;
                }
            }

            stringstream updated_line_ss;
            updated_line_ss << uid << "," << firstName << "," << lastName << "," << username << ","
                            << password << "," << balance << "," << to_string(currentFine);

            lines[i] = updated_line_ss.str();
            Logger::getInstance().log(INFO, "FineManagement", "Updated fine for user '" + userID + "'. New fine: " + std::to_string(currentFine));
            break;
        }
    }


    if (!userFound) {
        Logger::getInstance().log(WARNING, "FineManagement", "User with ID '" + userID + "' not found in " + path);
        return false;
    }

    ofstream outputFile(path, ios::out | ios::trunc);
    if (!outputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "FineManagement", "Failed to open user data file for writing: " + path);
        return false;
    }

    for (const auto& l : lines) {
        outputFile << l << "\n";
    }
    outputFile.close();

    return true;
}

///complete
UserLevel Librarian::set_get_level(const string& uid, const General& type, UserLevel newLevel) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/LibrarianFile").toString().toStdString();

    vector<string> lines;
    string line;
    ifstream inputFile(filePath);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "UserDB", "Could not open librarian file at " + filePath);
        return LEVEL_NOT_FOUND;
    }
    while (getline(inputFile, line)) {
        lines.push_back(line);
    }
    inputFile.close();

    for (size_t i = 2; i < lines.size(); ++i) {
        stringstream ss(lines[i]);
        vector<string> parts;
        string part;

        while (getline(ss, part, ',')) {
            parts.push_back(part);
        }

        if (parts.size() > 0 && cleanString(parts[0]) == uid) {

            if (type == GET) {
                if (parts.size() > 5) {
                    string role = cleanString(parts[5]);
                    cout << "sending: " <<role << endl;

                    if (role == "HeadLibrarian") return HEAD_LIBRARIAN;
                    if (role == "Technician")     return TECHNICIAN;
                    if (role == "Manager")        return MANAGER;
                    if (role == "Assistant")      return ASSISTANT;
                    if (role == "Accountant")     return ACCOUNTANT;
                }
                return LEVEL_NOT_FOUND;
            }

            else if (type == SET) {
                if (parts.size() > 5) {
                    string newRoleStr = levelToString(newLevel);
                    cout << "getting: " << newRoleStr << endl;
                    parts[5] = newRoleStr;

                    stringstream updatedLine;
                    for (size_t j = 0; j < parts.size(); ++j) {
                        updatedLine << parts[j] << (j == parts.size() - 1 ? "" : ",");
                    }
                    lines[i] = updatedLine.str();

                    ofstream outputFile(filePath);
                    if (!outputFile.is_open()) {
                        Logger::getInstance().log(CRITICAL, "UserDB", "SET level failed: Could not open for writing.");
                        return LEVEL_NOT_FOUND;
                    }
                    for (const auto& l : lines) {
                        outputFile << l << "\n";
                    }
                    outputFile.close();

                    Logger::getInstance().log(INFO, "UserManagement", "User '" + uid + "' role changed to " + newRoleStr);

                    return DONE;
                }
            }
        }
    }

    Logger::getInstance().log(WARNING, "UserManagement", "Action failed: User '" + uid + "' not found.");
    return LEVEL_NOT_FOUND;
}

///complete
string Librarian::getUserID(const string &user_Name) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/LibrarianFile").toString().toStdString();

    Logger::getInstance().log(INFO, "UserIDLookup", "Attempting to find User ID for username: '" + user_Name + "'.");

    fstream inputFile_L(filePath, ios::in);
    if (!inputFile_L.is_open()) {
        Logger::getInstance().log(ERROR, "UserIDLookup", "Failed to open librarian data file: " + filePath);
        return "";
    }

    string line;
    getline(inputFile_L, line);

    while (getline(inputFile_L, line)) {
        stringstream ss(line);
        string current_id, first_name, last_name, current_user_name;

        getline(ss, current_id, ',');
        getline(ss, first_name, ',');
        getline(ss, last_name, ',');
        getline(ss, current_user_name, ',');

        if (cleanString(current_user_name) == cleanString(user_Name)) {
            inputFile_L.close();
            string foundId = cleanString(current_id);
            Logger::getInstance().log(INFO, "UserIDLookup", "Found match. Username: '" + user_Name + "' corresponds to ID: '" + foundId + "'.");
            return foundId;
        }
    }
    inputFile_L.close();

    Logger::getInstance().log(WARNING, "UserIDLookup", "Username '" + user_Name + "' was not found in the system.");
    return "";
}

/*====================================================================================================================*/
