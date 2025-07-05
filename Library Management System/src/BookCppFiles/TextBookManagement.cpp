#include "include/Book_Management_Class.hpp"
#include "Mainwindow_Class.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <vector>
#include <QLineEdit>
#include <QHeaderView>
using namespace std;

string cleanString(const string &s);

void TextBook::setLevel(const string& input) { this->level = input; }

void TextBook::setMajor(const string& input) { this->major = input; }

bool TextBook::addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_level, const string& p_major) {
    Book::setBookID();
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setLevel(p_level);
    setMajor(p_major);

    fstream inputFile("CSVs Files/Book/AddTextBook.csv", ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddTextBook.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Situation,Level,Major,View,Borrow\n";
            outputFileAdd << string(140, '-') << '\n';
        }

        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << level << ","
                      << major << ","
                      << to_string(view) << ","
                      << to_string(borrow) << "\n";

        outputFileAdd.close();
    }  else {
        return false;
    }

    string IDFilePath = "CSVs Files/Book/BIDs/" + bookID + ".csv";
    fstream outputFileIndividual(IDFilePath, ios::out);

    if (outputFileIndividual.is_open()) {
        outputFileIndividual << "TextBook,"
                             << bookID << ","
                             << title << ","
                             << writer << ","
                             << category << ","
                             << (publicationDate + ",")
                             << pages << ","
                             << "\n";

        outputFileIndividual << string(140, '-') << '\n';

        outputFileIndividual.close();
    } else {
        return false;
    }
return true;
}

bool TextBook::search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_Major, QLineEdit *P_PDate, QLineEdit *P_Pages,QLineEdit *P_Level, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow) {

    bool pass = false;

    std::fstream inputFile_TB("CSVs Files/Book/AddTextBook.csv", std::ios::in);
    if (inputFile_TB.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_TB, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation,level, major,view, borrow;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, level,',' );
            getline(ss, major,',' );
            getline(ss, view,',' );
            getline(ss, borrow,',' );

            if (cleanString(BID) == cleanString(id)) {
                pass = true;
                P_BID->setText(QString::fromStdString(cleanString(id)));
                P_Title->setText(QString::fromStdString(cleanString(title)));
                P_Writer->setText(QString::fromStdString(cleanString(writer)));
                P_Category->setText(QString::fromStdString(cleanString(category)));
                P_Major->setText(QString::fromStdString(cleanString(major)));
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Level->setText(QString::fromStdString(cleanString(level)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));
                P_View->setText(QString::fromStdString(cleanString(view)));
                P_Borrow->setText(QString::fromStdString(cleanString(borrow)));
            }
        }
        inputFile_TB.close();
    }

    return pass;
}

void TextBook::searchBook(const string &input, QTableWidget *tableWidget_TB) {
    tableWidget_TB->setColumnCount(9);
    QStringList headers;
    headers << "ID" << "Title" << "Writer" << "Category" << "Published"
            << "Pages" << "Situation" << "Level" << "Major";

    tableWidget_TB->setHorizontalHeaderLabels(headers);
    tableWidget_TB->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    std::fstream inputFile_TB("CSVs Files/Book/AddTextBook.csv", std::ios::in);
    if (inputFile_TB.is_open()) {
        bool isFirstLine = true;
        std::string line;
        while (getline(inputFile_TB, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            std::stringstream ss(line);
            std::string id, title, writer, category, published, pages, situation, level, major;
            getline(ss, id, ',');         // Column 0: ID
            getline(ss, title, ',');       // Column 1: Title
            getline(ss, writer, ',');      // Column 2: Writer
            getline(ss, category, ',');    // Column 3: Category
            getline(ss, published, ',');   // Column 4: Published
            getline(ss, pages, ',');       // Column 5: Pages
            getline(ss, situation, ',');   // Column 6: Situation
            getline(ss, level, ',');       // Column 7: Level
            getline(ss, major, ',');       // Column 8: Major

            if (cleanString(input) == cleanString(title)) {
                int row = tableWidget_TB->rowCount();
                tableWidget_TB->insertRow(row);
                tableWidget_TB->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget_TB->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget_TB->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget_TB->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget_TB->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget_TB->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                tableWidget_TB->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget_TB->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(level))));
                tableWidget_TB->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(major))));
            }
        }
        inputFile_TB.close();
    }
}

bool TextBook::editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_level, const string& p_major, const string& p_view, const string& p_borrow) {
    bool deletion_succeeded = Book::deleteBook(BookID, "1");
    if (!deletion_succeeded) { return false; }
    setBookIDManual(BookID);
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setLevel(p_level);
    setMajor(p_major);
    setView(p_view);
    setBorrow(p_borrow);

    fstream inputFile("CSVs Files/Book/AddTextBook.csv", ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd("CSVs Files/Book/AddTextBook.csv", ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Situation,Level,Major,View,Borrow\n";
            outputFileAdd << string(117, '-') << '\n';
        }

        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << level << ","
                      << major << ","
                      << to_string(view) << ","
                      << to_string(borrow) << "\n";

        outputFileAdd.close();
        return true;
    } else {
        return false;
    }
}


