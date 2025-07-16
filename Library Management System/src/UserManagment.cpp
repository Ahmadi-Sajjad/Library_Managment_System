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

string getUserPathFile(const string &uid) {
    string userFilePath;
    if (uid.rfind("UI", 0) == 0) {
        userFilePath = "CSVs Files/Regular Users/Borrow/" + uid + ".csv";
    } else if (uid.rfind("LI", 0) == 0) {
        userFilePath = "CSVs Files/Librarians/Borrow/" + uid + ".csv";
    }
    return userFilePath;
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

string RegularUser::getUserID(const string& user_Name) {
    fstream inputFile_RU("CSVs Files/General/RegularUsers.csv", ios::in);
    if (inputFile_RU.is_open()) {
        string line;
        getline(inputFile_RU, line);

        while (getline(inputFile_RU, line)) {
            stringstream ss(line);
            string current_id, first_name, last_name, current_user_name, pass_word;

            getline(ss, current_id, ',');
            getline(ss, first_name, ',');
            getline(ss, last_name, ',');
            getline(ss, current_user_name, ',');

            if (cleanString(current_user_name) == cleanString(user_Name)) {
                inputFile_RU.close();
                return cleanString(current_id);
            }
        }
        inputFile_RU.close();
    }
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

void RegularUser::showReservations(const string& UID, QTableWidget *table) {
    string userPathFile = "CSVs Files/Regular Users/Reserve/" + UID + ".csv";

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

            string date = timeStamp.substr(0, 10);
            string time = timeStamp.substr(11, 2) + ":" + timeStamp.substr(14, 2);

            int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
            table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
            table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
            table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
            table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
            table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(date))));
            table->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(time))));

            if (type == "CSVs Files/Book/AddTextBook.csv") {

                table->setItem(row, 0, new QTableWidgetItem("Text Book"));

            } else if (type == "CSVs Files/Book/AddMagazine.csv") {

                table->setItem(row, 0, new QTableWidgetItem("Magazine"));
            }
        }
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
bool RegularUser::reserveBook(const string& BID, const string& UID) {

    if (UID.rfind("UI", 0) != 0 && UID.rfind("LI", 0) != 0) { return false; }

    string infoLine_book = UID + "," + get_timestamp();
    string infoLine_user = BID + "," + get_timestamp();
    string bookFilePath = "CSVs Files/Book/BIDs/" + BID + ".csv";
    string userFilePath;

    if (UID.rfind("UI", 0) == 0) {
        userFilePath = "CSVs Files/Regular Users/Reserve/" + UID + ".csv";
    } else {
        userFilePath = "CSVs Files/Librarians/Reserve/" + UID + ".csv";
    }

    ifstream bookCheck(bookFilePath);
    if (!bookCheck.is_open()) { return false; }
    bookCheck.close();

    ifstream userCheck(userFilePath);
    if (!userCheck.is_open()) { return false; }
    userCheck.close();

    ofstream bookFile(bookFilePath, ios::app);
    if (!bookFile.is_open()) { return false; }

    ofstream userFile(userFilePath, ios::app);
    if (!userFile.is_open()) {
        bookFile.close();
        return false;
    }

    bookFile << infoLine_book << "\n";
    userFile << infoLine_user << "\n";

    bookFile.close();
    userFile.close();
    return true;
}

