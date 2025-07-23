#include "include/Book_Management_Class.hpp"
#include "include/Log_And_Validation_Class.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <vector>
#include <QLineEdit>
#include <QHeaderView>
#include <QSettings>
using namespace std;

string cleanString(const string &s);

const string getRate(const string& p_sum, const string& p_count);

bool containsCaseInsensitive(const string& t_title, const string& search);

/* -------------------------------------------------------------------------------------------------------*/
// Text Book
void TextBook::setMajor(const string& input) { this->major = input; }

///complete
bool TextBook::addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_major) {
    Book::setBookID();
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setMajor(p_major);
    setSum(5);
    setCount(1);

    Logger::getInstance().log(INFO, "BookManagement", "Adding new TextBook '" + title + "' with generated ID: " + bookID);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string textBookFilePath = settings.value("Paths/Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv").toString().toStdString();
    string IDPath = settings.value("Paths/BookIDs", "CSVs Files/Book/BIDs/").toString().toStdString();

    fstream inputFile(textBookFilePath, ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd(textBookFilePath, ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Situation,Major,View,Borrow,Sum,Count\n";
            outputFileAdd << string(140, '-') << '\n';
        }

        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << major << ","
                      << to_string(view) << ","
                      << to_string(borrow) << ","
                      << to_string(sum) << ","
                      << to_string(count) << "\n";

        outputFileAdd.close();
        Logger::getInstance().log(DEBUG, "BookManagement", "Successfully wrote new book " + bookID + " to main textbook file.");
    } else {
        Logger::getInstance().log(CRITICAL, "BookManagement", "Failed to open textbook data file for writing. Path: " + textBookFilePath);
        return false;
    }

    string IDFilePath = IDPath + bookID + ".csv";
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
        Logger::getInstance().log(DEBUG, "BookManagement", "Successfully created reservation file for book " + bookID);
    } else {
        Logger::getInstance().log(ERROR, "BookManagement", "Failed to create individual reservation file for book " + bookID + " at path: " + IDFilePath);
        return false;
    }
    return true;
}

///complete
bool TextBook::search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_Major, QLineEdit *P_PDate, QLineEdit *P_Pages, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow, QLabel *P_Sum, QLabel *P_Count) {
    Logger::getInstance().log(INFO, "BookEdit", "Searching for TextBook with ID '" + BID + "' to edit.");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/Book_TextBook_File").toString().toStdString();

    bool pass = false;

    fstream inputFile_TB(filePath, ios::in);
    if (inputFile_TB.is_open()) {
        string line;
        getline(inputFile_TB, line);
        getline(inputFile_TB, line);
        while (getline(inputFile_TB, line)) {

            stringstream ss(line);
            string id, title, writer, category, published, pages, situation, major, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, major,',' );
            getline(ss, view,',' );
            getline(ss, borrow,',' );
            getline(ss, sum,',' );
            getline(ss, count,',' );

            if (cleanString(BID) == cleanString(id)) {
                pass = true;
                Logger::getInstance().log(DEBUG, "BookEdit", "Found Text book " + BID + ". Populating UI for edit.");

                P_BID->setText(QString::fromStdString(cleanString(id)));
                P_Title->setText(QString::fromStdString(cleanString(title)));
                P_Writer->setText(QString::fromStdString(cleanString(writer)));
                P_Category->setText(QString::fromStdString(cleanString(category)));
                P_Major->setText(QString::fromStdString(cleanString(major)));
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));
                P_View->setText(QString::fromStdString(cleanString(view)));
                P_Borrow->setText(QString::fromStdString(cleanString(borrow)));
                P_Sum->setText(QString::fromStdString(cleanString(sum)));
                P_Count->setText(QString::fromStdString(cleanString(count)));
                break;
            }
        }
        inputFile_TB.close();
    } else {
        Logger::getInstance().log(CRITICAL, "BookEdit", "Failed to open textbook data file: " + filePath);
        return false;
    }

    if (!pass) {
        Logger::getInstance().log(WARNING, "BookEdit", "Book with ID '" + BID + "' not found for editing.");
    }
    return pass;
}

