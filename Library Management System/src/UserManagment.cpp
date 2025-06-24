#include <iostream>
#include <string>
#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"

using namespace std;

void RegularUsers::setFirstName(const string &input) { this->firstName = input; }

void RegularUsers::setLastName(const string &input) { this->lastName = input; }

void RegularUsers::setUserName(const string &input) { this->username = input; }

void RegularUsers::setPassword(const string &input) { this->password = input;}

void RegularUsers::addGeneralUser(const int &choice) {
    setFirstName("Input");
    setLastName("Input");
    setUserName("Input");
    setPassword("Input");
    if (choice == 1) {
        fstream outputFile("CSVs Files/General/GeneralUsers.csv", ios::in);
        bool empty = (outputFile.peek() == ifstream::traits_type::eof());
        outputFile.close();

        fstream outputFileAdd("CSVs Files/General/GeneralUsers.csv", ios::app);
        if (outputFileAdd.is_open()) {
            if (empty) {
                outputFileAdd << left << setw(18) << "UserType"
                              << setw(15) << "FirstName"
                              << setw(14) << "LastName"
                              << setw(14) << "UserName"
                              << setw(15) << "Password"
                              << "\n";
                outputFileAdd << string(69, '-') << '\n';
            }
            outputFileAdd << left << setw(18) << "Regular User,"
                          << setw(15) << (firstName + ",")
                          << setw(14) << (lastName + ",")
                          << setw(14) << (username + ",")
                          << setw(15) << (password + ",")
                          << "\n";
            outputFileAdd.close();
        }
    }
    else if (choice == 2) {
        fstream outputFile("CSVs Files/General/GeneralUsers.csv", ios::in);
        bool empty = (outputFile.peek() == ifstream::traits_type::eof());
        outputFile.close();

        fstream outputFileAdd("CSVs Files/General/GeneralUsers.csv", ios::app);
        if (outputFileAdd.is_open()) {
            if (empty) {
                outputFileAdd << left << setw(18) << "UserType"
                              << setw(15) << "FirstName"
                              << setw(14) << "LastName"
                              << setw(14) << "UserName"
                              << setw(15) << "Password"
                              << "\n";
                outputFileAdd << string(69, '-') << '\n';
            }
            outputFileAdd << left << setw(18) << "Librarian,"
                          << setw(15) << (firstName + ",")
                          << setw(14) << (lastName + ",")
                          << setw(14) << (username + ",")
                          << setw(15) << (password + ",")
                          << "\n";
            outputFileAdd.close();
        }
    }
}

void RegularUsers::addPrivateUser(const int &choice) {
    if (choice == 1) {
        fstream outputFile("CSVs Files/Regular Users/" + username + ".csv", ios::in);
        bool empty = (outputFile.peek() == ifstream::traits_type::eof());
        outputFile.close();

        fstream outputFileAdd("CSVs Files/Regular Users/" + username + ".csv", ios::app);
        if (outputFileAdd.is_open()) {
            if (empty) {
                outputFileAdd << left << setw(15) << "FirstName"
                              << setw(14) << "LastName"
                              << setw(14) << "UserName"
                              << setw(15) << "Password"
                              << "\n";
                outputFileAdd << string(51, '-') << '\n';
            }
            outputFileAdd << left << setw(15) << (firstName + ",")
                          << setw(14) << (lastName + ",")
                          << setw(14) << (username + ",")
                          << setw(15) << (password + ",")
                          << "\n";
            outputFileAdd.close();
        }
    } else if (choice == 2) {
        fstream outputFile("CSVs Files/Librarians/" + username + ".csv", ios::in);
        bool empty = (outputFile.peek() == ifstream::traits_type::eof());
        outputFile.close();

        fstream outputFileAdd("CSVs Files/Librarians/" + username + ".csv", ios::app);
        if (outputFileAdd.is_open()) {
            if (empty) {
                outputFileAdd << left << setw(15) << "FirstName"
                              << setw(14) << "LastName"
                              << setw(14) << "UserName"
                              << setw(15) << "Password"
                              << "\n";
                outputFileAdd << string(51, '-') << '\n';
            }
            outputFileAdd << left << setw(15) << (firstName + ",")
                          << setw(14) << (lastName + ",")
                          << setw(14) << (username + ",")
                          << setw(15) << (password + ",")
                          << "\n";
            outputFileAdd.close();
        }
    }
}

