#pragma once
#include "include/Book_Management_Class.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <vector>
using namespace std;

/*
int validNumbers(int min, int max) {
    while (true) {
        string input;
        getline(cin, input);
        stringstream ss(input);
        int number;
        if (ss >> number && !(ss >> input)) {
            if (number >= min && number <= max)
                return number;
            else
                cout << "Number out of valid range. Try again: ";
        } else {
            cout << "Invalid input. Please enter a number: ";
        }
    }
}

string DateEditing() {
    bool check = true;
    int year, month, day;
    while (check) {
        string date;
        getline(cin, date);
        stringstream ss(date);
        if (!(ss >> year >> month >> day)) {
            cout << ("Invalid format. Please enter like this: YYYY MM DD\n");
            continue;
        } else if (month > 12 || month < 1) {
            cout << ("Invalid month. Please enter like a number between 1 to 12\n");
            continue;
        } else if (day > 30 || day < 1) {
            cout << ("Invalid day. Please enter like a number between 1 to 30\n");
            continue;
        }
        check = false;
    }
    stringstream formatted;
    formatted << setfill('0') << setw(4) << year << '/' << setw(2) << month << '/' << setw(2) << day;
    return formatted.str();
}

string trueOrFalseEditing() {
    bool check = true;
    while (check) {
        string result;
        getline(cin, result);
        result[0] = toupper(result[0]);
        for (int i = 1; i < result.length(); i++) {
            result[i] = tolower(result[i]);
        }
        if (result != "True" && result != "False") {
            cout << ("Invalid input. Please enter only True or False");
            continue;
        }
        if (result == "True") {
            return "True";
        } else
            return "False";
    }
}

string textEditing(){
    while (true) {
        string input;
        getline(cin, input);
        try {
            input = trySetText(input);
            return input;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

string numbersEditing(){
    while (true) {
        string input;
        getline(cin, input);
        try {
            input = trySetNumbers(input);
            return input;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}
*/

void Magazine::setCategory() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->category = trySetText(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void Magazine::setIssue() {
    while (true) {
        string input;
        getline(cin, input);
        try {
            this->issue = trySetNumbers(input);
            break;
        }
        catch (const InvalidInput &title) {
            cout << title.what() << '\n';
        }
    }
}

void Magazine::addBook() {
    Book::setBookID();
    cout << "Enter Book Title: ";
    setTitle();
    cout << "Enter Book Writer: ";
    setWriter();
    cout << "Enter Book Category: ";
    setCategory();
    cout << "Enter Book Publication Date: ";
    setPublicationDate();
    cout << "Enter Book Pages: ";
    setPages();
    cout << "Enter Book Situation: ";
    setSituation();
    cout << "Enter Book Issue: ";
    setIssue();

    fstream outputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
    bool empty = (outputFile.peek() == ifstream::traits_type::eof());
    outputFile.close();

    fstream outputFileAdd("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << left << setw(10) << "Book ID"
                          << setw(11) << "Title"
                          << setw(11) << "Writer"
                          << setw(15) << "Category"
                          << setw(20) << "PublicationDate"
                          << setw(10) << "Pages"
                          << setw(15) << "Situation"
                          << setw(12) << "Issue"
                          << setw(10) << "View"
                          << setw(10) << "Borrow" << '\n';
            outputFileAdd << string(120, '-') << '\n';
        }
        outputFileAdd << left << setw(10) << (to_string(bookID) + ",")
                      << setw(11) << (title + ",")
                      << setw(11) << (writer + ",")
                      << setw(15) << (category + ",")
                      << setw(20) << (publicationDate + ",")
                      << setw(10) << (pages + ",")
                      << setw(15) << ((situation ? "True" : "False") + string(","))
                      << setw(12) << (issue + ",")
                      << setw(10) << (to_string(view) + ",")
                      << setw(10) << (to_string(borrow) + ",")
                      << '\n';
        outputFileAdd.close();
    }

    cout << "Book added with below info : " << '\n';
    cout << left << setw(10) << "Book ID"
         << setw(11) << "Title"
         << setw(11) << "Writer"
         << setw(15) << "Category"
         << setw(20) << "PublicationDate"
         << setw(10) << "Pages"
         << setw(15) << "Situation"
         << setw(12) << "Issue"
         << setw(10) << "View"
         << setw(10) << "Borrow" << '\n';

    cout << string(120, '-') << '\n';

    cout << left << setw(10) << (to_string(bookID) + ",")
         << setw(11) << (title + ",")
         << setw(11) << (writer + ",")
         << setw(15) << (category + ",")
         << setw(20) << (publicationDate + ",")
         << setw(10) << (pages + ",")
         << setw(15) << ((situation ? "True" : "False") + string(","))
         << setw(12) << (issue + ",")
         << setw(10) << (to_string(view) + ",")
         << setw(10) << (to_string(borrow) + ",")
         << '\n';
}