///complete
void TextBook::searchBook(const string &input, QTableWidget *tableWidget_TB) {
    int foundCount = 0;
    Logger::getInstance().log(INFO, "BookSearch", "Searching for TextBooks with title containing: '" + input + "'");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv").toString().toStdString();

    tableWidget_TB->setColumnCount(9);
    QStringList headers;
    headers << "ID" << "Title" << "Writer" << "Category" << "Published"
            << "Pages" << "Situation" << "Major" << "Rating";

    tableWidget_TB->setHorizontalHeaderLabels(headers);
    tableWidget_TB->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    tableWidget_TB->setRowCount(0);
    fstream inputFile_TB(filePath, ios::in);
    if (inputFile_TB.is_open()) {
        string line;
        getline(inputFile_TB, line);
        getline(inputFile_TB, line);
        while (getline(inputFile_TB, line)) {

            stringstream ss(line);
            string id, title, writer, category, published, pages, situation, major, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, major, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            if (containsCaseInsensitive(cleanString(title), input)) {
                foundCount++;
                string rate = getRate(sum, count);
                rate += "  ⭐";

                int row = tableWidget_TB->rowCount();
                tableWidget_TB->insertRow(row);
                tableWidget_TB->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget_TB->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget_TB->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget_TB->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget_TB->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget_TB->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                tableWidget_TB->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget_TB->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(major))));
                tableWidget_TB->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile_TB.close();
    } else {
        Logger::getInstance().log(CRITICAL, "BookSearch", "Failed to open textbook data file: " + filePath);
        return;
    }
    Logger::getInstance().log(DEBUG, "BookSearch", "TextBook search found " + to_string(foundCount) + " results.");
}

///complete
bool TextBook::editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_major, const string& p_view, const string& p_borrow, const string& p_sum, const string& p_count) {
    Logger::getInstance().log(INFO, "BookEdit", "Saving changes for TextBook ID: " + BookID);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv").toString().toStdString();

    vector<string> lines;
    string line;
    bool bookFound = false;

    fstream inputFile(filePath, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookEdit", "Failed to open textbook data file for editing: " + filePath);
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

        if (cleanString(currentId) == cleanString(BookID)) {
            bookFound = true;

            stringstream updatedLine;
            updatedLine << BookID << "," << p_title << "," << p_writer << "," << p_category << ","
                        << p_pDate << "," << p_pages << "," << (p_situation ? "YES" : "NO") << "," << p_major << ","
                        << p_view << "," << p_borrow << "," << p_sum << "," << p_count;

            lines[i] = updatedLine.str();
            break;
        }
    }

    if (!bookFound) {
        Logger::getInstance().log(ERROR, "BookEdit", "Could not save changes. Book ID " + BookID + " not found in file.");
        return false;
    }

    ofstream outputFile(filePath, ios::out | ios::trunc);
    if (!outputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookEdit", "Could not open textbook data file for writing changes.");
        return false;
    }
    for (const auto& l : lines) {
        outputFile << l << endl;
    }
    outputFile.close();

    Logger::getInstance().log(INFO, "BookEdit", "Successfully saved changes for book " + BookID);
    return true;
}

/* -------------------------------------------------------------------------------------------------------*/
// Magazine
void Magazine::setIssue(const string& input) { this->issue = input; }

///complete
bool Magazine::addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& i_issue) {
    Book::setBookID();
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setIssue(i_issue);
    setSum(5);
    setCount(1);

    Logger::getInstance().log(INFO, "BookManagement", "Adding new Magazine '" + title + "' with generated ID: " + bookID);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string magazineFilePath = settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString();
    string IDPath = settings.value("Paths/BookIDs", "CSVs Files/Book/BIDs/").toString().toStdString();

    fstream inputFile(magazineFilePath, ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd(magazineFilePath, ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Available,Issue,View,Borrow,Sum,Count\n";
            outputFileAdd << string(130, '-') << '\n';
        }
        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << issue << ","
                      << to_string(view) << ","
                      << to_string(borrow) << ","
                      << to_string(sum) << ","
                      << to_string(count) << "\n";
        outputFileAdd.close();
        Logger::getInstance().log(DEBUG, "BookManagement", "Successfully wrote new magazine " + bookID + " to main magazine file.");
    } else {
        Logger::getInstance().log(CRITICAL, "BookManagement", "Failed to open magazine data file for writing. Path: " + magazineFilePath);
        return false;
    }

    string IDFilePath = IDPath + bookID + ".csv";
    fstream outputFileIndividual(IDFilePath, ios::out);
    if (outputFileIndividual.is_open()) {
        outputFileIndividual << "Magazine"
                             << bookID << ","
                             << title << ","
                             << writer << ","
                             << category << ","
                             << (publicationDate + ",")
                             << pages << "\n";
        outputFileIndividual << string(96, '-') << '\n';
        outputFileIndividual.close();

        Logger::getInstance().log(DEBUG, "BookManagement", "Successfully created reservation file for magazine " + bookID);
    } else {
        Logger::getInstance().log(ERROR, "BookManagement", "Failed to create individual reservation file for magazine " + bookID + " at path: " + IDFilePath);
        return false;
    }
    return true;
}

