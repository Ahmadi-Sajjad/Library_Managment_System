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

string get_timestamp();

double timeDiff(const string& past_timestamp);

const string getRate(const string& p_sum, const string& p_count);

string doubleFormat(const string& number_string);

bool containsCaseInsensitive(const string& t_title, const string& search);

string levelToString(UserLevel level);

chrono::system_clock::time_point stringToTime(const string& timestamp_str);

int countReservationsInFile(const string& filePath);

/*====================================================================================================================*/
// Regular user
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

    int maxBorrows = settings.value("LibraryRules/MaxBorrowAmount").toInt();
    if (Book::getBorrowCountForUser(UID) >= maxBorrows) {
        Logger::getInstance().log(WARNING, "BookBorrow", "Borrow failed for user '" + UID + "': They have reached the maximum borrow limit of " + to_string(maxBorrows) + " books.");
        return BORROW_AMOUNT_EXCEEDED;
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