bool RegularUser::loadReservations(const string& BID, const string& UID) {
    string bookFilePath = "CSVs Files/Book/BIDs/" + BID + ".csv";
    string header1, header2;
    vector<string> reservations;

    fstream inputFile(bookFilePath, ios::in);
    if (!inputFile.is_open()) { return false; }

    getline(inputFile, header1);
    getline(inputFile, header2);
    string line;
    while (getline(inputFile, line)) {
        if (!line.empty()) {
            reservations.push_back(line);
        }
    }
    inputFile.close();

    if (!reservations.empty()) {
        stringstream ss(reservations.front());
        string id, timestamp;
        getline(ss, id, ',');
        getline(ss, timestamp);

        if (timeDiff(timestamp) > 24) {
            reservations.erase(reservations.begin());

            for (int i = 0; i < reservations.size(); ++i) {
                stringstream line_ss(reservations[i]);
                string current_id;
                getline(line_ss, current_id, ',');
                reservations[i] = current_id + "," + get_timestamp();
            }
            if (reservations.empty()) {
                Book::change_return_Availiblity(2,BID, true);
            }
        }
    }
    while(!this->reserve_queue.empty()) { this->reserve_queue.pop();}

    fstream outputFile(bookFilePath, ios::out);
    if (!outputFile.is_open()) { return false; }

    outputFile << header1 << "\n";
    outputFile << header2 << "\n";
    for (const auto& reservationLine : reservations) {
        outputFile << reservationLine << "\n";
        stringstream ss(reservationLine);
        string id;
        getline(ss, id, ',');
        this->reserve_queue.push(id);
    }
    outputFile.close();


    string userFilePath;

    if (UID.rfind("UI", 0) == 0) {
        userFilePath = "CSVs Files/Regular Users/Reserve/" + UID + ".csv";
    } else {
        userFilePath = "CSVs Files/Librarians/Reserve/" + UID + ".csv";
    }
    string header_user_1, header_user_2;
    vector<string> reservations_user;

    fstream inputFile_user(userFilePath, ios::in);
    if (!inputFile_user.is_open()) { return false; }

    getline(inputFile_user, header_user_1);
    getline(inputFile_user, header_user_2);
    string line_user;
    while (getline(inputFile_user, line_user)) {
        if (!line_user.empty()) {
            reservations_user.push_back(line_user);
        }
    }
    inputFile_user.close();

    if (!reservations_user.empty()) {
        stringstream ss(reservations_user.front());
        string id, timestamp;
        getline(ss, id, ',');
        getline(ss, timestamp);

        if (timeDiff(timestamp) > 24) {
            reservations_user.erase(reservations_user.begin());

            for (int i = 0; i < reservations_user.size(); ++i) {
                stringstream line_ss(reservations_user[i]);
                string current_id;
                getline(line_ss, current_id, ',');
                reservations_user[i] = current_id + "," + get_timestamp();
            }
        }
    }

    fstream outputFile_user(userFilePath, ios::out);
    if (!outputFile_user.is_open()) { return false; }

    outputFile_user << header_user_1 << "\n";
    outputFile_user << header_user_2 << "\n";
    for (const auto& reservationLine : reservations_user) {
        outputFile_user << reservationLine << "\n";
    }
    outputFile_user.close();

    return true;
}

void RegularUser::updateReservationFileAfterBorrow(const string& BID, const string& UID) {

    string bookFilePath = "CSVs Files/Book/BIDs/" + BID + ".csv";
    string header_book_1, header_book_2;
    vector<string> reservations_book;
    fstream inputFile_book(bookFilePath, ios::in);
    if (!inputFile_book.is_open()) { return; }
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

    fstream outputFile_book(bookFilePath, ios::out);
    if (!outputFile_book.is_open()) { return; }

    outputFile_book << header_book_1 << "\n";
    outputFile_book << header_book_2 << "\n";
    for (const auto& reservationLine : reservations_book) {
        outputFile_book << reservationLine << "\n";
    }
    outputFile_book.close();


    string userFilePath;

    if (UID.rfind("UI", 0) == 0) {
        userFilePath = "CSVs Files/Regular Users/Reserve/" + UID + ".csv";
    } else {
        userFilePath = "CSVs Files/Librarians/Reserve/" + UID + ".csv";
    }
    string header_user_1, header_user_2;
    vector<string> reservations_user;
    fstream inputFile_user(userFilePath, ios::in);
    if (!inputFile_user.is_open()) { return; }
    getline(inputFile_user, header_user_1);
    getline(inputFile_user, header_user_2);
    string line_user;
    while (getline(inputFile_user, line_user)) {
        if (!line_user.empty()) {
            reservations_user.push_back(line_user);
        }
    }
    inputFile_user.close();

    if (!reservations_user.empty()) {
        reservations_user.erase(reservations_user.begin());
    }
    for (size_t i = 0; i < reservations_user.size(); ++i) {
        stringstream line_ss(reservations_user[i]);
        string current_id;
        getline(line_ss, current_id, ',');
        reservations_user[i] = current_id + "," + get_timestamp();
    }

    fstream outputFile_user(userFilePath, ios::out);
    if (!outputFile_user.is_open()) { return; }

    outputFile_user << header_user_1 << "\n";
    outputFile_user << header_user_2 << "\n";
    for (const auto& reservationLine : reservations_user) {
        outputFile_user << reservationLine << "\n";
    }
    outputFile_user.close();
}

