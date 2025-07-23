#include "include/Book_Management_Class.hpp"
#include "include/Log_And_Validation_Class.hpp"
#include "Mainwindow_Class.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <vector>
#include <QTableWidget>
#include <QHeaderView>
#include <QSettings>
#include <exception>
#include <cstdio>
#include <filesystem>

using namespace std;

namespace fs = std::filesystem;

int Book::BID = 1000;

double timeDiff(const string& past_timestamp);

string cleanString(const string &s) {
    string result = s;
    result.erase(std::remove(result.begin(), result.end(), ' '), result.end());
    result.erase(std::remove(result.begin(), result.end(), ','), result.end());
    result.erase(std::remove(result.begin(), result.end(), '\n'), result.end());
    result.erase(std::remove(result.begin(), result.end(), '\r'), result.end());
    return result;
}

const string getRate(const string& p_sum, const string& p_count);

bool containsCaseInsensitive(const string& t_title, const string& search) {
    if (search.empty()) {
        return true;
    }
    std::string lowerTitle = t_title;
    std::string lowerSearch = search;
    std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
    std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
    return lowerTitle.find(lowerSearch) != std::string::npos;
}

bool caseInsensitiveCompare(const string& a, const string& b) {
    return lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(), [](unsigned char c1, unsigned char c2)
                                   { return ::tolower(c1) < ::tolower(c2); });
}


void Book::setSum(const int& input) { this->sum = input; }

void Book::setCount(const int &input) { this->count = input; }

void Book::setCategory(const string& input) { this->category = input; }

void Book::setTitle(const string& input) { this->title = input;}

void Book::setWriter(const string& input) { this->writer = input; }

void Book::setPublicationDate(const string& input) { this->publicationDate = input; }

void Book::setPages(const string& input) { this->pages = input; }

void Book::setSituation(const bool& input) { this->situation = input; }

void Book::setBookIDManual(const string& input) { this->bookID = input; }

void Book::setView(const string &input) { this->view = stoi(input); }

void Book::setBorrow(const string &input) { this->borrow = stoi(input); }

///complete
void Book::searchBook(const int& input_choice, const string& input, QTableWidget *tableWidget_TB, QTableWidget *tableWidget_M, QTableWidget *tableWidget_R) {
    Logger::getInstance().log(INFO, "BookSearch", "User initiated a book search for: '" + input + "'");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string tb_path = settings.value("Paths/Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv").toString().toStdString();
    string m_path = settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString();
    string r_path = settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString();

    tableWidget_TB->setRowCount(0);
    tableWidget_TB->setColumnCount(9);
    QStringList headers_TB;
    headers_TB << "ID" << "Title" << "Writer" << "Category" << "Published" << "Pages" << "Available" << "Major" << "Rating";
    tableWidget_TB->setHorizontalHeaderLabels(headers_TB);
    tableWidget_TB->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    searchAndDisplay(tableWidget_TB, tb_path, 1, input, input_choice);

    tableWidget_M->setRowCount(0);
    tableWidget_M->setColumnCount(9);
    QStringList headers_M;
    headers_M << "ID" << "Title" << "Writer" << "Category" << "Published" << "Pages" << "Available" << "Issue" << "Rating";
    tableWidget_M->setHorizontalHeaderLabels(headers_M);
    tableWidget_M->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    searchAndDisplay(tableWidget_M, m_path, 2, input, input_choice);

    tableWidget_R->setRowCount(0);
    tableWidget_R->setColumnCount(8);
    QStringList headers_R;
    headers_R << "ID" << "Title" << "Writer" << "Category" << "Published" << "Pages" << "Available" << "Rating";
    tableWidget_R->setHorizontalHeaderLabels(headers_R);
    tableWidget_R->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    searchAndDisplay(tableWidget_R, r_path, 3, input, input_choice);

    Logger::getInstance().log(DEBUG, "BookSearch", "Book search completed.");
}