void Magazine::deleteBook() {
    cout << "Please enter delete book through: \n"
         << "1. BookID \n"
         << "2. Title \n"
         << "3. Issue \n";
    int choice = validNumbers(1, 3);
    if (choice == 1) {
        bool check = true;
        string BookID;
        cout << "Enter Book ID to delete: ";
        getline(cin, BookID);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        fstream inputTempFile("Temp.csv", ios::app);
        if (inputFile.is_open() && inputTempFile.is_open()) {
            bool isFirstLine = true;
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string bookId;

                if (isFirstLine) {
                    inputTempFile << line << '\n';
                    isFirstLine = false;
                    continue;
                }

                getline(ss, bookId, ',');
                bookId.erase(remove(bookId.begin(), bookId.end(), ' '), bookId.end());
                bookId.erase(remove(bookId.begin(), bookId.end(), ','), bookId.end());
                BookID.erase(remove(BookID.begin(), BookID.end(), ' '), BookID.end());
                BookID.erase(remove(BookID.begin(), BookID.end(), ','), BookID.end());

                if (BookID == bookId) {
                    cout << "Book with " + BookID + " ID deleted.";
                    check = false;
                    continue;
                }
                inputTempFile << line << "\n";
            }
        }
        inputFile.close();
        inputTempFile.close();

        remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
        rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
        if (check) {
            cout << "Magazine with " + BookID + " title not found.";
        }
    } else if (choice == 2) {
        bool check = true;
        string Title;
        cout << "Enter Book Title to delete: ";
        getline(cin, Title);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        fstream inputTempFile("Temp.csv", ios::app);
        if (inputFile.is_open() && inputTempFile.is_open()) {
            bool isFirstLine = true;
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string bookId, title;

                if (isFirstLine) {
                    inputTempFile << line << '\n';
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
                    cout << "Magazine with " + Title + " title deleted.";
                    continue;
                }
                inputTempFile << line << "\n";
            }
        }
        inputFile.close();
        inputTempFile.close();

        remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
        rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
        if (check) {
            cout << "Magazine with " + Title + " title not found.";
        }
    } else if (choice == 3) {
        bool check = true;
        string Issue;
        cout << "Enter Book Issue to delete: ";
        getline(cin, Issue);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        fstream inputTempFile("Temp.csv", ios::app);
        if (inputFile.is_open() && inputTempFile.is_open()) {
            bool isFirstLine = true;
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string bookId, title, writer, category, publicationDate, pages, situation, issue, view, borrow;
                if (isFirstLine) {
                    inputTempFile << line << '\n';
                    isFirstLine = false;
                    continue;
                }

                getline(ss, bookId, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, publicationDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, issue, ',');
                getline(ss, view, ',');
                getline(ss, borrow, ',');
                issue.erase(remove(issue.begin(), issue.end(), ' '), issue.end());
                issue.erase(remove(issue.begin(), issue.end(), ','), issue.end());
                Issue.erase(remove(Issue.begin(), Issue.end(), ' '), Issue.end());
                Issue.erase(remove(Issue.begin(), Issue.end(), ','), Issue.end());

                if (Issue == issue) {
                    check = false;
                    cout << "Book with " + Issue + " issue deleted.";
                    continue;
                }
                inputTempFile << line << "\n";
            }
        }
        inputFile.close();
        inputTempFile.close();

        remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
        rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
        if (check) {
            cout << "Magazine with " + Issue + " issue not found.";
        }
    }
}