BookStatus RegularUser::borrowBook(const string& UID, const string& BID) {

    auto borrow = [&](const string& uid, const string& bid) -> BookStatus {
        double fine;
        this->moneyManagement(UID,FINE, fine);
        if(fine > 120) { return FINE; }

        string userFilePath = getUserPathFile(uid);
        fstream userFile(userFilePath, ios::app);
        if (!userFile.is_open()) { return FILE_ERROR; }

        string bookInfo = Book::getBookInfo(bid);
        if (bookInfo.empty()) {
            userFile.close();
            return FILE_ERROR;
        }

        userFile << get_timestamp() << "," << bookInfo << "\n";
        userFile.close();

        string path = "CSVs Files/Regular Users/Loan History/" + uid + ".csv";
        fstream userFile_loanHistory(path, ios::app);
        if (!userFile_loanHistory.is_open()) { return FILE_ERROR; }

        if (bookInfo.empty()) {
            userFile_loanHistory.close();
            cout << "b\n";
            return FILE_ERROR;
        }

        userFile_loanHistory << get_timestamp() << "," << bookInfo << "\n";
        userFile_loanHistory.close();

        Book::change_return_Availiblity(2, bid, false);
        Book::increment_decrement_function(bid, BORROW, ADD);

        if (!this->reserve_queue.empty()) {
            this->updateReservationFileAfterBorrow(bid, uid);
        }
        return SUCCESS;
    };

    string type = Book::findFileForBID(BID);

    if(type == "CSVs Files/Book/AddReferenceBook.csv") {
        return IMPOSSIBLE;
    }

    string userFilePath = getUserPathFile(UID);
    fstream inputFile(userFilePath, ios::in);
    if (inputFile.is_open()) {
        string line;
        getline(inputFile, line);
        getline(inputFile, line);

        while (getline(inputFile, line)) {
            if (line.find(BID) != string::npos) {
                inputFile.close();
                cout << "c\n";
                return INBORROW;
            }
        }
        inputFile.close();
    }

    if (!this->loadReservations(BID, UID)) { return FILE_ERROR; cout << "a\n"; }

    BookStatus availability = Book::change_return_Availiblity(1, BID);

    if(!this->reserve_queue.empty()) {
        if(availability == AVAILABLE && this->reserve_queue.front() == UID) {

            return borrow(UID,BID);

        } else if(availability != AVAILABLE && this->reserve_queue.front() == UID) {
            return RESERVED_NOT_YOUR_TURN;

        } else if(this->reserve_queue.front() != UID) {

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
                return UNAVAILABLE;
            }
        }
    }

    if (availability != AVAILABLE) {
        return UNAVAILABLE;
    }

    return borrow(UID,BID);
}