///complete
void Book::searchAndDisplay(QTableWidget *table, const string& filePath, int bookType, const string& searchTerm, int searchChoice) {
    fstream inputFile(filePath, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(ERROR, "BookSearch", "Failed to open book data file: " + filePath);
        return;
    }

    string line;
    getline(inputFile, line);
    getline(inputFile, line);

    while (getline(inputFile, line)) {
        stringstream ss(line);
        string id, title, writer, category, published, pages, situation, specificField, view, borrow, sum, count;

        getline(ss, id, ',');
        getline(ss, title, ',');
        getline(ss, writer, ',');
        getline(ss, category, ',');
        getline(ss, published, ',');
        getline(ss, pages, ',');
        getline(ss, situation, ',');
        if (bookType != 3) {
            getline(ss, specificField, ',');
        }
        getline(ss, view, ',');
        getline(ss, borrow, ',');
        getline(ss, sum, ',');
        getline(ss, count, ',');

        bool match = false;
        if (searchChoice == 1 && cleanString(searchTerm) == cleanString(id)) {
            match = true;
        } else if (searchChoice == 2 && containsCaseInsensitive(cleanString(title), searchTerm)) {
            match = true;
        }

        if (match) {
            string rate = getRate(sum, count) + " ⭐";
            int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
            table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
            table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
            table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
            table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
            table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(pages))));
            table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));

            if (bookType == 1) {
                table->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(specificField))));
            } else if (bookType == 2) {
                table->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(specificField))));
            }

            table->setItem(row, (bookType == 3 ? 7 : 8), new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
        }
    }
    inputFile.close();
}

///complete
int Book::deleteBookSearch(const string& BID, QLabel *P_BID, QLabel *P_Title, QLabel *P_Writer, QLabel *P_Category, QLabel *P_PDate, QLabel *P_Pages, QLabel *P_Exist) {
    Logger::getInstance().log(INFO, "BookSearch", "Searching for book with ID: " + BID);

    QSettings settings("settings.ini", QSettings::IniFormat);
    string tb_path = settings.value("Paths/Book_TextBook_File").toString().toStdString();
    string m_path = settings.value("Paths/Book_Magazine_File").toString().toStdString();
    string r_path = settings.value("Paths/Book_ReferenceBook_File").toString().toStdString();

    int result = 4;
    result = searchInFile(tb_path, BID, 1, P_BID, P_Title, P_Writer, P_Category, P_PDate, P_Pages, P_Exist);
    if (result != 4) return result;

    result = searchInFile(m_path, BID, 2, P_BID, P_Title, P_Writer, P_Category, P_PDate, P_Pages, P_Exist);
    if (result != 4) return result;

    result = searchInFile(r_path, BID, 3, P_BID, P_Title, P_Writer, P_Category, P_PDate, P_Pages, P_Exist);
    if (result != 4) return result;

    Logger::getInstance().log(WARNING, "BookSearch", "Book with ID '" + BID + "' was not found in any file.");
    return 4;
}

///complete
int Book::searchInFile(const string& filePath, const string& BID, int successFlag, QLabel *P_BID, QLabel *P_Title, QLabel *P_Writer, QLabel *P_Category, QLabel *P_PDate, QLabel *P_Pages, QLabel *P_Exist) {
    fstream inputFile(filePath, ios::in);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(ERROR, "BookSearch", "Failed to open book data file: " + filePath);
        return 4;
    }

    string line;
    getline(inputFile, line);
    getline(inputFile, line);

    while (getline(inputFile, line)) {
        stringstream ss(line);
        string id, title, writer, category, published, pages, situation;

        getline(ss, id, ',');
        if (cleanString(BID) == cleanString(id)) {
            Logger::getInstance().log(DEBUG, "BookSearch", "Found book ID " + BID + " in file: " + filePath);

            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');

            P_BID->setText(QString::fromStdString(cleanString(id)));
            P_Title->setText(QString::fromStdString(cleanString(title)));
            P_Writer->setText(QString::fromStdString(cleanString(writer)));
            P_Category->setText(QString::fromStdString(cleanString(category)));
            P_PDate->setText(QString::fromStdString(cleanString(published)));
            P_Pages->setText(QString::fromStdString(cleanString(pages)));
            P_Exist->setText(QString::fromStdString(cleanString(situation)));

            inputFile.close();
            return successFlag;
        }
    }
    inputFile.close();
    return 4;
}