///complete
void Magazine::searchBook(const string& input, QTableWidget *tableWidget_M) {
    int foundCount = 0;
    Logger::getInstance().log(INFO, "BookSearch", "Searching for Magazines with title containing: '" + input + "'");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString();

    tableWidget_M->setColumnCount(9);
    QStringList headers_M;
    headers_M << "ID" << "Title" << "Writer" << "Category" << "Published"
              << "Pages" << "Available" << "Issue" << "Rating";

    tableWidget_M->setHorizontalHeaderLabels(headers_M);
    tableWidget_M->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    tableWidget_M->setRowCount(0);
    fstream inputFile_M(filePath, ios::in);
    if (inputFile_M.is_open()) {
        string line;
        getline(inputFile_M, line);
        getline(inputFile_M, line);
        while (getline(inputFile_M, line)) {

            stringstream ss(line);
            string id, title, writer, category, published, pages, situation, issue, view, borrow, count, sum;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, issue, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            if (containsCaseInsensitive(title, input)) {
                foundCount++;
                string rate = getRate(sum, count);
                rate += "  ⭐";

                int row = tableWidget_M->rowCount();
                tableWidget_M->insertRow(row);
                tableWidget_M->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget_M->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget_M->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget_M->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget_M->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget_M->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                tableWidget_M->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget_M->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(issue))));
                tableWidget_M->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile_M.close();
    } else {
        Logger::getInstance().log(CRITICAL, "BookSearch", "Failed to open magazine data file: " + filePath);
        return;
    }
    Logger::getInstance().log(DEBUG, "BookSearch", "Magazine search found " + to_string(foundCount) + " results.");
}

///complete
bool Magazine::search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_PDate, QLineEdit *P_Pages,QLineEdit *P_Issue, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow, QLabel *P_Sum, QLabel *P_Count) {

    Logger::getInstance().log(INFO, "BookEdit", "Searching for Magazine with ID '" + BID + "' to edit.");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString();

    bool pass = false;
    fstream inputFile_M(filePath, ios::in);
    if (inputFile_M.is_open()) {
        string line;
        getline(inputFile_M, line);
        getline(inputFile_M, line);
        while (getline(inputFile_M, line)) {

            stringstream ss(line);
            string id, title, writer, category, published, pages, situation, issue, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, issue,',' );
            getline(ss, view,',' );
            getline(ss, borrow,',' );
            getline(ss, sum,',' );
            getline(ss, count,',' );

            if (cleanString(BID) == cleanString(id)) {
                pass = true;
                Logger::getInstance().log(DEBUG, "BookEdit", "Found Magazine " + BID + ". Populating UI for edit.");

                P_BID->setText(QString::fromStdString(cleanString(id)));
                P_Title->setText(QString::fromStdString(cleanString(title)));
                P_Writer->setText(QString::fromStdString(cleanString(writer)));
                P_Category->setText(QString::fromStdString(cleanString(category)));
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Issue->setText(QString::fromStdString(cleanString(issue)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));
                P_View->setText(QString::fromStdString(cleanString(view)));
                P_Borrow->setText(QString::fromStdString(cleanString(borrow)));
                P_Sum->setText(QString::fromStdString(cleanString(sum)));
                P_Count->setText(QString::fromStdString(cleanString(count)));
                break;
            }
        }
        inputFile_M.close();
    } else {
        Logger::getInstance().log(CRITICAL, "BookEdit", "Failed to open magazine data file: " + filePath);
        return false;
    }
    if (!pass) {
        Logger::getInstance().log(WARNING, "BookEdit", "Magazine with ID '" + BID + "' not found for editing.");
    }
    return pass;
}