void Magazine::searchBook() {
    cout << "Please enter search book through: \n"
         << "1. BookID \n"
         << "2. title \n"
         << "3. Issue\n";
    int choice = validNumbers(1, 3);
    if (choice == 1) {
        bool check = true;
        string BookID;
        cout << "Enter Book ID to find: ";
        getline(cin, BookID);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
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
                    cout << "TextBook with " + BookID + " ID found.\n";
                    cout << line;
                    check = false;
                    continue;
                }
            }
        }
        inputFile.close();

        if (check) {
            cout << "TextBook with " + BookID + " title not found.";
        }
    } else if (choice == 2) {
        bool check = true;
        string Title;
        cout << "Enter Book Title to find: ";
        getline(cin, Title);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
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
                    cout << "TextBook with " + Title + " title found.\n";
                    cout << line;
                    continue;
                }
            }
        }
        inputFile.close();

        if (check) {
            cout << "TextBook with " + Title + " title not found.";
        }
    } else if (choice == 3) {
        bool check = true;
        string Issue;
        cout << "Enter Book Issue to find: ";
        getline(cin, Issue);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        if (inputFile.is_open()) {
            bool isFirstLine = true;
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string bookId, title, writer, category, publicationDate, pages, situation, issue, view, borrow;
                if (isFirstLine) {
                    isFirstLine = false;
                    continue;
                }

                getline(ss, bookId, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, publicationDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, issue, ',');
                getline(ss, view, ',');
                getline(ss, borrow, ',');
                issue.erase(remove(issue.begin(), issue.end(), ' '), issue.end());
                issue.erase(remove(issue.begin(), issue.end(), ','), issue.end());
                Issue.erase(remove(Issue.begin(), Issue.end(), ' '), Issue.end());
                Issue.erase(remove(Issue.begin(), Issue.end(), ','), Issue.end());

                if (Issue == issue) {
                    check = false;
                    cout << "Book with " + Issue + " issue found.\n";
                    cout << line;
                    continue;
                }
            }
        }
        inputFile.close();

        if (check) {
            cout << "Magazine with " + Issue + " issue not found.";
        }
    }
}

void Magazine::sortBook() {
    cout << "Sort books by:\n"
         << "1. Title\n"
         << "2. Writer\n"
         << "3. Publication Date (descending)\n";
    int choice = validNumbers(1, 3);

    vector<string> records;
    fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
    if (!inputFile.is_open()) return;

    string header, separatorLine, line;
    int lineCount = 0;

    while (getline(inputFile, line)) {
        if (lineCount == 0) {
            header = line;
            lineCount++;
            continue;
        }
        if (lineCount == 1) {
            separatorLine = line;
            lineCount++;
            continue;
        }
        if (!line.empty())
            records.push_back(line);
    }
    inputFile.close();

    auto getField = [](const string &record, int index) -> string {
        stringstream ss(record);
        string field;
        for (int i = 0; i <= index; ++i) {
            getline(ss, field, ',');
        }
        field.erase(0, field.find_first_not_of(" \t"));
        field.erase(field.find_last_not_of(" \t") + 1);
        return field;
    };

    if (choice == 1) {
        sort(records.begin(), records.end(), [&](const string &a, const string &b) {
            return getField(a, 1) < getField(b, 1);
        });
    } else if (choice == 2) {
        sort(records.begin(), records.end(), [&](const string &a, const string &b) {
            return getField(a, 2) < getField(b, 2);
        });
    } else if (choice == 3) {
        sort(records.begin(), records.end(), [&](const string &a, const string &b) {
            string dateA = getField(a, 4);
            string dateB = getField(b, 4);

            dateA.erase(remove(dateA.begin(), dateA.end(), '/'), dateA.end());
            dateB.erase(remove(dateB.begin(), dateB.end(), '/'), dateB.end());

            return dateA > dateB;
        });
    }

    fstream outputFile("Temp.csv", ios::out | ios::trunc);
    if (!outputFile.is_open()) return;

    outputFile << header << '\n';
    outputFile << separatorLine << '\n';
    for (const string &rec: records) {
        outputFile << rec << '\n';
    }
    outputFile.close();

    remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
    rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
}