//========================================================
// return and fines section
BookStatus RegularUser::returnBook(const string& UID, const string& BID, string& input) {
    string userFilePath = getUserPathFile(UID);
    vector<string> all_borrowed_books;
    string header1, header2, line;
    string timeStamp;

    fstream inputFile(userFilePath, ios::in);
    if (!inputFile.is_open()) {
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
        if (borrowed_line.find(BID) == string::npos) {
            updated_borrow_list.push_back(borrowed_line);

        } else {
            bookWasFound = true;
            stringstream ss(borrowed_line);
            getline(ss, timeStamp, ',');
        }
    }

    if (!bookWasFound) {
        return NOT_BORROWED;
    }

    string historyFilePath = "CSVs Files/Regular Users/Loan History/" + UID + ".csv";
    vector<string> history_lines;
    string line_1;

    fstream inputFile_history(historyFilePath, ios::in);
    if (inputFile_history.is_open()) {
        while (getline(inputFile_history, line_1)) { if (!line_1.empty()) { history_lines.push_back(line_1); } }
        inputFile_history.close();
    }

    for (int i = history_lines.size() - 1; i >= 0; --i) {
        if (history_lines[i].find(BID) != string::npos) {
            history_lines[i] += "," + get_timestamp();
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
        return FILE_ERROR;
    }
    outputFile << header1 << "\n";
    outputFile << header2 << "\n";
    for (const auto& updated_line : updated_borrow_list) {
        outputFile << updated_line << "\n";
    }
    outputFile.close();

    double send = Book::fineCalculator(BID, timeStamp);
    input = doubleFormat(to_string(send));
    Librarian::add_subtract_fine(UID, ADD, send);

    Book::change_return_Availiblity(2, BID, true);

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

void Librarian::searchUser(const int& input_choice, const string& input, QTableWidget *tableWidget) {
    tableWidget->setColumnCount(8);
    QStringList headers;
    headers << "User Type" << "ID" << "Name" << "Last Name" << "UserName" << "Password" << "Balance" << "Fines";
    tableWidget->setHorizontalHeaderLabels(headers);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    tableWidget->setRowCount(0);

    std::fstream inputFile_RU("CSVs Files/General/RegularUsers.csv", std::ios::in);
    if (inputFile_RU.is_open()) {
        std::string line;
        std::getline(inputFile_RU, line);
        std::getline(inputFile_RU, line);

        while (getline(inputFile_RU, line)) {
            if (line.find("---") != std::string::npos || line.find("===") != std::string::npos) {
                continue;
            }
            std::stringstream ss(line);
            std::string id, name, lastName, userName, password, balance, fine;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');
            getline(ss, balance, ',');
            getline(ss, fine, ',');

            bool match = false;
            if (input_choice == 1 && cleanString(input) == cleanString(id)) {
                match = true;
            } else if (input_choice == 2 && containsCaseInsensitive(name, input)) {
                match = true;
            }

            if (match) {
                int row = tableWidget->rowCount();
                tableWidget->insertRow(row);
                tableWidget->setItem(row, 0, new QTableWidgetItem("Regular User"));
                tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(name))));
                tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(lastName))));
                tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(userName))));
                tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(password))));
                tableWidget->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString((doubleFormat(balance) + " $")))));
                tableWidget->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString((doubleFormat(fine) + " $")))));
            }
        }
        inputFile_RU.close();
    }

    std::fstream inputFile_LU("CSVs Files/General/Librarians.csv", std::ios::in);
    if (inputFile_LU.is_open()) {
        std::string line;
        std::getline(inputFile_LU, line);
        std::getline(inputFile_LU, line);

        while (getline(inputFile_LU, line)) {
            if (line.find("---") != std::string::npos || line.find("===") != std::string::npos) {
                continue;
            }
            std::stringstream ss(line);
            std::string id, name, lastName, userName, password;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');

            bool match = false;
            if (input_choice == 1 && cleanString(input) == cleanString(id)) {
                match = true;
            } else if (input_choice == 2 && containsCaseInsensitive(name, input)) {
                match = true;
            }

            if (match) {
                int row = tableWidget->rowCount();
                tableWidget->insertRow(row);
                tableWidget->setItem(row, 0, new QTableWidgetItem("Librarian"));
                tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(name))));
                tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(lastName))));
                tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(userName))));
                tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(password))));
                tableWidget->setItem(row, 6, new QTableWidgetItem("N/A"));
                tableWidget->setItem(row, 7, new QTableWidgetItem("N/A"));
            }
        }
        inputFile_LU.close();
    }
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

void Librarian::listAllUsers(QTableWidget *tableWidget) {
    tableWidget->setColumnCount(8);
    QStringList headers;
    headers << "User Type" << "ID" << "Name" << "Last Name" << "UserName" << "Password" << "Balance" << "Fines";
    tableWidget->setHorizontalHeaderLabels(headers);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    tableWidget->setRowCount(0);

    std::fstream inputFile_RU("CSVs Files/General/RegularUsers.csv", std::ios::in);
    if (inputFile_RU.is_open()) {
        std::string line;
        std::getline(inputFile_RU, line);
        std::getline(inputFile_RU, line);

        while (getline(inputFile_RU, line)) {
            if (line.find("---") != std::string::npos || line.find("===") != std::string::npos) {
                continue;
            }

            std::stringstream ss(line);
            std::string id, name, lastName, userName, password, balance, fine;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');
            getline(ss, balance, ',');
            getline(ss, fine, ',');

            int row = tableWidget->rowCount();
            tableWidget->insertRow(row);
            tableWidget->setItem(row, 0, new QTableWidgetItem("Regular User"));
            tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
            tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(name))));
            tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(lastName))));
            tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(userName))));
            tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(password))));
            tableWidget->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(balance))));
            tableWidget->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(fine))));
        }
        inputFile_RU.close();
    }

    std::fstream inputFile_LU("CSVs Files/General/Librarians.csv", std::ios::in);
    if (inputFile_LU.is_open()) {
        std::string line;
        std::getline(inputFile_LU, line);
        std::getline(inputFile_LU, line);

        while (getline(inputFile_LU, line)) {
            if (line.find("---") != std::string::npos || line.find("===") != std::string::npos) {
                continue;
            }

            std::stringstream ss(line);
            std::string id, name, lastName, userName, password;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');

            int row = tableWidget->rowCount();
            tableWidget->insertRow(row);
            tableWidget->setItem(row, 0, new QTableWidgetItem("Librarian"));
            tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
            tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(name))));
            tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(lastName))));
            tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(userName))));
            tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(password))));
            tableWidget->setItem(row, 6, new QTableWidgetItem("N/A"));
            tableWidget->setItem(row, 7, new QTableWidgetItem("N/A"));
        }
        inputFile_LU.close();
    }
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