/*void TextBook::sortBook() {
    cout << "Sort books by:\n"
         << "1. Title\n"
         << "2. Writer\n"
         << "3. Publication Date (descending)\n";
    int choice = validNumbers(1, 3);

    vector<string> records;
    fstream inputFile("Library Management System/CSVs Files/Book/AddTextBook.csv", ios::in);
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

    remove("Library Management System/CSVs Files/Book/AddTextBook.csv");
    rename("Temp.csv", "Library Management System/CSVs Files/Book/AddTextBook.csv");
}

void TextBook::editBook() {
    int a;
    cout << "Please enter edit book element: \n"
         << "1. title \n"
         << "2. Writer \n"
         << "3. PublicationDate\n"
         << "4. Pages\n"
         << "5. Situation\n"
         << "6. Level\n"
         << "7. Major\n";
    int choice = validNumbers(1, 7);
    if (choice == 1) {
        cout << "Enter the old element: ";
        string oldElement;
        getline(cin, oldElement);

        fstream inputFile("Library Management System/CSVs Files/Book/AddTextBook.csv", ios::in);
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
            remove("Library Management System/CSVs Files/Book/AddTextBook.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddTextBook.csv");
            cout << "title updated successfully.\n";
        }
    }
    else if (choice == 2) {
        cout << "Enter the old element: ";
        string oldElement;
        getline(cin, oldElement);

        fstream inputFile("Library Management System/CSVs Files/Book/AddTextBook.csv", ios::in);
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
            remove("Library Management System/CSVs Files/Book/AddTextBook.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddTextBook.csv");
            cout << "writer updated successfully.\n";
        }
    }
    else if (choice == 3) {
        cout << "Please enter the element: ";
        string oldElement;
        oldElement = DateEditing();
        fstream inputFile("Library Management System/CSVs Files/Book/AddTextBook.csv", ios::in);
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
            remove("Library Management System/CSVs Files/Book/AddTextBook.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddTextBook.csv");
            cout << "publicationDate updated successfully.\n";
        }
    }
    else if (choice == 4) {
        cout << "Enter the old element: ";
        string oldElement;
        getline(cin, oldElement);

        fstream inputFile("Library Management System/CSVs Files/Book/AddTextBook.csv", ios::in);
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
            remove("Library Management System/CSVs Files/Book/AddTextBook.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddTextBook.csv");
            cout << "pages updated successfully.\n";
        }
    }
    else if (choice == 5) {
        cout << "Enter the old element: ";
        string oldElement;
        oldElement = trueOrFalseEditing();

        fstream inputFile("Library Management System/CSVs Files/Book/AddTextBook.csv", ios::in);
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
            remove("Library Management System/CSVs Files/Book/AddTextBook.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddTextBook.csv");
            cout << "situation updated successfully.\n";
        }
    }
    else if (choice == 6) {
        cout << "Enter the old element: ";
        string oldElement;
        getline(cin, oldElement);

        fstream inputFile("Library Management System/CSVs Files/Book/AddTextBook.csv", ios::in);
        if (inputFile.is_open()) {
            bool found = false;
            vector<string> lines;
            string line, bookID, title, writer, category, publicationDate, pages, situation, level;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, bookID, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, publicationDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, level, ',');
                level.erase(remove(level.begin(), level.end(), ' '), level.end());
                level.erase(remove(level.begin(), level.end(), ','), level.end());
                if (!found && level == oldElement) {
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
                cout << "level not found.\n";
                return;
            }

            fstream outputFile("Temp.csv", ios::out | ios::trunc);
            for (const string &l: lines) {
                outputFile << l << '\n';
            }
            outputFile.close();
            remove("Library Management System/CSVs Files/Book/AddTextBook.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddTextBook.csv");
            cout << "level updated successfully.\n";
        }
    }
    else if (choice == 7) {
        cout << "Enter the old element: ";
        string oldElement;
        getline(cin, oldElement);

        fstream inputFile("Library Management System/CSVs Files/Book/AddTextBook.csv", ios::in);
        if (inputFile.is_open()) {
            bool found = false;
            vector<string> lines;
            string line, bookID, title, writer, category, publicationDate, pages, situation, level, major;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                getline(ss, bookID, ',');
                getline(ss, title, ',');
                getline(ss, writer, ',');
                getline(ss, category, ',');
                getline(ss, publicationDate, ',');
                getline(ss, pages, ',');
                getline(ss, situation, ',');
                getline(ss, level, ',');
                getline(ss, major, ',');
                major.erase(remove(major.begin(), major.end(), ' '), major.end());
                major.erase(remove(major.begin(), major.end(), ','), major.end());
                if (!found && major == oldElement) {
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
                cout << "levmajorel not found.\n";
                return;
            }

            fstream outputFile("Temp.csv", ios::out | ios::trunc);
            for (const string &l: lines) {
                outputFile << l << '\n';
            }
            outputFile.close();
            remove("Library Management System/CSVs Files/Book/AddTextBook.csv");
            rename("Temp.csv", "Library Management System/CSVs Files/Book/AddTextBook.csv");
            cout << "major updated successfully.\n";
        }
    }
}*/
