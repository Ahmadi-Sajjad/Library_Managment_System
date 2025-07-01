#include "Mainwindow_Class.hpp"
#include "include/Validation_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "ui_mainwindow.h"
#include "include/User_Managment_Class.hpp"
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

int MainWindow::count = 1;
int MainWindow::count_1 = 1;
int MainWindow::count_2 = 1;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setFixedSize(this->size());

    m_librarianLoginAttempts = 3;
    m_regularLoginAttempts = 3;
    ui->signUp_success_regular->hide();
    ui->signUp_success_librarian->hide();
    ui->frame_5->show();
    ui->Addsuccess_text->hide();
    ui->Addsuccess_text_2->hide();
    ui->Addsuccess_text_3->hide();
    ui->frame_15->hide();
    ui->frame_16->hide();
    ui->frame_13->hide();
    ui->save_num->hide();
    ui->faild->hide();
    ui->edit_notFound->hide();
    ui->frame_17->hide();
    ui->frame_28->hide();
    ui->frame_28->hide();
    ui->frame_30->hide();
    ui->frame_19->hide();
    ui->frame_29->hide();
    ui->frame_20->hide();

    ui->frame_23->hide();
    ui->frame_24->hide();
    ui->frame_37->hide();
    ui->frame_38->hide();
    ui->frame_35->hide();

    ui->frame_41->hide();
    ui->frame_42->hide();
    ui->frame_43->hide();
    ui->frame_44->hide();
    ui->frame_26->hide();

    fs::create_directories("CSVs Files");
    fs::create_directories("CSVs Files/Book");
    fs::create_directories("CSVs Files/General");
    fs::create_directories("CSVs Files/Librarians");
    fs::create_directories("CSVs Files/Regular Users");

    MainWindow::loadIDs();

}

MainWindow::~MainWindow()
{
    delete ui;
    MainWindow::saveIDs();
}

string cleanString(const string &s);

void MainWindow::saveIDs() {
    int last_UID = RegularUser::getLastUserID();
    int last_BID = Book::getLastBookID();

    std::ofstream outputFile("CSVs Files/General/IDs.csv");
    if (outputFile.is_open()) {

        outputFile << "Book ID,User ID\n";
        outputFile << last_BID << "," << last_UID << ",\n";
        outputFile.close();
    }
}

void MainWindow::loadIDs() {
    std::ifstream inputFile("CSVs Files/General/IDs.csv");
    if (inputFile.is_open()) {
        std::string line;
        std::string last_BID_str, last_UID_str;

        std::getline(inputFile, line);

        if (std::getline(inputFile, line)) {
            std::stringstream ss(line);
            std::getline(ss, last_BID_str, ',');
            std::getline(ss, last_UID_str, ',');

            try {
                int last_BID = std::stoi(last_BID_str);
                int last_UID = std::stoi(last_UID_str);
                Book::setFirstBookID(last_BID + 1);
                RegularUser::setFirstUserID(last_UID + 1);
            } catch (const std::invalid_argument& ia) {

                Book::setFirstBookID(1000);
                RegularUser::setFirstUserID(1000);
            }
        }
        inputFile.close();
    } else {
        Book::setFirstBookID(1000);
        RegularUser::setFirstUserID(1000);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 0
void MainWindow::on_regularusersButton_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
    m_regularLoginAttempts = 3;
    ui->login_regular_login->setEnabled(true);
    ui->attempts_regular->hide();
}

void MainWindow::on_librariansButton_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
    m_librarianLoginAttempts = 3;
    ui->login_librarian_login->setEnabled(true);
    ui->attempts_librarian->hide();
}

/* -------------------------------------------------------------------------------------------------------*/
// page 1
void MainWindow::on_loginRegular_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(4);
    }
    ui->error_login_regular->hide();
}

void MainWindow::on_backRegular_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(0);
    }
}

void MainWindow::on_signUpRegular_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(5);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 2
void MainWindow::on_loginLibrarian_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(3);
    }
    ui->error_login_librarian->hide();
}