bool RegularUsers::usernameExist(const string &usernameInput, const int &choice) {
    bool check = false;
    short count = 0;
    if (choice == 1) {
        fstream inputFile("CSVs Files/General/GeneralUsers.csv", ios::in);
        if (inputFile.is_open()) {
            string line, type, first_name, last_name, user_name, pass_word;
            vector<string> info;
            while (getline(inputFile, line)) {
                if (count == 0 || count == 1) {
                    count++;
                    continue;
                }
                stringstream ss(line);
                getline(ss, type, ',');
                getline(ss, first_name, ',');
                getline(ss, last_name, ',');
                getline(ss, user_name, ',');
                getline(ss, pass_word, ',');
                line.erase(remove(line.begin(), line.end(), ' '), line.end());
                line.erase(remove(line.begin(), line.end(), ','), line.end());
                user_name.erase(remove(user_name.begin(), user_name.end(), ' '), user_name.end());
                user_name.erase(remove(user_name.begin(), user_name.end(), ','), user_name.end());
                if (user_name == usernameInput) {
                    info.push_back(line);
                    check = true;
                    break;
                }
            }
        }
    }
    else if (choice == 2) {
        fstream inputFile("CSVs Files/General/GeneralUsers.csv", ios::in);
        if (inputFile.is_open()) {
            string line, type, first_name, last_name, user_name, pass_word;
            vector<string> info;
            while (getline(inputFile, line)) {
                if (count == 0 || count == 1) {
                    count++;
                    continue;
                }
                stringstream ss(line);
                getline(ss, type, ',');
                getline(ss, first_name, ',');
                getline(ss, last_name, ',');
                getline(ss, user_name, ',');
                getline(ss, pass_word, ',');
                line.erase(remove(line.begin(), line.end(), ' '), line.end());
                line.erase(remove(line.begin(), line.end(), ','), line.end());
                user_name.erase(remove(user_name.begin(), user_name.end(), ' '), user_name.end());
                user_name.erase(remove(user_name.begin(), user_name.end(), ','), user_name.end());
                if (user_name == usernameInput) {
                    info.push_back(line);
                    check = true;
                    break;
                }
            }
        }
    }
    if (check) {
        return true;
    } else {
        return false;
    }
}

bool RegularUsers::passwordExist(const string &passwordInput, const int &choice) {
    bool check = false;
    short count = 0;
    if (choice == 1) {
        fstream inputFile("CSVs Files/General/GeneralUsers.csv", ios::in);
        if (inputFile.is_open()) {
            string line, type, first_name, last_name, user_name, pass_word;
            vector<string> info;
            while (getline(inputFile, line)) {
                if (count == 0 || count == 1) {
                    count++;
                    continue;
                }
                stringstream ss(line);
                getline(ss, type, ',');
                getline(ss, first_name, ',');
                getline(ss, last_name, ',');
                getline(ss, user_name, ',');
                getline(ss, pass_word, ',');
                line.erase(remove(line.begin(), line.end(), ' '), line.end());
                line.erase(remove(line.begin(), line.end(), ','), line.end());
                pass_word.erase(remove(pass_word.begin(), pass_word.end(), ' '), pass_word.end());
                pass_word.erase(remove(pass_word.begin(), pass_word.end(), ','), pass_word.end());
                if (pass_word == passwordInput) {
                    info.push_back(line);
                    check = true;
                    break;
                }
            }
        }
    }
    else if (choice == 2) {
        fstream inputFile("CSVs Files/General/GeneralUsers.csv", ios::in);
        if (inputFile.is_open()) {
            string line, type, first_name, last_name, user_name, pass_word;
            vector<string> info;
            while (getline(inputFile, line)) {
                if (count == 0 || count == 1) {
                    count++;
                    continue;
                }
                stringstream ss(line);
                getline(ss, type, ',');
                getline(ss, first_name, ',');
                getline(ss, last_name, ',');
                getline(ss, user_name, ',');
                getline(ss, pass_word, ',');
                line.erase(remove(line.begin(), line.end(), ' '), line.end());
                line.erase(remove(line.begin(), line.end(), ','), line.end());
                pass_word.erase(remove(pass_word.begin(), pass_word.end(), ' '), pass_word.end());
                pass_word.erase(remove(pass_word.begin(), pass_word.end(), ','), pass_word.end());
                if (pass_word == passwordInput) {
                    info.push_back(line);
                    check = true;
                    break;
                }
            }
        }
    }
    if (check) {
        return true;
    } else {
        return false;
    }
}