bool Librarian::deleteUser(string& userID, const string& input) {
    bool check = false;
    int choice = stoi(cleanString(input));

    switch (choice) {
    case 1: {
        fstream inputFile("CSVs Files/General/RegularUsers.csv", ios::in);
        fstream tempFile("CSVs Files/General/Temp_RU.csv", ios::out);

        if (inputFile.is_open() && tempFile.is_open()) {
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string currentUserId;
                getline(ss, currentUserId, ',');

                if (cleanString(userID) == cleanString(currentUserId)) {
                    check = true;
                    continue;
                }
                tempFile << line << "\n";
            }
            inputFile.close();
            tempFile.close();

            remove("CSVs Files/General/RegularUsers.csv");
            rename("CSVs Files/General/Temp_RU.csv", "CSVs Files/General/RegularUsers.csv");

            if (check) {
                string userFilePath = "CSVs Files/Regular Users/" + cleanString(userID) + ".csv";
                remove(userFilePath.c_str());
            }
        }
        break;
    }
    case 2: {
        fstream inputFile("CSVs Files/General/Librarians.csv", ios::in);
        fstream tempFile("CSVs Files/General/Temp_L.csv", ios::out);

        if (inputFile.is_open() && tempFile.is_open()) {
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string currentUserId;
                getline(ss, currentUserId, ',');

                if (cleanString(userID) == cleanString(currentUserId)) {
                    check = true;
                    continue;
                }
                tempFile << line << "\n";
            }
            inputFile.close();
            tempFile.close();

            remove("CSVs Files/General/Librarians.csv");
            rename("CSVs Files/General/Temp_L.csv", "CSVs Files/General/Librarians.csv");
        }
        break;
    }
    }
    return check;
}

bool Librarian::search_edit_user(const string& UID, QLabel *P_ID, QLineEdit *P_Name, QLineEdit *P_LastName, QLineEdit *P_UserName, QLineEdit *P_Password, QLineEdit *P_Balance, QLineEdit *P_Fine, QLabel *P_UserType) {
    std::fstream inputFile_RU("CSVs Files/General/RegularUsers.csv", std::ios::in);
    if (inputFile_RU.is_open()) {
        std::string line;
        getline(inputFile_RU, line);

        while (getline(inputFile_RU, line)) {
            if (line.find("---") != std::string::npos || line.find("===") != std::string::npos) {
                continue;
            }
            std::stringstream ss(line);
            std::string id, name, lastName, userName, password, balance, fine;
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
                P_Balance->setText(QString::fromStdString(cleanString(balance)));
                P_Fine->setText(QString::fromStdString(cleanString(fine)));
                P_UserType->setText("Regular User");
                inputFile_RU.close();
                return true;
            }
        }
        inputFile_RU.close();
    }
    fstream inputFile_LU("CSVs Files/General/Librarians.csv", std::ios::in);
    if (inputFile_LU.is_open()) {
        std::string line;
        getline(inputFile_LU, line);

        while (getline(inputFile_LU, line)) {
            if (line.find("---") != std::string::npos || line.find("===") != std::string::npos) {
                continue;
            }
            std::stringstream ss(line);
            std::string id, name, lastName, userName, password;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, lastName, ',');
            getline(ss, userName, ',');
            getline(ss, password, ',');

            if (cleanString(UID) == cleanString(id)) {
                P_ID->setText(QString::fromStdString(cleanString(id)));
                P_Name->setText(QString::fromStdString(cleanString(name)));
                P_LastName->setText(QString::fromStdString(cleanString(lastName)));
                P_UserName->setText(QString::fromStdString(cleanString(userName)));
                P_Password->setText(QString::fromStdString(cleanString(password)));
                P_Balance->setText("N/A");
                P_Fine->setText("N/A");
                P_UserType->setText("Librarian");
                P_Balance->setReadOnly(true);
                P_Fine->setReadOnly(true);
                inputFile_LU.close();
                return true;
            }
        }
        inputFile_LU.close();
    }
    return false;
}

