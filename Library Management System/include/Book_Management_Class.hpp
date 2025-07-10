#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <QTableWidget>
#include <QLabel>


using namespace std;

class InvalidInput : public exception {
private:
    string message;
public:
    InvalidInput(string message) : message(message) {}

    const char *what() const noexcept override {
        return message.c_str();
    }
};

enum BookStatus { SUCCESS, UNAVAILABLE, RESERVED_NOT_YOUR_TURN, FILE_ERROR, GENERAL_ERROR, AVAILABLE, INBORROW,
                  NOT_BORROWED, IMPOSSIBLE, ADD, SUBTRACT, ONE_STAR, TWO_STAR, THREE_STAR, FOUR_STAR, FIVE_STAR,
                  VIEW, BORROW, SUM, COUNT, ALL, RATE, NOT_FOUND, RETURN, BALANCE, FINE };

struct BookSortData {
    string type;
    string id;
    string title;
    string writer;
    string category;
    string published;
    string views_str;
    string borrows_str;
    string formatted_rating;
    int numeric_views;
    int numeric_borrows;
    double numeric_rating;
};

class Book {
    protected:
        string title;
        string writer;
        string category;
        string publicationDate;
        string pages;
        int view = 0;
        int borrow = 0;
        int sum;
        int count;
        bool situation;
        string bookID;
        static int BID;

    private:
        static double TB_fine;
        static double M_fine;
    public:

        static void setFirstBookID(const int& input) { BID = input; }

        static int getLastBookID() { return BID; }

        string autoBookID() {
            string Book_ID = "BI" + to_string(BID++);
            return Book_ID;
        }

        void setBookID() { this->bookID = autoBookID(); }

        const string getBookID() { return bookID; }

        void setBorrow(const string& input);

        void setSum(const int& input);

        void setCount(const int& input);

        void setView(const string& input);

        void setBookIDManual(const string& input);

        void setTitle(const string& input);

        void setWriter(const string& input);

        void setCategory(const string& input);

        void setPublicationDate(const string& input);

        void setPages(const string& input);

        void setSituation(const bool& input);

        void searchBook(const int& input_choice, const string& input, QTableWidget *tableWidget_TB, QTableWidget *tableWidget_M, QTableWidget *tableWidget_R);

        int deleteBookSearch(const string& BID, QLabel *P_BID, QLabel *P_Title, QLabel *P_Writer, QLabel *P_Category, QLabel *P_PDate, QLabel *P_Pages, QLabel *P_Exist);

        bool deleteBook(string& BookID, const string& input, bool deleteIndividualFile = false);

        void listAllBooks(QTableWidget* textBookTable, QTableWidget* magazineTable, QTableWidget* referenceBookTable);

        void searchByTitle(const std::string& searchInput, QTableWidget *tableWidget);
        // virtual void sortBook() = 0;
        static BookStatus change_return_Availiblity(const int& choice, const string& bid, const bool& makeAvailable = true);

        static string findFileForBID(const string& bid);

        static string getBookInfo(const string& bid);

        static double fineCalculator(const string& bid, const string& time_stamp);

        static void increment_decrement_function(const string& bookID, const BookStatus& type, const BookStatus& choice, const int& amount = 1);

        static void showAllBooks(QTableWidget *table, const BookStatus& sort_type = ALL);
};

class TextBook : public Book {
    private:
        string major;
    public:

        void setMajor(const string& input);

        bool addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_major);

        // void sortBook() override;
        bool search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_Major, QLineEdit *P_PDate, QLineEdit *P_Pages, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow, QLabel *P_Sum, QLabel *P_Count);

        bool editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_major, const string& p_view, const string& p_borrow, const string& p_sum, const string& p_count);

        void searchBook(const string &input, QTableWidget *tableWidget_TB);

};


class Magazine : public Book {
    private:
        string issue;
    public:
        void setIssue(const string& input);

        bool addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& i_issue);

        // void sortBook() override;
        bool editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_issue, const string& p_view, const string& p_borrow, const string& p_sum, const string& p_count);

        bool search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_PDate, QLineEdit *P_Pages,QLineEdit *P_Issue, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow, QLabel *P_Sum, QLabel *P_Count);

        void searchBook(const string& input, QTableWidget *tableWidget_M);

};

class ReferenceBook : public Book {
    private:
        bool borrowPossibility = false;
    public:
        bool addBook(const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation);

        // void sortBook() override;
        bool editBook(string& BookID, const string& p_title, const string& p_writer, const string& p_category, const string& p_pDate, const string& p_pages, const bool& p_situation, const string& p_view, const string& p_borrow, const string& p_sum, const string& p_count);

        bool search_edit(string BID, QLabel *P_BID, QLineEdit *P_Title, QLineEdit *P_Writer, QLineEdit *P_Category, QLineEdit *P_PDate, QLineEdit *P_Pages, QLineEdit *P_Exist, QLabel *P_View, QLabel *P_Borrow, QLabel *P_Sum, QLabel *P_Count);

        void searchBook(const string& input, QTableWidget *tableWidget_R);
};