void Magazine::editBook() {
    cout << "Please enter edit book element: \n"
         << "1. title \n"
         << "2. Writer \n"
         << "3. PublicationDate\n"
         << "4. Pages\n"
         << "5. Situation\n"
         << "6. Issue\n";
    int choice = validNumbers(1, 6);
    if (choice == 1) {
        cout << "Enter the old element: ";
        string oldElement;
        getline(cin, oldElement);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        if (inputFile.is_open()) {
            bool found = false;
            vector<string> lines;
            string line, bookID, title;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, bookID, ',');
                getline(ss, title, ',');
                title.erase(remove(title.begin(), title.end(), ' '), title.end());
                title.erase(remove(title.begin(), title.end(), ','), title.end());
                if (!found && title == oldElement) {
                    cout << "Found. Please enter the new element: ";
                    string newElement = textEditing();
                    int position = line.find(oldElement);
                    if (position != string::npos) {
                        line.replace(position, oldElement.length(), newElement);
                    }
                    found = true;
                }
                lines.push_back(line);
            }

            inputFile.close();
            if (!found) {
                cout << "title not found.\n";
                return;
            }

            fstream outputFile("Temp.csv", ios::out | ios::trunc);
            for (const string &l: lines) {
                outputFile << l << '\n';
            }
            outputFile.close();
            remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
            cout << "title updated successfully.\n";
        }
    }
    else if (choice == 2) {
        cout << "Enter the old element: ";
        string oldElement;
        getline(cin, oldElement);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        if (inputFile.is_open()) {
            bool found = false;
            vector<string> lines;
            string line, bookID, title, writer;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, bookID, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                writer.erase(remove(writer.begin(), writer.end(), ' '), writer.end());
                writer.erase(remove(writer.begin(), writer.end(), ','), writer.end());
                if (!found && writer == oldElement) {
                    cout << "Found. Please enter the new element: ";
                    string newElement = textEditing();
                    int position = line.find(oldElement);
                    if (position != string::npos) {
                        line.replace(position, oldElement.length(), newElement);
                    }
                    found = true;
                }
                lines.push_back(line);
            }

            inputFile.close();
            if (!found) {
                cout << "writer not found.\n";
                return;
            }

            fstream outputFile("Temp.csv", ios::out | ios::trunc);
            for (const string &l: lines) {
                outputFile << l << '\n';
            }
            outputFile.close();
            remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
            cout << "writer updated successfully.\n";
        }
    }
    else if (choice == 3) {
        cout << "Please enter the element: ";
        string oldElement;
        oldElement = DateEditing();
        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        if (inputFile.is_open()) {
            bool found = false;
            vector<string> lines;
            string line, bookID, title, writer, category, publicationDate;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, bookID, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, publicationDate, ',');
                publicationDate.erase(remove(publicationDate.begin(), publicationDate.end(), ' '),
                                      publicationDate.end());
                publicationDate.erase(remove(publicationDate.begin(), publicationDate.end(), ','),
                                      publicationDate.end());
                if (!found && publicationDate == oldElement) {
                    cout << "Found. Please enter the new element: ";
                    string newElement = DateEditing();
                    int position = line.find(oldElement);
                    if (position != string::npos) {
                        line.replace(position, oldElement.length(), newElement);
                    }
                    found = true;
                }
                lines.push_back(line);
            }

            inputFile.close();
            if (!found) {
                cout << "publicationDate not found.\n";
                return;
            }

            fstream outputFile("Temp.csv", ios::out | ios::trunc);
            for (const string &l: lines) {
                outputFile << l << '\n';
            }
            outputFile.close();
            remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
            cout << "publicationDate updated successfully.\n";
        }
    }
    else if (choice == 4) {
        cout << "Enter the old element: ";
        string oldElement;
        getline(cin, oldElement);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        if (inputFile.is_open()) {
            bool found = false;
            vector<string> lines;
            string line, bookID, title, writer, category, publicationDate, pages;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, bookID, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, publicationDate, ',');
                getline(ss, pages, ',');
                pages.erase(remove(pages.begin(), pages.end(), ' '), pages.end());
                pages.erase(remove(pages.begin(), pages.end(), ','), pages.end());
                if (!found && pages == oldElement) {
                    cout << "Found. Please enter the new element: ";
                    string newElement = numbersEditing();
                    int position = line.find(oldElement);
                    if (position != string::npos) {
                        line.replace(position, oldElement.length(), newElement);
                    }
                    found = true;
                }
                lines.push_back(line);
            }

            inputFile.close();
            if (!found) {
                cout << "pages not found.\n";
                return;
            }

            fstream outputFile("Temp.csv", ios::out | ios::trunc);
            for (const string &l: lines) {
                outputFile << l << '\n';
            }
            outputFile.close();
            remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
            cout << "pages updated successfully.\n";
        }
    }
    else if (choice == 5) {
        cout << "Enter the old element: ";
        string oldElement;
        oldElement = trueOrFalseEditing();

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        if (inputFile.is_open()) {
            bool found = false;
            vector<string> lines;
            string line, bookID, title, writer, category, publicationDate, pages, situation;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, bookID, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, publicationDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                situation.erase(remove(situation.begin(), situation.end(), ' '), situation.end());
                situation.erase(remove(situation.begin(), situation.end(), ','), situation.end());
                if (!found && situation == oldElement) {
                    cout << "Found. Please enter the new element: ";
                    string newElement;
                    newElement = trueOrFalseEditing();
                    int position = line.find(oldElement);
                    if (position != string::npos) {
                        line.replace(position, oldElement.length(), newElement);
                    }
                    found = true;
                }
                lines.push_back(line);
            }

            inputFile.close();
            if (!found) {
                cout << "situation not found.\n";
                return;
            }

            fstream outputFile("Temp.csv", ios::out | ios::trunc);
            for (const string &l: lines) {
                outputFile << l << '\n';
            }
            outputFile.close();
            remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
            cout << "situation updated successfully.\n";
        }
    }
    else if (choice == 6) {
        cout << "Enter the old element: ";
        string oldElement;
        getline(cin, oldElement);

        fstream inputFile("Library Management System/CSVs Files/Book/AddMagazine.csv", ios::in);
        if (inputFile.is_open()) {
            bool found = false;
            vector<string> lines;
            string line, bookID, title, writer, category, publicationDate, pages, situation, issue;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, bookID, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, publicationDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, issue, ',');
                issue.erase(remove(issue.begin(), issue.end(), ' '), issue.end());
                issue.erase(remove(issue.begin(), issue.end(), ','), issue.end());
                if (!found && issue == oldElement) {
                    cout << "Found. Please enter the new element: ";
                    string newElement = numbersEditing();
                    int position = line.find(oldElement);
                    if (position != string::npos) {
                        line.replace(position, oldElement.length(), newElement);
                    }
                    found = true;
                }
                lines.push_back(line);
            }

            inputFile.close();
            if (!found) {
                cout << "issue not found.\n";
                return;
            }

            fstream outputFile("Temp.csv", ios::out | ios::trunc);
            for (const string &l: lines) {
                outputFile << l << '\n';
            }
            outputFile.close();
            remove("Library Management System/CSVs Files/Book/AddMagazine.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddMagazine.csv");
            cout << "issue updated successfully.\n";
        }
    }
}