///complete
bool Book::deleteBook(string& BookID, const string& input, bool deleteIndividualFile) {
    bool check = false;
    int choice = stoi(cleanString(input));

    Logger::getInstance().log(INFO, "BookDelete", "Attempting to delete book ID: " + BookID + " (Type: " + input + ")");

    QSettings settings("settings.ini", QSettings::IniFormat);
    string tb_path = settings.value("Paths/Book_TextBook_File").toString().toStdString();
    string m_path = settings.value("Paths/Book_Magazine_File").toString().toStdString();
    string r_path = settings.value("Paths/Book_ReferenceBook_File").toString().toStdString();
    string IDPath = settings.value("Paths/BookIDs").toString().toStdString();

    switch(choice) {
        case 1: {
            fstream inputFile_TB(tb_path, ios::in);
            fstream inputTempFile_TB("CSVs Files/Book/Temp_TB.csv", ios::out);
            if (inputFile_TB.is_open() && inputTempFile_TB.is_open()) {
                string line;
                getline(inputFile_TB, line);
                inputTempFile_TB << line << '\n';
                getline(inputFile_TB, line);
                inputTempFile_TB << line << '\n';
                while (getline(inputFile_TB, line)) {
                    stringstream ss(line);
                    string bookId;

                    getline(ss, bookId, ',');

                    if (cleanString(BookID) == cleanString(bookId)) {
                        check = true;
                        if(deleteIndividualFile) {
                            string individualFilePath = IDPath + cleanString(bookId) + ".csv";
                            if (remove(individualFilePath.c_str()) == 0) {
                                Logger::getInstance().log(DEBUG, "BookDelete", "Successfully deleted individual file: " + individualFilePath);
                            } else {
                                Logger::getInstance().log(ERROR, "BookDelete", "Failed to delete individual file: " + individualFilePath);
                            }
                        }
                        continue;
                    }
                    inputTempFile_TB << line << "\n";
                }
                inputFile_TB.close();
                inputTempFile_TB.close();
            } else {
                Logger::getInstance().log(CRITICAL, "BookDelete", "Failed to open textbook file or its temp file.");
                return false;
            }
            remove(tb_path.c_str());
            rename("CSVs Files/Book/Temp_TB.csv", tb_path.c_str());
            break;
        }
        case 2:{
            fstream inputFile_M(m_path, ios::in);
            fstream inputTempFile_M("CSVs Files/Book/Temp_M.csv", ios::out);
            if (inputFile_M.is_open() && inputTempFile_M.is_open()) {
                string line;
                getline(inputFile_M, line);
                inputTempFile_M << line << '\n';
                getline(inputFile_M, line);
                inputTempFile_M << line << '\n';
                while (getline(inputFile_M, line)) {
                    stringstream ss(line);
                    string bookId;

                    getline(ss, bookId, ',');

                    if (cleanString(BookID) == cleanString(bookId)) {
                        check = true;
                        if(deleteIndividualFile) {
                            string individualFilePath = IDPath + cleanString(bookId) + ".csv";
                            if (remove(individualFilePath.c_str()) == 0) {
                                Logger::getInstance().log(DEBUG, "BookDelete", "Successfully deleted individual file: " + individualFilePath);
                            } else {
                                Logger::getInstance().log(ERROR, "BookDelete", "Failed to delete individual file: " + individualFilePath);
                            }
                        }
                        continue;
                    }
                    inputTempFile_M << line << "\n";
                }
                inputFile_M.close();
                inputTempFile_M.close();
            } else {
                Logger::getInstance().log(CRITICAL, "BookDelete", "Failed to open magazine file or its temp file.");
                return false;
            }
            remove(m_path.c_str());
            rename("CSVs Files/Book/Temp_M.csv", m_path.c_str());
            break;
        }
        case 3:{
            fstream inputFile_R(r_path, ios::in);
            fstream inputTempFile_R("CSVs Files/Book/Temp_R.csv", ios::out);
            if (inputFile_R.is_open() && inputTempFile_R.is_open()) {
                string line;
                getline(inputFile_R, line);
                inputTempFile_R << line << '\n';
                getline(inputFile_R, line);
                inputTempFile_R << line << '\n';
                while (getline(inputFile_R, line)) {
                    stringstream ss(line);
                    string bookId;

                    getline(ss, bookId, ',');
                    if (cleanString(BookID) == cleanString(bookId)) {
                        check = true;
                        if(deleteIndividualFile) {
                            string individualFilePath = IDPath + cleanString(bookId) + ".csv";
                            if (remove(individualFilePath.c_str()) == 0) {
                                Logger::getInstance().log(DEBUG, "BookDelete", "Successfully deleted individual file: " + individualFilePath);
                            } else {
                                Logger::getInstance().log(ERROR, "BookDelete", "Failed to delete individual file: " + individualFilePath);
                            }
                        }
                        continue;
                    }
                    inputTempFile_R << line << "\n";
                }
                inputFile_R.close();
                inputTempFile_R.close();
            } else {
                Logger::getInstance().log(CRITICAL, "BookDelete", "Failed to open referenceBook file or its temp file.");
                return false;
            }
            remove(r_path.c_str());
            rename("CSVs Files/Book/Temp_R.csv", r_path.c_str());
            break;
        }
    }

    if (check) {
        Logger::getInstance().log(INFO, "BookDelete", "Successfully deleted book ID: " + BookID);
    } else {
        Logger::getInstance().log(WARNING, "BookDelete", "Could not delete book ID: " + BookID + ". It was not found in the specified file.");
    }
    return check;
}