void MainWindow::on_backLibrarian_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(0);
    }
}

void MainWindow::on_signUpLibrarian_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(6);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 3
void MainWindow::on_back_librarian_login_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
    ui->username_librarian->clear();
    ui->password_librarian->clear();
}

void MainWindow::on_login_librarian_login_clicked() {
    Librarian user;
    std::string userName = ui->username_librarian->text().toStdString();
    std::string password = ui->password_librarian->text().toStdString();

    bool isUsernameValid = user.doseUserNameExist(userName, 1) && !(userName.empty());
    bool isPasswordValid = user.dosePasswordMatch(userName, password) && !(password.empty());

    if (!isUsernameValid) {
        ui->error_login_librarian->setText("Username does not exist.");
        ui->error_login_librarian->show();
        ui->username_librarian->clear();
        ui->password_librarian->clear();
    } else {
        ui->error_login_librarian->hide();

        if (isPasswordValid) {
            ui->wrong_pass_librarian->hide();
            ui->attempts_librarian->hide();

            ui->username_librarian->clear();
            ui->password_librarian->clear();

            m_librarianLoginAttempts = 3;

            if (ui->stackedWidget) {
                ui->stackedWidget->setCurrentIndex(8);
            }
            ui->librarian_userName->setText(QString::fromStdString(userName));
            ui->userID_librarian->setText(QString::fromStdString(user.getUserID()));

        } else {
            m_librarianLoginAttempts--;

            ui->password_librarian->clear();

            if (m_librarianLoginAttempts > 0) {
                QString message = QString("Wrong Password. %1 attempts left.").arg(m_librarianLoginAttempts);
                ui->wrong_pass_librarian->setText(message);
                ui->wrong_pass_librarian->show();
            } else {
                ui->wrong_pass_librarian->hide();
                ui->attempts_librarian->setText("Too many attempts.");
                ui->attempts_librarian->show();

                ui->login_librarian_login->setEnabled(false);
            }
        }
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 4
void MainWindow::on_back_regular_login_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
    ui->username_regular->clear();
    ui->password_regular->clear();
}

void MainWindow::on_login_regular_login_clicked() {
    RegularUser user;
    string userName = ui->username_regular->text().toStdString();
    string password = ui->password_regular->text().toStdString();

    bool isUsernameValid = user.doseUserNameExist(userName, 2) && !(userName.empty());
    bool isPasswordValid = user.dosePasswordMatch(userName, password) && !(password.empty());


    if (!isUsernameValid) {
        ui->error_login_regular->setText("Username does not exist.");
        ui->error_login_regular->show();
    } else {
        ui->error_login_regular->hide();

        if (isPasswordValid) {
            ui->wrong_pass_regular->hide();
            ui->attempts_regular->hide();

            ui->password_regular->clear();

            m_regularLoginAttempts = 3;

            if(ui->stackedWidget) {
                ui->stackedWidget->setCurrentIndex(7);
            }
            ui->regular_userName->setText(QString::fromStdString(userName));
            ui->userID_regular->setText(QString::fromStdString(user.getUserID()));

        } else {
            m_regularLoginAttempts--;

            ui->password_regular->clear();

            if (m_regularLoginAttempts > 0) {
                QString message = QString("Wrong Password. %1 attempts left.").arg(m_regularLoginAttempts);
                ui->wrong_pass_regular->setText(message);
                ui->wrong_pass_regular->show();
            } else {
                ui->wrong_pass_regular->hide();
                ui->attempts_regular->setText("Too many attempts.");
                ui->attempts_regular->show();

                ui->login_regular_login->setEnabled(false);
            }
        }
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 5
void MainWindow::on_Sback_regular_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
    ui->Sname_regular->clear();
    ui->Slastname_regular->clear();
    ui->Susername_regular->clear();
    ui->Spassword_regular->clear();
}

void MainWindow::on_signUp_regular_clicked() {
    bool success = false;
    RegularUser user;
    string name = ui->Sname_regular->text().toStdString();
    string lastName = ui->Slastname_regular->text().toStdString();
    string userName = ui->Susername_regular->text().toStdString();
    string password = ui->Spassword_regular->text().toStdString();

    bool isNameValid = Validation::isValidString(name);
    bool islastNameValid = Validation::isValidString(lastName);
    bool isUsernameValid = Validation::isValidUserName(userName);
    bool isPasswordValid = Validation::isValidPassword(password);

    if(!isNameValid) {
        ui->error_name_regular->setText("It must be (a-z)/(A-Z).");
        ui->error_name_regular->show();
        ui->Sname_regular->clear();

    } else {
        ui->error_name_regular->hide();
        if(!islastNameValid) {
            ui->error_lastname_regular->setText("It must be (a-z)/(A-Z).");
            ui->error_lastname_regular->show();
            ui->Slastname_regular->clear();

        } else {
            ui->error_lastname_regular->hide();
            if(!isUsernameValid) {
                ui->error_Susername_regular->setText("It must be 8 to 16 digits.");
                ui->error_Susername_regular->show();
                ui->Susername_regular->clear();
            } else {
                if(user.doseUserNameExist(userName, 2)) {
                    ui->error_Susername_regular->setText("UserName already Taken.");
                    ui->error_Susername_regular->show();

                } else {
                    ui->error_Susername_regular->hide();
                    if(!isPasswordValid) {
                        ui->Swrong_pass_regular->setText("It must be at least 5 digit.");
                        ui->Swrong_pass_regular->show();
                        ui->Spassword_regular->clear();

                    } else {
                        ui->Swrong_pass_regular->hide();
                        ui->frame_signUp_regular->hide();
                        ui->signUp_success_regular->show();
                        success = user.addUser(name, lastName, userName, password);

                        if(success) {
                            ui->label_8->show();
                            ui->label_138->hide();
                        } else {
                            ui->label_8->hide();
                            ui->label_138->setText("Error Signing Up, Please Try again.");
                            ui->label_138->show();
                        }
                        ui->signUp_success_regular->show();
                    }
                }
            }
        }
    }
}

void MainWindow::on_MainMenu_regular_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(0);
    }
    ui->frame_signUp_regular->show();
    ui->signUp_success_regular->hide();
    ui->Sname_regular->clear();
    ui->Slastname_regular->clear();
    ui->Susername_regular->clear();
    ui->Spassword_regular->clear();
}