void listBook(string file) {
    fstream inputFile("CSVs Files/Book/" + file, ios::in);
    if (inputFile.is_open()) {
        string line;
        while (getline(inputFile, line)) {
            cout << line << '\n';
        }
        cout << "\n";
    }
}

void search(string file, string userName, const string &type) {
    cout << "Please enter reserving book through: \n"
         << "1. BookID \n"
         << "2. Title \n";
    int choice = validNumbers(1, 2);
    if (choice == 1) {
        bool check = true;
        string BookID;
        cout << "Enter Book ID to find: ";
        getline(cin, BookID);

        fstream inputFile("CSVs Files/Book/" + file, ios::in);
        if (inputFile.is_open()) {
            bool isFirstLine = true;
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string bookId;

                if (isFirstLine) {
                    isFirstLine = false;
                    continue;
                }

                getline(ss, bookId, ',');
                bookId.erase(remove(bookId.begin(), bookId.end(), ' '), bookId.end());
                bookId.erase(remove(bookId.begin(), bookId.end(), ','), bookId.end());
                BookID.erase(remove(BookID.begin(), BookID.end(), ' '), BookID.end());
                BookID.erase(remove(BookID.begin(), BookID.end(), ','), BookID.end());

                if (BookID == bookId) {
                    check = false;
                    cout << "TextBook with " + BookID + " ID added to " + userName + ".csv " + "\n";
                    fstream outputFile("CSVs Files/" + type + "/" + userName + ".csv", ios::app);
                    outputFile << line << '\n';
                    continue;
                }
            }
        }
        inputFile.close();

        if (check) {
            cout << "TextBook with " + BookID + " title not found.";
        }
    }
    else if (choice == 2) {
        bool check = true;
        string Title;
        cout << "Enter Book Title to find: ";
        getline(cin, Title);

        fstream inputFile("CSVs Files/Book/" + file, ios::in);
        if (inputFile.is_open()) {
            bool isFirstLine = true;
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string bookId, title;

                if (isFirstLine) {
                    isFirstLine = false;
                    continue;
                }

                getline(ss, bookId, ',');
                getline(ss, title, ',');
                Title.erase(remove(Title.begin(), Title.end(), ' '), Title.end());
                Title.erase(remove(Title.begin(), Title.end(), ','), Title.end());
                title.erase(remove(title.begin(), title.end(), ' '), title.end());
                title.erase(remove(title.begin(), title.end(), ','), title.end());

                if (Title == title) {
                    check = false;
                    cout << "TextBook with " + title + " added to " + userName + ".csv " + "\n";
                    fstream outputFile("CSVs Files/" + type + "/" + userName + ".csv",ios::app);
                    outputFile << line << '\n';
                    continue;
                }
            }
        }
        inputFile.close();

        if (check) {
            cout << "TextBook with " + Title + " title not found.";
        }
    }
}

void RegularUsers::reserveBook(const string &userName, const string &type) {
    cout << "Please enter the type of book: \n"
         << "1. TextBook\n"
         << "2. MagazineBook\n"
         << "3. ReferenceBook\n";
    int choice = validNumbers(1, 3);
    if (choice == 1) {
        listBook("AddTextBook.csv");
        search("AddTextBook.csv", userName, type);
    } else if (choice == 2) {
        listBook("AddMagazine.csv");
        search("AddMagazine.csv", userName, type);
    } else if (choice == 3) {
        listBook("AddReferenceBook.csv");
        search("AddReferenceBook.csv", userName, type);
    }
}