///complete
void Book::listAllBooks(QTableWidget *table, const General& sort_by) {
    Logger::getInstance().log(INFO, "BookReport", "Generating a list of all books.");

    table->setRowCount(0);
    table->setColumnCount(7);
    QStringList headers = {"Type", "ID", "Title", "Writer", "Category", "Published", "Rating"};
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> bookFiles = {
        settings.value("Paths/Book_TextBook_File").toString().toStdString(),
        settings.value("Paths/Book_Magazine_File").toString().toStdString(),
        settings.value("Paths/Book_ReferenceBook_File").toString().toStdString()
    };

    vector<BookListData> allBooks;
    for (const auto& filePath : bookFiles) {
        fstream inputFile(filePath, ios::in);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(WARNING, "BookReport", "Could not open data file: " + filePath);
            continue;
        }

        string line;
        getline(inputFile, line);
        getline(inputFile, line);

        while (getline(inputFile, line)) {
            stringstream ss(line);
            string id, title, writer, category, published, p, s, specific, view, borrow, sum, count;

            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, p, ',');
            getline(ss, s, ',');
            if (filePath.find("Reference") == string::npos) {
                getline(ss, specific, ',');
                getline(ss, view, ',');
                getline(ss, borrow, ',');
                getline(ss, sum, ',');
                getline(ss, count, ',');
            }

            BookListData book;
            if (filePath.find("TextBook") != string::npos) book.type = "Text Book";
            else if (filePath.find("Magazine") != string::npos) book.type = "Magazine";
            else book.type = "Reference";

            book.id = cleanString(id);
            book.title = cleanString(title);
            book.writer = cleanString(writer);
            book.category = cleanString(category);
            book.published = cleanString(published);
            book.rating = getRate(sum, count);

            allBooks.push_back(book);
        }
        inputFile.close();
    }

    switch (sort_by) {
    case NONE:
        break;
    case BY_PDATE:
        sort(allBooks.begin(), allBooks.end(), [](const BookListData& a, const BookListData& b) {
            return a.published > b.published;
        });
        break;
    case BY_TITLE:
        sort(allBooks.begin(), allBooks.end(), [](const BookListData& a, const BookListData& b) {
            return caseInsensitiveCompare(a.title, b.title);
        });
        break;
    case BY_WRITER:
        sort(allBooks.begin(), allBooks.end(), [](const BookListData& a, const BookListData& b) {
            return caseInsensitiveCompare(a.writer, b.writer);
        });
        break;
    default:
        break;
    }

    for (const auto& bookData : allBooks) {
        int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(bookData.type)));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(bookData.id)));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(bookData.title)));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(bookData.writer)));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(bookData.category)));
        table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(bookData.published)));
        table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(bookData.rating + " ⭐")));
    }
}

///comlete
void Book::advancedSearch(QTableWidget* table, const string& title, const string& writer, const string& category) {
    Logger::getInstance().log(INFO, "BookSearch", "Advanced search initiated. Title: '" + title + "', Writer: '" + writer + "', Category: '" + category + "'");
    table->setRowCount(0);
    table->setColumnCount(7);
    QStringList headers = {"Type", "ID", "Title", "Writer", "Category", "Published", "Rating"};
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> bookFiles = {
        settings.value("Paths/Book_TextBook_File").toString().toStdString(),
        settings.value("Paths/Book_Magazine_File").toString().toStdString(),
        settings.value("Paths/Book_ReferenceBook_File").toString().toStdString()
    };

    vector<BookListData> allBooks;
    for (const auto& filePath : bookFiles) {
        fstream inputFile(filePath, ios::in);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(WARNING, "BookSearch", "Could not open data file: " + filePath);
            continue;
        }

        string line;
        getline(inputFile, line);
        getline(inputFile, line);

        while (getline(inputFile, line)) {
            stringstream ss(line);
            string id_str, title_str, writer_str, category_str, published_str, p, s, specific, view, borrow, sum, count;

            getline(ss, id_str, ',');
            getline(ss, title_str, ',');
            getline(ss, writer_str, ',');
            getline(ss, category_str, ',');
            getline(ss, published_str, ',');
            getline(ss, p, ',');
            getline(ss, s, ',');

            if (filePath.find("Reference") == string::npos) {
                getline(ss, specific, ',');
                getline(ss, view, ',');
                getline(ss, borrow, ',');
                getline(ss, sum, ',');
                getline(ss, count, ',');
            }

            BookListData book;
            if (filePath.find("TextBook") != string::npos) book.type = "Text Book";
            else if (filePath.find("Magazine") != string::npos) book.type = "Magazine";
            else book.type = "Reference";

            book.id = cleanString(id_str);
            book.title = cleanString(title_str);
            book.writer = cleanString(writer_str);
            book.category = cleanString(category_str);
            book.published = cleanString(published_str);
            book.rating = getRate(sum, count);
            allBooks.push_back(book);
        }
        inputFile.close();
    }

    vector<BookListData> filteredBooks;
    for (const auto& book : allBooks) {

        bool titleMatch = title.empty() || containsCaseInsensitive(book.title, title);
        bool writerMatch = writer.empty() || containsCaseInsensitive(book.writer, writer);
        bool categoryMatch = category.empty() || containsCaseInsensitive(book.category, category);

        if (titleMatch && writerMatch && categoryMatch) {
            filteredBooks.push_back(book);
        }
    }

    Logger::getInstance().log(DEBUG, "BookSearch", "Found " + to_string(filteredBooks.size()) + " matching books.");

    for (const auto& bookData : filteredBooks) {
        int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(bookData.type)));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(bookData.id)));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(bookData.title)));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(bookData.writer)));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(bookData.category)));
        table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(bookData.published)));
        table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(bookData.rating + " ⭐")));
    }
}