///complete
bool Magazine::editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_issue, const string& p_view, const string& p_borrow, const string& p_sum, const string& p_count) {
    Logger::getInstance().log(INFO, "BookEdit", "Saving changes for Magazine ID: " + BookID);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString();

    vector<string> lines;
    string line;
    bool bookFound = false;

    fstream inputFile(filePath, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookEdit", "Failed to open magazine data file for editing: " + filePath);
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

        if (cleanString(currentId) == cleanString(BookID)) {
            bookFound = true;
            stringstream updatedLine;
            updatedLine << BookID << "," << p_title << "," << p_writer << "," << p_category << ","
                        << p_pDate << "," << p_pages << "," << (p_situation ? "YES" : "NO") << "," << p_issue << ","
                        << p_view << "," << p_borrow << "," << p_sum << "," << p_count;

            lines[i] = updatedLine.str();
            break;
        }
    }

    if (!bookFound) {
        Logger::getInstance().log(ERROR, "BookEdit", "Could not save changes. Magazine ID " + BookID + " not found in file.");
        return false;
    }

    ofstream outputFile(filePath, ios::out | ios::trunc);
    if (!outputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookEdit", "Could not open magazine data file for writing changes.");
        return false;
    }
    for (const auto& l : lines) {
        outputFile << l << endl;
    }
    outputFile.close();

    Logger::getInstance().log(INFO, "BookEdit", "Successfully saved changes for magazine " + BookID);
    return true;
}

/* -------------------------------------------------------------------------------------------------------*/
// Reference Book
///complete
bool ReferenceBook::addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation) {
    Book::setBookID();
    setTitle(p_title);
    setWriter(p_writer);
    setCategory(p_category);
    setPublicationDate(p_pDate);
    setPages(p_pages);
    setSituation(p_situation);
    setSum(5);
    setCount(1);

    Logger::getInstance().log(INFO, "BookManagement", "Adding new Reference Book '" + title + "' with generated ID: " + bookID);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string referenceBookFilePath = settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString();


    fstream inputFile(referenceBookFilePath, ios::in);
    bool empty = (inputFile.peek() == ifstream::traits_type::eof());
    inputFile.close();

    fstream outputFileAdd(referenceBookFilePath, ios::app);
    if (outputFileAdd.is_open()) {
        if (empty) {
            outputFileAdd << "Book ID,Title,Writer,Category,PublicationDate,Pages,Available,View,Borrow,Sum,Count\n";
            outputFileAdd << string(116, '-') << '\n';
        }
        outputFileAdd << bookID << ","
                      << title << ","
                      << writer << ","
                      << category << ","
                      << (publicationDate + ",")
                      << pages << ","
                      << (situation ? "YES" : "NO") << ","
                      << to_string(view) << ","
                      << to_string(borrow) << ","
                      << to_string(sum) << ","
                      << to_string(count) << "\n";
        outputFileAdd.close();

        Logger::getInstance().log(DEBUG, "BookManagement", "Successfully wrote new reference book " + bookID + " to main file.");
        return true;
    } else {
        Logger::getInstance().log(CRITICAL, "BookManagement", "Failed to open reference book data file for writing. Path: " + referenceBookFilePath);
        return false;
    }
}