bool Librarian::editUser(string& p_uid, const string& input, const string& p_name, const string& p_lastName, const string& p_userName, const string& p_password, const string& p_balance, const string& p_fine) {
    bool pass = false;
    bool pass_1 = false;

    Librarian::deleteUser(p_uid, input) ? pass = true : pass = false;
    if(!pass) { return pass; }
    pass = false;
    int choice = stoi(input);
    switch(choice) {
        case 1: {
            setUserIDManual(p_uid);
            setFirstName(p_name);
            setLastName(p_lastName);
            setUserName(p_userName);
            setPassword(p_password);
            setBalance(stod(p_balance));
            setFine(stod(p_fine));

            fstream outputFile_main("CSVs Files/General/RegularUsers.csv", ios::in);
            bool empty_main = (outputFile_main.peek() == ifstream::traits_type::eof());
            outputFile_main.close();

            fstream outputFileAdd_main("CSVs Files/General/RegularUsers.csv", ios::app);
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
            }

            fstream outputFile("CSVs Files/Regular Users/" + id + ".csv", ios::in);
            bool empty = (outputFile.peek() == ifstream::traits_type::eof());
            outputFile.close();

            fstream outputFileAdd("CSVs Files/Regular Users/" + id + ".csv", ios::app);
            if (outputFileAdd.is_open()) {
                if (empty) {
                    outputFileAdd << "User_ID,FirstName,LastName,UserName,Password,Balance,Fines\n";
                    outputFileAdd << string(89, '-') << '\n';
                }
                outputFileAdd << id << ","
                              << firstName << ","
                              << lastName << ","
                              << username << ","
                              << password << ","
                              << to_string(balance) << ","
                              << to_string(fine) << "\n";

                outputFileAdd << string(64, '=') << '\n';
                outputFileAdd.close();
                pass_1 = true;
            }
            break;
        }
        case 2: {
            setUserIDManual(p_uid);
            setFirstName(p_name);
            setLastName(p_lastName);
            setUserName(p_userName);
            setPassword(p_password);

            fstream inputFile_main("CSVs Files/General/Librarians.csv", ios::in);
            bool empty_main = (inputFile_main.peek() == ifstream::traits_type::eof());
            inputFile_main.close();

            fstream outputFileAdd_main("CSVs Files/General/Librarians.csv", ios::app);
            if (outputFileAdd_main.is_open()) {
                if (empty_main) {
                    outputFileAdd_main << "User_ID,FirstName,LastName,UserName,Password\n";
                    outputFileAdd_main << string(64, '-') << '\n';
                }
                outputFileAdd_main << id << ","
                                   << firstName << ","
                                   << lastName << ","
                                   << username << ","
                                   << password << "\n";

                outputFileAdd_main.close();
                pass = true;
            }
            break;
        }
    }
    if(pass && pass_1) {
        return true;
    } else { return false; }
}