///complete
void Book::searchByTitle(const string& searchInput, QTableWidget *tableWidget) {
    Logger::getInstance().log(INFO, "BookSearch", "User searched for books with title containing: '" + searchInput + "'");
    tableWidget->setRowCount(0);
    tableWidget->setColumnCount(9);
    QStringList headers;
    headers << "ID" << "Type" << "Title" << "Writer" << "Category" << "Published" << "Available" << "Issue/Major" << "Rating";
    tableWidget->setHorizontalHeaderLabels(headers);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> bookFiles = {
        settings.value("Paths/Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv").toString().toStdString(),
        settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString(),
        settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString()
    };

    int foundCount = 0;

    for (const auto& filePath : bookFiles) {
        fstream inputFile(filePath, ios::in);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(WARNING, "BookSearch", "Could not open data file: " + filePath);
            continue;
        }

        string line;
        getline(inputFile, line);
        getline(inputFile, line);

        while (getline(inputFile, line)) {
            stringstream ss(line);
            string id, title, writer, category, published, pages, situation, specificField, view, borrow, sum, count;
            string bookType;

            if (filePath.find("TextBook") != string::npos) {
                bookType = "TextBook";
            } else if (filePath.find("Magazine") != string::npos) {
                bookType = "Magazine";
            } else {
                bookType = "Reference";
            }

            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, pages, ',');
            getline(ss, situation, ',');
            if (bookType != "Reference") {
                getline(ss, specificField, ',');
            }
            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            if (containsCaseInsensitive(cleanString(title), searchInput)) {
                foundCount++;
                int row = tableWidget->rowCount();
                tableWidget->insertRow(row);
                string rate = getRate(sum, count) + " ⭐";

                tableWidget->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(cleanString(id))));
                tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(bookType)));
                tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(cleanString(title))));
                tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(cleanString(writer))));
                tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(cleanString(category))));
                tableWidget->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(cleanString(published))));
                tableWidget->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(cleanString(situation))));

                if (bookType != "Reference") {
                    tableWidget->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(cleanString(specificField))));
                } else {
                    tableWidget->setItem(row, 7, new QTableWidgetItem("N/A"));
                }

                tableWidget->setItem(row, 8, new QTableWidgetItem(QString::fromStdString(cleanString(rate))));
            }
        }
        inputFile.close();
    }

    Logger::getInstance().log(DEBUG, "BookSearch", "Title search found " + to_string(foundCount) + " results.");
}