/* -------------------------------------------------------------------------------------------------------*/
// page 6
void MainWindow::on_Sback_librarian_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
    ui->Sname_librarian->clear();
    ui->Slastname_librarian->clear();
    ui->Susername_librarian->clear();
    ui->Spassword_librarian->clear();
}

void MainWindow::on_signUp_librarian_clicked() {
    bool success = false;
    Librarian user;
    string name = ui->Sname_librarian->text().toStdString();
    string lastName = ui->Slastname_librarian->text().toStdString();
    string userName = ui->Susername_librarian->text().toStdString();
    string password = ui->Spassword_librarian->text().toStdString();

    bool isNameValid = Validation::isValidString(name);
    bool islastNameValid = Validation::isValidString(lastName);
    bool isUsernameValid = Validation::isValidUserName(userName);
    bool isPasswordValid = Validation::isValidPassword(password);

    if(!isNameValid) {
        ui->error_name_librarian->setText("It must be (a-z)/(A-Z).");
        ui->error_name_librarian->show();
        ui->Sname_librarian->clear();

    } else {
        ui->error_name_librarian->hide();
        if(!islastNameValid) {
            ui->error_lastname_librarian->setText("It must be (a-z)/(A-Z).");
            ui->error_lastname_librarian->show();
            ui->Slastname_librarian->clear();

        } else {
            ui->error_lastname_librarian->hide();
            if(!isUsernameValid) {
                ui->error_Susername_librarian->setText("It must be 8 to 16 digits.");
                ui->error_Susername_librarian->show();
                ui->Susername_librarian->clear();

            } else {
                if(user.doseUserNameExist(userName, 1)) {
                    ui->error_Susername_librarian->setText("UserName already Taken.");
                    ui->error_Susername_librarian->show();

                } else {
                    ui->error_Susername_librarian->hide();
                    if(!isPasswordValid) {
                        ui->Swrong_pass_librarian->setText("It must be at least 5 digit.");
                        ui->Swrong_pass_librarian->show();
                        ui->Spassword_librarian->clear();

                    } else {
                        ui->Swrong_pass_librarian->hide();
                        ui->frame_signUp_librarian->hide();

                        success = user.addUser(name, lastName, userName, password);
                        if(success) {
                            ui->label_25->show();
                            ui->label_139->hide();
                        } else {
                            ui->label_25->hide();
                            ui->label_139->setText("Error Signing Up, Please Try again.");
                            ui->label_139->show();
                        }
                        ui->signUp_success_librarian->show();
                    }
                }
            }
        }
    }
}

