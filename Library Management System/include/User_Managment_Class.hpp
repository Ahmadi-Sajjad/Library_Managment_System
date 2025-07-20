#pragma once
#include "include/Book_Management_Class.hpp"
#include "include/Enums_Class.hpp"
#include <string>
#include <queue>

using namespace std;

struct UserFineData {
    string id;
    string name;
    string lastName;
    string userName;
    string fineStr;
    string balanceStr;
    double numeric_fine;
};

class RegularUser {
    private:
        void processReservationFile(const string& filePath, const bool& loadToQueue);

        static bool removeReservationFromFile(const string& filePath, const string& idToRemove);

    protected:
        string firstName;
        string lastName;
        string username;
        string password;
        string id;
        double balance;
        double fine;
        static int UID;
        queue<string> reserve_queue;
    public:

        queue<string>& getReserveQueue() {
            return reserve_queue;
        }

        void setReserveQueue(const queue<string>& newQueue) {
            reserve_queue = newQueue;
        }

        string autoUserID(const string& prifix) {
            string user_ID = prifix + to_string(UID++);
            return user_ID;
        }

        static void setFirstUserID(const int& input) { UID = input; }

        static int getLastUserID() { return UID; }

        void setUserIDManual(const string& input) { this->id = input; }

        void setUserID(const string& input) { this->id = autoUserID(input); }

        virtual string getUserID(const string& user_Name);

        void setBalance(const double &input);

        void setFine(const double &input);

        void setFirstName(const string &input);

        void setLastName(const string &input);

        void setUserName(const string &input);

        void setPassword(const string &input);

        bool reserveBook(const string& BID, const string& UID);

        bool loadReservations(const string& BID, const string& UID);

        void updateReservationFileAfterBorrow(const string& BID, const string& UID);

        BookStatus borrowBook(const string& UID, const string& BID);

        virtual bool addUser(const string& p_name, const string& p_lastName, const string& p_userName, const string& p_password);

        void addPrivateUser(const int &choice);

        bool doseUserNameExist(const string &usernameInput, const int& choice);

        virtual bool dosePasswordMatch(const string &usernameInput, const string &passwordInput);

        void showBorrow(const string& UID, QTableWidget *table);

        void showReservations(const string& UID, QTableWidget *table);

        static BookStatus returnBook(const string& UID, const string& BID, string& input);

        static int showLoanHistory(const string& UID, QTableWidget *table);

        static BookStatus moneyManagement(const string& UID, const BookStatus& type, double& returnValue, const BookStatus& choice = RETURN, const double& amount = 0);

        static void showUserFines(QTableWidget *table);

        static string getAvgLoan();

        static void reserveQueueCount(QTableWidget *table);

        static void removeUserFromReservationQueues(const string& UID);

        static bool cancelReservation(const string& BID, const string& UID);
};

class Librarian : public RegularUser, public TextBook, public Magazine, public ReferenceBook {
    private:
    string role;

    public:

        bool addUser(const string& p_name, const string& p_lastName, const string& p_userName, const string& p_password, const string& p_role);

        bool dosePasswordMatch(const string &usernameInput, const string &passwordInput) override;

        void searchUser(const General& input_choice, const std::string& input, QTableWidget *tableWidget);

        void listAllUsers(QTableWidget *tableWidget);

        int deleteUserSearch(const string& UID, QLabel *P_ID, QLabel *P_Name, QLabel *P_LastName, QLabel *P_UserName, QLabel *P_Password, QLabel *P_Balance, QLabel *P_Fine);

        bool deleteUser(string& userID, const General& choice);

        bool search_edit_user(const string& UID, QLabel *P_ID, QLineEdit *P_Name, QLineEdit *P_LastName, QLineEdit *P_UserName, QLineEdit *P_Password, QLineEdit *P_Balance, QLineEdit *P_Fine, QLabel *P_UserType);

        bool editUser(string& p_uid, const General& input, const string& p_name, const string& p_lastName, const string& p_userName, const string& p_password, const string& p_balance, const string& p_fine, const UserLevel& p_role /*= HEAD_LIBRARIAN*/);

        static bool add_subtract_fine(const string& userID, const BookStatus& choice, const double& amount);

        void searchUserFine(const string& input, QTableWidget *tableWidget);

        void setRole(const string &input);

        static UserLevel set_get_level(const string& uid, const General& type, UserLevel newLevel);

        string getUserID(const string &user_Name) override;
};