///complete
BookStatus Book::change_return_Availiblity(const int& choice, const string& bid, const bool& makeAvailable) {
    string path = findFileForBID(bid);
    if (path.empty()) {
        Logger::getInstance().log(WARNING, "BookStatus", "Could not find a file for BID '" + bid + "'.");
        return GENERAL_ERROR;
    }

    switch(choice) {
        case 1: {
            ifstream mainFile(path);
            if (!mainFile.is_open()) {
                Logger::getInstance().log(ERROR, "BookStatus", "GET failed: Could not open book file: " + path);
                return FILE_ERROR;
            }

            string line;
            while(getline(mainFile, line)) {
                if (line.rfind(bid, 0) == 0) {
                    stringstream ss(line);
                    vector<string> parts;
                    string part;
                    while(getline(ss, part, ',')) { parts.push_back(part); }

                    mainFile.close();

                    if (parts.size() > 6) {
                        string status = cleanString(parts[6]);
                        Logger::getInstance().log(INFO, "BookStatus", "Status for book '" + bid + "' is '" + status + "'.");
                        return (status == "YES") ? AVAILABLE : UNAVAILABLE;
                    }
                    return GENERAL_ERROR;
                }
            }
            mainFile.close();
            Logger::getInstance().log(WARNING, "BookStatus", "GET failed: Book with BID '" + bid + "' not found in file: " + path);
            return GENERAL_ERROR;
        }


        case 2: {
            string tempPath = "CSVs Files/Book/temp_status_change.csv";
            ifstream mainFile(path);
            ofstream tempFile(tempPath);

            if (!mainFile.is_open() || !tempFile.is_open()) {
                Logger::getInstance().log(CRITICAL, "BookStatus", "SET failed: Could not open files for modification.");
                return FILE_ERROR;
            }

            string status = makeAvailable ? "YES" : "NO";
            string line;
            bool found = false;
            while(getline(mainFile, line)) {
                if (!found && line.rfind(bid, 0) == 0) {
                    found = true;
                    stringstream line_ss(line);
                    vector<string> parts;
                    string part;
                    while(getline(line_ss, part, ',')) { parts.push_back(part); }

                    if (parts.size() > 6) { parts[6] = status; }

                    for (size_t i = 0; i < parts.size(); ++i) {
                        tempFile << parts[i] << (i == parts.size() - 1 ? "" : ",");
                    }
                    tempFile << "\n";
                } else {
                    tempFile << line << "\n";
                }
            }
            mainFile.close();
            tempFile.close();

            if (found) {
                try {
                    fs::remove(path);
                    fs::rename(tempPath, path);
                } catch (const fs::filesystem_error& e) {
                    Logger::getInstance().log(CRITICAL, "BookStatus", "SET failed during file operation: " + string(e.what()));
                    return FILE_ERROR;
                }
                Logger::getInstance().log(INFO, "BookStatus", "Successfully changed availability for book '" + bid + "' to '" + status + "'.");
                return SUCCESS;
            } else {
                fs::remove(tempPath);
                Logger::getInstance().log(WARNING, "BookStatus", "SET failed: Book with BID '" + bid + "' not found in file: " + path);
                return FILE_ERROR;
            }
        }

        default: {
            Logger::getInstance().log(ERROR, "BookStatus", "Invalid choice provided to function for BID '" + bid + "'.");
            return GENERAL_ERROR;
        }
    }
}

///complete
string Book::findFileForBID(const string& bid) {
    Logger::getInstance().log(DEBUG, "BookData", "Searching for source file for book ID: " + bid);

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> files = {
        settings.value("Paths/Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv").toString().toStdString(),
        settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString(),
        settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString()
    };

    for (const auto& file : files) {
        fstream inputFile(file, ios::in);
        if (inputFile.is_open()) {
            string line;
            while (getline(inputFile, line)) {
                if (line.rfind(bid, 0) == 0) {
                    inputFile.close();
                    return file;
                }
            }
            inputFile.close();
        } else {
            Logger::getInstance().log(WARNING, "BookData", "Could not open book data file for searching: " + file);
        }
    }
    return "";
}

///complete
string Book::getBookInfo(const string& bid) {
    string path = Book::findFileForBID(bid);

    Logger::getInstance().log(DEBUG, "BookData", "Fetching info for book ID: " + bid);

    if (path.empty()) {
        Logger::getInstance().log(WARNING, "BookData", "Could not find a source file for book ID: " + bid);
        return "";
    }

    fstream inputFile(path, ios::in);
    if (inputFile.is_open()) {
        string line;
        while (getline(inputFile, line)) {
            if (line.rfind(bid, 0) == 0) {
                inputFile.close();

                stringstream ss(line);
                string part;
                vector<string> parts;
                while (getline(ss, part, ',')) {
                    parts.push_back(part);
                }

                if (parts.size() > 6) {
                    parts.erase(parts.begin() + 6);
                }

                string result;
                for (size_t i = 0; i < parts.size(); ++i) {
                    result += parts[i];
                    if (i < parts.size() - 1) {
                        result += ",";
                    }
                }
                return result;
            }
        }
        inputFile.close();
        Logger::getInstance().log(WARNING, "BookData", "Book ID " + bid + " not found in file: " + path);
    } else {
        Logger::getInstance().log(ERROR, "FileSystem", "Failed to open book data file: " + path);
    }
    return "";
}

