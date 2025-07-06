#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"
#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <QHeaderView>
#include <QLineEdit>

using namespace std;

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

string cleanString(const string &s);

string getUserPathFile(const string &uid) {
    string userFilePath;
    if (uid.rfind("UI", 0) == 0) {
        userFilePath = "CSVs Files/Regular Users/Borrow/" + uid + ".csv";
    } else if (uid.rfind("LI", 0) == 0) {
        userFilePath = "CSVs Files/Librarians/Borrow/" + uid + ".csv";
    }
    return userFilePath;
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
    if(choice == 1) {
        fstream inputFile_L("CSVs Files/General/Librarians.csv", ios::in);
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
        }
    } else if(choice == 2) {
        fstream inputFile_RU("CSVs Files/General/RegularUsers.csv", ios::in);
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

//========================================================
// borrow and reservation section
bool RegularUser::reserveBook(const string& BID, const string& UID) {

    if (UID.rfind("UI", 0) != 0 && UID.rfind("LI", 0) != 0) { return false; }

    string infoLine = UID + "," + get_timestamp();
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

    bookFile << infoLine << "\n";
    userFile << infoLine << "\n";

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
        string userFilePath = getUserPathFile(uid);
        fstream userFile(userFilePath, ios::app);
        if (!userFile.is_open()) { return FILE_ERROR; }

        string bookInfo = Book::getBookInfo(bid);
        if (bookInfo.empty()) {
            userFile.close();
            cout << "b\n";
            return FILE_ERROR;
        }

        userFile << get_timestamp() << "," << bookInfo << "\n";
        userFile.close();

        Book::change_return_Availiblity(2, bid, false);

        if (!this->reserve_queue.empty()) {
            this->updateReservationFileAfterBorrow(bid, uid);
        }
        return SUCCESS;
    };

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

/*======================================================================================*/
// Regular user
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

    fstream outputFileAdd_B("CSVs Files/Regular Users/Borrow/" + id + ".csv", ios::app);
    if (outputFileAdd_B.is_open()) {

        outputFileAdd_B << id << ","
                      << firstName << ","
                      << lastName << ","
                      << username << ","
                      << password << "\n";

        outputFileAdd_B << string(64, '-') << '\n';
        outputFileAdd_B.close();
        pass_1 = true;
    }

    fstream outputFileAdd_R("CSVs Files/Regular Users/Reserve/" + id + ".csv", ios::app);
    if (outputFileAdd_R.is_open()) {

        outputFileAdd_R << id << ","
                      << firstName << ","
                      << lastName << ","
                      << username << ","
                      << password << "\n";
        outputFileAdd_R << string(64, '-') << '\n';

        outputFileAdd_R.close();
        pass_2 = true;
    }

    if(pass && pass_1 && pass_2) {
        return true;
    } else { return false; }
}

bool RegularUser::dosePasswordMatch(const string &usernameInput, const string &passwordInput) {
    bool check = false;

    fstream inputFile_RU("CSVs Files/General/RegularUsers.csv", ios::in);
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
            }
        }
        inputFile_RU.close();
    }

    if (check) {
        return true;
    } else {
        return false;
    }
}

/*======================================================================================*/
// Librarian
bool Librarian::addUser(const string& p_name, const string& p_lastName, const string& p_userName, const string& p_password) {
    bool pass_main = false;
    bool pass_user_file_B = false;
    bool pass_user_file_R = false;
    setUserID("LI");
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
        pass_main = true;
    }

    fstream outputFileAdd_user_B("CSVs Files/Librarians/Borrow/" + id + ".csv", ios::app);
    if (outputFileAdd_user_B.is_open()) {
        outputFileAdd_user_B << id << ","
                           << firstName << ","
                           << lastName << ","
                           << username << ","
                           << password << "\n";

        outputFileAdd_user_B << string(64, '-') << '\n';
        outputFileAdd_user_B.close();
        pass_user_file_B = true;
    }

    fstream outputFileAdd_user_R("CSVs Files/Librarians/Reserve/" + id + ".csv", ios::app);
    if (outputFileAdd_user_R.is_open()) {

        outputFileAdd_user_R << id << ","
                           << firstName << ","
                           << lastName << ","
                           << username << ","
                           << password << "\n";

        outputFileAdd_user_R << string(64, '-') << '\n';
        outputFileAdd_user_R.close();
        pass_user_file_R = true;
    }

    if (pass_main && pass_user_file_B && pass_user_file_R) {
        return true;
    } else {
        return false;
    }
}

bool Librarian::dosePasswordMatch(const string &usernameInput, const string &passwordInput) {
    bool check = false;

    fstream inputFile_L("CSVs Files/General/Librarians.csv", ios::in);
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
            }
        }
        inputFile_L.close();
    }

    if (check) {
        return true;
    } else {
        return false;
    }
}

void Librarian::searchUser(const int& input_choice, const std::string& input, QTableWidget *tableWidget) {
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
            } else if (input_choice == 2 && cleanString(input) == cleanString(name)) {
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
                tableWidget->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(balance))));
                tableWidget->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(fine))));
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
            } else if (input_choice == 2 && cleanString(input) == cleanString(name)) {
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

int Librarian::deleteUserSearch(const string& UID, QLabel *P_ID, QLabel *P_Name, QLabel *P_LastName, QLabel *P_UserName, QLabel *P_Password, QLabel *P_Balance, QLabel *P_Fine) {

    std::fstream inputFile_RU("CSVs Files/General/RegularUsers.csv", std::ios::in);
    if (inputFile_RU.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_RU, line)) {
            if (isFirstLine) {
                isFirstLine = false;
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
                return 1;
            }
        }
        inputFile_RU.close();
    }

    std::fstream inputFile_LU("CSVs Files/General/Librarians.csv", std::ios::in);
    if (inputFile_LU.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_LU, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            std::stringstream ss(line);
            std::string id, name, lastName, userName, password, balance, fine;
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
                return 2;
            }
        }
        inputFile_LU.close();
    }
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

            if (check) {
                string librarianFilePath = "CSVs Files/Librarians/" + cleanString(userID) + ".csv";
                remove(librarianFilePath.c_str());
            }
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

            fstream inputFile_user("CSVs Files/Librarians/" + id + ".csv", ios::in);
            bool empty_user_file = (inputFile_user.peek() == ifstream::traits_type::eof());
            inputFile_user.close();

            fstream outputFileAdd_user("CSVs Files/Librarians/" + id + ".csv", ios::app);
            if (outputFileAdd_user.is_open()) {
                if (empty_user_file) {
                    outputFileAdd_user << "User_ID,FirstName,LastName,UserName,Password\n";
                    outputFileAdd_user << string(64, '-') << '\n';
                }
                outputFileAdd_user << id << ","
                                   << firstName << ","
                                   << lastName << ","
                                   << username << ","
                                   << password << "\n";

                outputFileAdd_user << string(46, '=') << '\n';
                outputFileAdd_user.close();
                pass_1 = true;
            }
            break;
        }
    }
    if(pass && pass_1) {
        return true;
    } else { return false; }
}

/*======================================================================================*/