void MainWindow::on_MainMenu_librarian_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(0);
    }
    ui->frame_signUp_librarian->show();
    ui->signUp_success_librarian->hide();
    ui->Sname_librarian->clear();
    ui->Slastname_librarian->clear();
    ui->Susername_librarian->clear();
    ui->Spassword_librarian->clear();
}

/* -------------------------------------------------------------------------------------------------------*/
// page 8
void MainWindow::on_R_logout_clicked()
{
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
    ui->username_regular->clear();
}

/* -------------------------------------------------------------------------------------------------------*/
// page 7
void MainWindow::on_L_logout_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
}

void MainWindow::on_L_add_book_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(9);
    }
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
}

void MainWindow::on_L_User_managment_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(10);
    }
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 10
void MainWindow::on_Back_P10_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
}

void MainWindow::on_search_user_clicked() {
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(1);
    }
}

// ==========================================================================
// page 10 -> 2
void MainWindow::on_Back_Search_UID_1_clicked() {
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
    ui->UID_table_2->setRowCount(0);
    ui->title_search_UID->clear();
}

void MainWindow::on_Back_Search_UID_clicked() {
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
    ui->UID_table_1->setRowCount(0);
    ui->userID_search->clear();
}

void MainWindow::on_MainMenu_UID_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
    ui->UID_table_1->setRowCount(0);
    ui->userID_search->clear();
}

void MainWindow::on_MainMenu_UID_1_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
    ui->UID_table_2->setRowCount(0);
    ui->title_search_UID->clear();
}

void MainWindow::on_search_userID_clicked() {
    ui->UID_table_1->setRowCount(0);
    RegularUser user;
    std::string I_ID = ui->userID_search->text().toStdString();
    int input_choice = 1;
    user.searchUser(input_choice, I_ID, ui->UID_table_1);
}

void MainWindow::on_search_title_UID_clicked() {
    ui->UID_table_2->setRowCount(0);
    RegularUser user;
    std::string I_ID = ui->title_search_UID->text().toStdString();
    int input_choice = 2;
    user.searchUser(input_choice, I_ID, ui->UID_table_2);
}

void MainWindow::on_tabWidget_4_currentChanged(int index) {
    if(index == 0) {
        ui->UID_table_2->setRowCount(0);
        ui->allUsers_table->setRowCount(0);
        ui->title_search_UID->clear();
    } else if(index == 1) {
        ui->UID_table_1->setRowCount(0);
        ui->allUsers_table->setRowCount(0);
        ui->userID_search->clear();
    } else if(index == 2) {
        ui->UID_table_1->setRowCount(0);
        ui->userID_search->clear();
        ui->UID_table_2->setRowCount(0);
        ui->title_search_UID->clear();
        RegularUser user;
        user.listAllUsers(ui->allUsers_table);
    }
}

// ==========================================================================
// page 10 -> 3