/// complete
double Book::fineCalculator(const string& bid, const string& time_stamp) {
    double timeDiff_hour = timeDiff(time_stamp);
    string type = Book::findFileForBID(bid);

    QSettings settings("settings.ini", QSettings::IniFormat);
    int max_heldDays = settings.value("LibraryRules/MaxLoanDays", 14).toInt();
    double textBookFine = settings.value("LibraryRules/FinePerDay_TextBook", 5.0).toDouble();
    double magazineFine = settings.value("LibraryRules/FinePerDay_Magazine", 2.0).toDouble();

    double fineAmount = 0.0;
    double daysHeld = timeDiff_hour / 24.0;
    int overDueDays = 0;

    if(daysHeld > max_heldDays) {
        if (type == "CSVs Files/Book/AddTextBook.csv") {
            overDueDays = static_cast<int>(daysHeld - max_heldDays);
            fineAmount = textBookFine * overDueDays;
        } else if (type == "CSVs Files/Book/AddMagazine.csv") {
            overDueDays = static_cast<int>(daysHeld - max_heldDays);
            fineAmount = magazineFine * overDueDays;
        }
    }
    return (fineAmount > 0.0) ? fineAmount : 0.0;
}

///complete
void Book::increment_decrement_function(const string& bookID, const BookStatus& type, const BookStatus& choice, const int& amount) {
    string path = findFileForBID(bookID);
    if (path.empty()) { return; }

    fstream file(path, ios::in);
    if (!file.is_open()) {
        Logger::getInstance().log(ERROR, "BookStats", "Could not open book file for reading: " + path);
        return;
    }

    vector<string> lines;
    string line;
    while (getline(file, line)) { lines.push_back(line); }
    file.close();

    int index = -1;
    if (path.find("AddTextBook.csv") != string::npos || path.find("AddMagazine.csv") != string::npos) {
        switch(type) {
            case VIEW: index = 9; break;
            case BORROW: index = 8; break;
            case SUM: index = 10; break;
            case COUNT: index = 11; break;
            default: return;
        }
    } else if (path.find("AddReferenceBook.csv") != string::npos) {
        switch(type) {
            case VIEW: index = 8; break;
            case BORROW: index = 7; break;
            case SUM: index = 9; break;
            case COUNT: index = 10; break;
            default: return;
        }
    }

    bool bookFound = false;
    for (size_t i = 2; i < lines.size(); ++i) {
        stringstream ss(lines[i]);
        string currentId;
        getline(ss, currentId, ',');

        if (cleanString(currentId) == cleanString(bookID)) {
            bookFound = true;
            vector<string> parts;
            string part;

            ss.clear();
            ss.str(lines[i]);

            while(getline(ss, part, ',')) {
                parts.push_back(part);
            }

            if (parts.size() > index) {
                try {
                    int currentCount = stoi(cleanString(parts[index]));
                    if(choice == ADD) {
                        currentCount+= amount;
                    } else if(choice == SUBTRACT) {
                        currentCount-= amount;
                    }
                    parts[index] = to_string(currentCount);

                    stringstream updatedLine;
                    for (size_t j = 0; j < parts.size(); ++j) {
                        updatedLine << parts[j] << (j == parts.size() - 1 ? "" : ",");
                    }
                    lines[i] = updatedLine.str();
                } catch (const std::invalid_argument& ia) {
                    Logger::getInstance().log(CRITICAL, "BookStats", "Could not convert '" + parts[index] + "' to a number for BID '" + bookID + "'.");
                    return;
                }
            }
            break;
        }
    }

    if (bookFound) {
        ofstream outFile(path, ios::out | ios::trunc);
        if (outFile.is_open()) {
            for (const auto& l : lines) {
                outFile << l << endl;
            }
            outFile.close();
            Logger::getInstance().log(INFO, "BookStats", "Successfully updated stats for book '" + bookID + "'.");
        } else {
            Logger::getInstance().log(CRITICAL, "BookStats", "Failed to open book file for writing: " + path);
        }
    } else {
        Logger::getInstance().log(WARNING, "BookStats", "Could not find book '" + bookID + "' in file " + path + " to update stats.");
    }
}