bool Librarian::add_subtract_fine(const string& userID, const BookStatus& choice, const double& amount) {
    string path = "CSVs Files/General/RegularUsers.csv";
    vector<string> lines;
    string line;
    bool userFound = false;

    fstream inputFile(path, ios::in);
    if (!inputFile.is_open()) { return false; }
    while (getline(inputFile, line)) {
        lines.push_back(line);
    }
    inputFile.close();

    for (int i = 0; i < lines.size(); ++i) {
        stringstream ss(lines[i]);
        string uid;
        getline(ss, uid, ',');

        if (uid == userID) {
            userFound = true;
            string firstName, lastName, username, password, balance, fine;
            double currentFine;

            stringstream full_ss(lines[i]);
            getline(full_ss, uid, ',');
            getline(full_ss, firstName, ',');
            getline(full_ss, lastName, ',');
            getline(full_ss, username, ',');
            getline(full_ss, password, ',');
            getline(full_ss, balance, ',');
            getline(full_ss, fine);

            try {
                currentFine = stod(cleanString(fine));
            } catch (const std::invalid_argument& e) {
                cout << "Error: Could not convert fine to number for user " << userID << endl;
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
            updated_line_ss << uid << ","
                            << firstName << ","
                            << lastName << ","
                            << username << ","
                            << password << ","
                            << balance << ","
                            << to_string(currentFine);

            lines[i] = updated_line_ss.str();
            break;
        }
    }

    if (!userFound) {
        cout << "Error: User with ID " << userID << " not found." << endl;
        return false;
    }

    ofstream outputFile(path, ios::out | ios::trunc);
    if (!outputFile.is_open()) { return false; }

    for (const auto& l : lines) {
        outputFile << l << endl;
    }
    outputFile.close();

    return true;
}

UserLevel Librarian::set_get_level(const string& uid, const General& type, UserLevel newLevel) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/LibrarianFile", "CSVs Files/General/Librarians.csv").toString().toStdString();

    if (type == GET) {
        ifstream inputFile(filePath);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(CRITICAL, "UserDB", "GET level failed: Could not open librarian file at " + filePath);
            return LEVEL_NOT_FOUND;
        }

        string line;
        getline(inputFile, line);
        getline(inputFile, line);

        while (getline(inputFile, line)) {
            stringstream ss(line);
            string currentId, role, part;
            getline(ss, currentId, ',');

            if (cleanString(currentId) == uid) {
                getline(ss, part, ',');
                getline(ss, part, ',');
                getline(ss, part, ',');
                getline(ss, part, ',');
                getline(ss, role, ',');

                inputFile.close();
                role = cleanString(role);

                if (role == "HeadLibrarian") return HEAD_LIBRARIAN;
                if (role == "Technician")    return TECHNICIAN;
                if (role == "Manager")       return MANAGER;
                if (role == "Assistant")     return ASSISTANT;
                if (role == "Accountant")    return ACCOUNTANT;

                return LEVEL_NOT_FOUND;
            }
        }
        return LEVEL_NOT_FOUND;
    }

    else if (type == SET) {
        vector<string> lines;
        string line;

        ifstream inputFile(filePath);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(CRITICAL, "UserDB", "SET level failed: Could not open librarian file at " + filePath);
            return LEVEL_NOT_FOUND;
        }
        while (getline(inputFile, line)) {
            lines.push_back(line);
        }
        inputFile.close();

        bool userFound = false;
        for (size_t i = 2; i < lines.size(); ++i) {
            stringstream ss(lines[i]);
            string currentId;
            getline(ss, currentId, ',');

            if (cleanString(currentId) == uid) {
                userFound = true;
                vector<string> parts;
                string part;
                ss.str(lines[i]);
                ss.clear();

                while (getline(ss, part, ',')) {
                    parts.push_back(part);
                }

                if (parts.size() > 5) {
                    string newRoleStr = levelToString(newLevel);
                    parts[5] = newRoleStr;

                    stringstream updatedLine;
                    for (size_t j = 0; j < parts.size(); ++j) {
                        updatedLine << parts[j] << (j == parts.size() - 1 ? "" : ",");
                    }
                    lines[i] = updatedLine.str();
                    Logger::getInstance().log(INFO, "UserManagement", "User '" + uid + "' role changed to " + newRoleStr);
                }
                break;
            }
        }

        if (!userFound) {
            Logger::getInstance().log(WARNING, "UserManagement", "SET level failed: User '" + uid + "' not found.");
            return LEVEL_NOT_FOUND;
        }

        ofstream outputFile(filePath, ios::out | ios::trunc);
        if (!outputFile.is_open()) {
            Logger::getInstance().log(CRITICAL, "UserDB", "SET level failed: Could not open librarian file for writing.");
            return LEVEL_NOT_FOUND;
        }
        for (const auto& l : lines) {
            outputFile << l << endl;
        }
        outputFile.close();

        return DONE;
    }

    return LEVEL_NOT_FOUND;
}

string Librarian::getUserID(const string &user_Name){
    fstream inputFile_L("CSVs Files/General/Librarians.csv", ios::in);
    if (inputFile_L.is_open()) {
        string line;
        getline(inputFile_L, line);

        while (getline(inputFile_L, line)) {
            stringstream ss(line);
            string current_id, first_name, last_name, current_user_name, pass_word;

            getline(ss, current_id, ',');
            getline(ss, first_name, ',');
            getline(ss, last_name, ',');
            getline(ss, current_user_name, ',');

            if (cleanString(current_user_name) == cleanString(user_Name)) {
                inputFile_L.close();
                return cleanString(current_id);
            }
        }
        inputFile_L.close();
    }
    return "";
}

/*====================================================================================================================*/







