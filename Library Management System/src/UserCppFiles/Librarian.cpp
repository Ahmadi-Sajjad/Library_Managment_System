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

string cleanString(const string &s);string cleanString(const string &s);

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

/*====================================================================================================================*/
// Librarian
void Librarian::setRole(const string &input) { this->role = input; }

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