///complete
void Book::showAllBooks(QTableWidget *table, const BookStatus& sort_type) {

    QSettings settings("settings.ini", QSettings::IniFormat);
    const vector<string> bookFiles = {
        settings.value("Paths/Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv").toString().toStdString(),
        settings.value("Paths/Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv").toString().toStdString(),
        settings.value("Paths/Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv").toString().toStdString()
    };

    vector<BookSortData> allBooks;
     Logger::getInstance().log(DEBUG, "BookData", "Starting to load all books for display. Sort type: " + to_string(sort_type));

    for (const auto& filePath : bookFiles) {
        fstream inputFile(filePath, ios::in);
        if (!inputFile.is_open()) {
            Logger::getInstance().log(WARNING, "BookData", "Could not open book data file: " + filePath);
            continue;
        }

        string h1, h2, line;
        getline(inputFile, h1);
        getline(inputFile, h2);

        while (getline(inputFile, line)) {
            stringstream ss(line);
            string id, title, writer, category, published, p, s, specific_field, view, borrow, sum, count;
            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, writer, ',');
            getline(ss, category, ',');
            getline(ss, published, ',');
            getline(ss, p, ',');
            getline(ss, s, ',');

            if (filePath.find("Reference") == string::npos) getline(ss, specific_field, ',');

            getline(ss, view, ',');
            getline(ss, borrow, ',');
            getline(ss, sum, ',');
            getline(ss, count, ',');

            BookSortData book;
            book.id = cleanString(id);
            book.title = cleanString(title);
            book.writer = cleanString(writer);
            book.category = cleanString(category);
            book.published = cleanString(published);
            book.views_str = cleanString(view);
            book.borrows_str = cleanString(borrow);
            book.formatted_rating = getRate(sum, count);

            try {
                book.numeric_views = stoi(book.views_str);
                book.numeric_borrows = stoi(book.borrows_str);
                book.numeric_rating = stod(getRate(sum, count));
            } catch (const exception& e) {
                Logger::getInstance().log(ERROR, "BookData", "Failed to parse numeric data for book ID " + id + ". Error: " + e.what());
                book.numeric_views = 0;
                book.numeric_borrows = 0;
                book.numeric_rating = 0.0;
            }

            if (filePath.find("TextBook") != string::npos) book.type = "Text Book";
            else if (filePath.find("Magazine") != string::npos) book.type = "Magazine";
            else book.type = "Reference Book";

            allBooks.push_back(book);
        }
        inputFile.close();
    }

    switch (sort_type) {
    case VIEW:
        sort(allBooks.begin(), allBooks.end(), [](const BookSortData& a, const BookSortData& b) {
            return a.numeric_views > b.numeric_views;
        });
        break;
    case BORROW:
        sort(allBooks.begin(), allBooks.end(), [](const BookSortData& a, const BookSortData& b) {
            return a.numeric_borrows > b.numeric_borrows;
        });
        break;
    case RATE:
        sort(allBooks.begin(), allBooks.end(), [](const BookSortData& a, const BookSortData& b) {
            return a.numeric_rating > b.numeric_rating;
        });
        break;
    case ALL:
    default:
        break;
    }

    table->setRowCount(0);
    for (const auto& bookData : allBooks) {
        int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(bookData.type)));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(bookData.id)));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(bookData.title)));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(bookData.writer)));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(bookData.category)));
        table->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(bookData.published)));
        table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(bookData.views_str)));
        table->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(bookData.borrows_str)));
        table->setItem(row, 8, new QTableWidgetItem(QString::fromStdString((bookData.formatted_rating + " ⭐"))));
    }
    Logger::getInstance().log(DEBUG, "BookData", "Finished loading and displaying " + to_string(allBooks.size()) + " books.");
}

///complete
int Book::getBorrowCountForUser(const string& uid) {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string userFilePath = settings.value("Paths/BorrowDir").toString().toStdString() + uid + ".csv";

    ifstream userFile(userFilePath);
    if (!userFile.is_open()) {
        Logger::getInstance().log(INFO, "BorrowCount", "User '" + uid + "' has no borrow file. Count is 0.");
        return 0;
    }

    int borrowCount = 0;
    string line;
    getline(userFile, line);
    getline(userFile, line);

    while (getline(userFile, line)) {
        if (!line.empty()) {
            borrowCount++;
        }
    }
    userFile.close();

    Logger::getInstance().log(INFO, "BorrowCount", "User '" + uid + "' has " + std::to_string(borrowCount) + " books currently borrowed.");
    return borrowCount;
}

int Book::getReservationCount(const string& bid) {

    QSettings settings("settings.ini", QSettings::IniFormat);
    string bookReservePath = settings.value("Paths/BookIDs").toString().toStdString();
    string bookFilePath = bookReservePath + bid + ".csv";

    ifstream inputFile(bookFilePath);
    if (!inputFile.is_open()) {
        Logger::getInstance().log(INFO, "ReservationCount", "Book '" + bid + "' has no reservation file. Count is 0.");
        return 0;
    }

    int reservationCount = 0;
    string line;
    getline(inputFile, line);
    getline(inputFile, line);

    while (getline(inputFile, line)) {
        if (!line.empty()) {
            reservationCount++;
        }
    }

    inputFile.close();

    Logger::getInstance().log(INFO, "ReservationCount", "Book '" + bid + "' has " + std::to_string(reservationCount) + " active reservations.");
    return reservationCount;
}
