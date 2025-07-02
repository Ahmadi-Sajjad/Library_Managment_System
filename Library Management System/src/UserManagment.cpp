#include <iostream>
#include <string>
#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"
#include <QHeaderView>
using namespace std;

string cleanString(const string &s);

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

void RegularUser::searchUser(const int& input_choice, const std::string& input, QTableWidget *tableWidget) {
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

void RegularUser::listAllUsers(QTableWidget *tableWidget) {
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
            tableWidget->setItem(row, 6, new QTableWidgetItem("N/A")); // Balance
            tableWidget->setItem(row, 7, new QTableWidgetItem("N/A")); // Fines
        }
        inputFile_LU.close();
    }
}

int RegularUser::deleteUserSearch(const string& UID, QLabel *P_ID, QLabel *P_Name, QLabel *P_LastName, QLabel *P_UserName, QLabel *P_Password, QLabel *P_Balance, QLabel *P_Fine) {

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

bool RegularUser::deleteUser(string& userID, const string& input) {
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
            string userFilePath = "CSVs Files/Regular Users/" + cleanString(userID) + ".csv";
            remove(userFilePath.c_str());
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
            string librarianFilePath = "CSVs Files/Librarians/" + cleanString(userID) + ".csv";
            remove(librarianFilePath.c_str());
        }
        break;
    }
    }
    return check;
}

/*======================================================================================*/
// Regular user
bool RegularUser::addUser(const string& p_name, const string& p_lastName, const string& p_userName, const string& p_password) {
    bool pass = false;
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
            outputFileAdd_main << left
                               << setw(10) << "User_ID"
                               << setw(10) << "FirstName"
                               << setw(10) << "LastName"
                               << setw(10) << "UserName"
                               << setw(10) << "Password"
                               << setw(10) << "Balance"
                               << setw(10) << "Fines"
                               << "\n";
            outputFileAdd_main << string(88, '-') << '\n';
        }
        outputFileAdd_main << left
                      << (id + ",")
                      << (firstName + ",")
                      << (lastName + ",")
                      << (username + ",")
                      << (password + ",")
                      << (to_string(balance) + ",")
                      << (to_string(fine) + ",")
                      << "\n";
        outputFileAdd_main.close();
        pass = true;
    }

    fstream outputFile("CSVs Files/Regular Users/" + id + ".csv", ios::in);
    bool empty = (outputFile.peek() == ifstream::traits_type::eof());
    outputFile.close();

    fstream outputFileAdd("CSVs Files/Regular Users/" + id + ".csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << left
                          << setw(10) << "User_ID"
                          << setw(10) << "FirstName"
                          << setw(10) << "LastName"
                          << setw(10) << "UserName"
                          << setw(10) << "Password"
                          << setw(10) << "Balance"
                          << setw(10) << "Fines"
                          << "\n";
            outputFileAdd << string(88, '-') << '\n';
        }
        outputFileAdd << left
                      << (id + ",")
                      << (firstName + ",")
                      << (lastName + ",")
                      << (username + ",")
                      << (password + ",")
                      << (to_string(balance) + ",")
                      << (to_string(fine) + ",")
                      << "\n";
        outputFileAdd << string(88, '=') << '\n';
        outputFileAdd.close();
        pass = true;
    }
    return pass;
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
    bool pass = false;
    setUserID("LI");
    setFirstName(p_name);
    setLastName(p_lastName);
    setUserName(p_userName);
    setPassword(p_password);

    fstream outputFile_main("CSVs Files/General/Librarians.csv", ios::in);
    bool empty_main = (outputFile_main.peek() == ifstream::traits_type::eof());
    outputFile_main.close();

    fstream outputFileAdd_main("CSVs Files/General/Librarians.csv", ios::app);
    if (outputFileAdd_main.is_open()) {
        if (empty_main) {
            outputFileAdd_main << left
                               << setw(15) << "User_ID"
                               << setw(15) << "FirstName"
                               << setw(14) << "LastName"
                               << setw(14) << "UserName"
                               << setw(15) << "Password"
                               << "\n";
            outputFileAdd_main << string(69, '-') << '\n';
        }
        outputFileAdd_main << left
                           << (id + ",")
                           << (firstName + ",")
                           << (lastName + ",")
                           << (username + ",")
                           << (password + ",")
                           << "\n";
        outputFileAdd_main.close();
        pass = true;
    }

    fstream outputFile("CSVs Files/Librarians/" + id + ".csv", ios::in);
    bool empty = (outputFile.peek() == ifstream::traits_type::eof());
    outputFile.close();

    fstream outputFileAdd("CSVs Files/Librarians/" + id + ".csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << left
                          << setw(15) << "User_ID"
                          << setw(15) << "FirstName"
                          << setw(14) << "LastName"
                          << setw(14) << "UserName"
                          << setw(15) << "Password"
                          << "\n";
            outputFileAdd << string(70, '-') << '\n';
        }
        outputFileAdd << left
                      << (id + ",")
                      << (firstName + ",")
                      << (lastName + ",")
                      << (username + ",")
                      << (password + ",")
                      << "\n";
        outputFileAdd << string(70, '=') << '\n';
        outputFileAdd.close();
        pass = true;
    }
    return pass;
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

/*======================================================================================*/