///complete
bool ReferenceBook::search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_PDate, QLineEdit *P_Pages, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow, QLabel *P_Sum, QLabel *P_Count) {
    Logger::getInstance().log(INFO, "BookEdit", "Searching for Reference Book with ID '" + BID + "' to edit.");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString();

    bool pass = false;
    fstream inputFile_R(filePath, std::ios::in);
    if (inputFile_R.is_open()) {
        string line;
        getline(inputFile_R, line);
        getline(inputFile_R, line);
        while (getline(inputFile_R, line)) {
            stringstream ss(line);
            string id, title, writer, category, published, pages, situation, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, view,',' );
            getline(ss, borrow,',' );
            getline(ss, sum,',' );
            getline(ss, count,',' );

            if (cleanString(BID) == cleanString(id)) {
                pass = true;
                Logger::getInstance().log(DEBUG, "BookEdit", "Found reference book " + BID + ". Populating UI for edit.");

                P_BID->setText(QString::fromStdString(cleanString(id)));
                P_Title->setText(QString::fromStdString(cleanString(title)));
                P_Writer->setText(QString::fromStdString(cleanString(writer)));
                P_Category->setText(QString::fromStdString(cleanString(category)));
                P_PDate->setText(QString::fromStdString(cleanString(published)));
                P_Pages->setText(QString::fromStdString(cleanString(pages)));
                P_Exist->setText(QString::fromStdString(cleanString(situation)));
                P_View->setText(QString::fromStdString(cleanString(view)));
                P_Borrow->setText(QString::fromStdString(cleanString(borrow)));
                P_Sum->setText(QString::fromStdString(cleanString(sum)));
                P_Count->setText(QString::fromStdString(cleanString(count)));
                break;
            }
        }
        inputFile_R.close();
    } else {
        Logger::getInstance().log(CRITICAL, "BookEdit", "Failed to open reference book data file: " + filePath);
        return false;
    }

    if (!pass) {
        Logger::getInstance().log(WARNING, "BookEdit", "Reference Book with ID '" + BID + "' not found for editing.");
    }
    return pass;
}

///complete
void ReferenceBook::searchBook(const string& input, QTableWidget *tableWidget_R) {
    int foundCount = 0;
    Logger::getInstance().log(INFO, "BookSearch", "Searching for Reference Books with title containing: '" + input + "'");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString();

    tableWidget_R->setColumnCount(8);
    QStringList headers_R;
    headers_R << "ID" << "Title" << "Writer" << "Category" << "Published" << "Pages" << "Available" << "Rating";

    tableWidget_R->setHorizontalHeaderLabels(headers_R);
    tableWidget_R->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    tableWidget_R->setRowCount(0);
    fstream inputFile_R(filePath, ios::in);
    if (inputFile_R.is_open()) {
        string line;
        getline(inputFile_R, line);
        getline(inputFile_R, line);
        while (getline(inputFile_R, line)) {
            stringstream ss(line);
            string id, title, writer, category, published, pages, situation, borrow, view, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            if (containsCaseInsensitive(title, input)) {
                foundCount++;
                string rate = getRate(sum, count);
                rate += "  ⭐";

                int row = tableWidget_R->rowCount();
                tableWidget_R->insertRow(row);
                tableWidget_R->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget_R->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget_R->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget_R->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget_R->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget_R->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
                tableWidget_R->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));
                tableWidget_R->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile_R.close();
    } else {
        Logger::getInstance().log(CRITICAL, "BookSearch", "Failed to open reference book data file: " + filePath);
        return;
    }
    Logger::getInstance().log(DEBUG, "BookSearch", "Reference Book search found " + to_string(foundCount) + " results.");
}

///complete
bool ReferenceBook::editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_view, const string& p_borrow, const string& p_sum, const string& p_count) {
    Logger::getInstance().log(INFO, "BookEdit", "Saving changes for Reference Book ID: " + BookID);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string filePath = settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString();

    vector<string> lines;
    string line;
    bool bookFound = false;

    fstream inputFile(filePath, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookEdit", "Failed to open reference book data file for editing: " + filePath);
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

        if (cleanString(currentId) == cleanString(BookID)) {
            bookFound = true;
            stringstream updatedLine;
            updatedLine << BookID << "," << p_title << "," << p_writer << "," << p_category << ","
                        << p_pDate << "," << p_pages << "," << (p_situation ? "YES" : "NO") << ","
                        << p_view << "," << p_borrow << "," << p_sum << "," << p_count;

            lines[i] = updatedLine.str();
            break;
        }
    }

    if (!bookFound) {
        Logger::getInstance().log(ERROR, "BookEdit", "Could not save changes. Reference Book ID " + BookID + " not found in file.");
        return false;
    }

    ofstream outputFile(filePath, ios::out | ios::trunc);
    if (!outputFile.is_open()) {
        Logger::getInstance().log(CRITICAL, "BookEdit", "Could not open reference book data file for writing changes.");
        return false;
    }
    for (const auto& l : lines) {
        outputFile << l << endl;
    }
    outputFile.close();

    Logger::getInstance().log(INFO, "BookEdit", "Successfully saved changes for reference book " + BookID);
    return true;
}
/* -------------------------------------------------------------------------------------------------------*/
