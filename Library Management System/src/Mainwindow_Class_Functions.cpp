#include "Mainwindow_Class.hpp"
#include "include/Validation_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "ui_mainwindow.h"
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

}

MainWindow::~MainWindow()
{
    delete ui;
}

string cleanString(const string &s);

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

    std::string userName = ui->username_librarian->text().toStdString();
    std::string password = ui->password_librarian->text().toStdString();

    bool isUsernameValid = true; // Replace with: database->userExists(qUserName);
    bool isPasswordValid = true; // Replace with: database->checkPassword(qUserName, qPassword);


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

    std::string userName = ui->username_regular->text().toStdString();
    std::string password = ui->password_regular->text().toStdString();

    bool isUsernameValid = true; // Replace with: database->userExists(qUserName);
    bool isPasswordValid = true; // Replace with: database->checkPassword(qUserName, qPassword);


    if (!isUsernameValid) {
        ui->error_login_regular->setText("Username does not exist.");
        ui->error_login_regular->show();
        ui->username_regular->clear();
        ui->password_regular->clear();
    } else {
        ui->error_login_regular->hide();

        if (isPasswordValid) {
            ui->wrong_pass_regular->hide();
            ui->attempts_regular->hide();

            ui->username_regular->clear();
            ui->password_regular->clear();

            m_regularLoginAttempts = 3;

            if(ui->stackedWidget) {
                ui->stackedWidget->setCurrentIndex(7);
            }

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
}

void MainWindow::on_signUp_regular_clicked() {

    std::string name = ui->Sname_regular->text().toStdString();
    std::string lastName = ui->Slastname_regular->text().toStdString();
    std::string userName = ui->Susername_regular->text().toStdString();
    std::string password = ui->Spassword_regular->text().toStdString();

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
                ui->error_Susername_regular->hide();
                if(!isPasswordValid) {
                    ui->Swrong_pass_regular->setText("It must be at least 5 digit.");
                    ui->Swrong_pass_regular->show();
                    ui->Spassword_regular->clear();

                } else {
                    ui->Swrong_pass_regular->hide();
                    ui->frame_signUp_regular->hide();
                    ui->signUp_success_regular->show();
                    // here should be the function and by the way bool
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
}

/* -------------------------------------------------------------------------------------------------------*/
// page 6
void MainWindow::on_Sback_librarian_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
}

void MainWindow::on_signUp_librarian_clicked() {

        std::string name = ui->Sname_librarian->text().toStdString();
        std::string lastName = ui->Slastname_librarian->text().toStdString();
        std::string userName = ui->Susername_librarian->text().toStdString();
        std::string password = ui->Spassword_librarian->text().toStdString();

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
                    ui->error_Susername_librarian->hide();
                    if(!isPasswordValid) {
                        ui->Swrong_pass_librarian->setText("It must be at least 5 digit.");
                        ui->Swrong_pass_librarian->show();
                        ui->Spassword_librarian->clear();

                    } else {
                        ui->Swrong_pass_librarian->hide();
                        ui->frame_signUp_librarian->hide();
                        ui->signUp_success_librarian->show();
                        // here should be the function and by the way bool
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
}

/* -------------------------------------------------------------------------------------------------------*/
// page 8
void MainWindow::on_R_logout_clicked()
{
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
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

/* -------------------------------------------------------------------------------------------------------*/
// page 9
void MainWindow::on_Add_New_Book_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(1);
    }
    MainWindow::clean();
}

void MainWindow::on_Back_P9_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
}

void MainWindow::on_search_button_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(2);
    }
}

void MainWindow::on_remove_existing_book_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(3);
    }
}

void MainWindow::on_Edit_book_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(4);
    }
}

// ==========================================================================
// page 9 -> 2

void MainWindow::on_TB_cancel_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    MainWindow::clean();
}

void MainWindow::on_TB_back_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    MainWindow::clean();
}

void MainWindow::on_TB_addBook_clicked() {
    bool success;
    string id;

    std::string t_title = ui->TB_title->text().toStdString();
    std::string w_writer = ui->TB_writer_2->text().toStdString();
    std::string c_category = ui->TB_category->text().toStdString();
    std::string p_PDate = ui->TB_pDate->date().toString("yyyy-MM-dd").toStdString();
    bool ok = false;
    int pa_pages = ui->TB_pages->text().trimmed().toInt(&ok);

    ui->TB_level->setMinimum(1);
    ui->TB_level->setMaximum(10);
    ui->TB_level->setSingleStep(1);
    int q_level = ui->TB_level->value();
    std::string l_level = to_string(q_level);

    QString qmajor = ui->TB_major->text();
    std::string m_major = qmajor.toStdString();

    bool s_situation = ui->TB_situation->isChecked();

    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isMajorValid = Validation::isValidString(m_major);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid = ok && (pa_pages > 0);
    bool isLevelValid = Validation::isValidLevel(l_level);

    if(!isTitleValid) {
        ui->title_error->setText("It must be (a-z)/(A-Z).");
        ui->title_error->show();

    } else {
        ui->title_error->hide();
        if(!isWriterValid) {
            ui->writer_error->setText("It must be (a-z)/(A-Z).");
            ui->writer_error->show();

        } else {
            ui->writer_error->hide();
            if(!isMajorValid) {
                ui->major_error->setText("It must be (a-z)/(A-Z).");
                ui->major_error->show();

            } else {
                ui->major_error->hide();
                if(!isCategoryValid) {
                    ui->category_error->setText("It must be (a-z)/(A-Z).");
                    ui->category_error->show();

                } else {
                    ui->category_error->hide();
                    if(!isPDateValid) {
                        ui->pDate_error->setText("Enter a past Date.");
                        ui->pDate_error->show();

                    } else {
                        ui->pDate_error->hide();
                        if(!isPagesValid) {
                            ui->pages_error->setText("It must be an integer and > 0.");
                            ui->pages_error->show();

                        } else {
                            ui->pages_error->hide();
                            if(isLevelValid) {
                                TextBook book;
                                success = book.addBook(t_title, w_writer, c_category, p_PDate, to_string(pa_pages), s_situation, l_level, m_major);
                                id = book.getBookID();
                            }
                        }
                    }
                }
            }
        }
    }
    if(success) {
        ui->frame_5->hide();
        ui->Addsuccess_text->show();

        ui->S_ID->setText(QString::fromStdString(id));
        ui->S_title->setText(QString::fromStdString(t_title));
        ui->S_writer->setText(QString::fromStdString(w_writer));
        ui->S_major->setText(QString::fromStdString(m_major));
        ui->S_category->setText(QString::fromStdString(c_category));
        ui->S_pDate->setText(QString::fromStdString(p_PDate));
        ui->S_pages->setText(QString::fromStdString(to_string(pa_pages)));
        ui->S_level->setText(QString::fromStdString(l_level));
        s_situation ? ui->S_exist->setText("YES") : ui->S_exist->setText("NO");
        MainWindow::clean();
    }
}

void MainWindow::on_MainMenu_textBook_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->frame_5->show();
    ui->Addsuccess_text->hide();
    MainWindow::clean();
}

void MainWindow::on_M_back_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    MainWindow::clean();
}

void MainWindow::on_M_cancel_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    MainWindow::clean();
}

void MainWindow::on_M_addBook_clicked() {
    bool success;
    string id;

    std::string t_title = ui->M_title->text().toStdString();
    std::string w_writer = ui->M_writer->text().toStdString();
    std::string c_category = ui->M_category->text().toStdString();
    std::string p_PDate = ui->M_pDate->date().toString("yyyy-MM-dd").toStdString();
    QString qpages = ui->M_pages->text().trimmed();
    bool ok = false;
    int pa_pages = qpages.toInt(&ok);

    ui->M_issue->setMinimum(1);
    ui->M_issue->setMaximum(1000);
    ui->M_issue->setSingleStep(1);
    int q_issue = ui->M_issue->value();
    std::string i_issue = to_string(q_issue);

    bool s_situation = ui->M_situation->isChecked();

    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid = ok && (pa_pages > 0);
    bool isIssueValid = Validation::isValidIssue(i_issue);

    if(!isTitleValid) {
        ui->M_title_error->setText("It must be (a-z)/(A-Z).");
        ui->M_title_error->show();

    } else {
        ui->M_title_error->hide();
        if(!isWriterValid) {
            ui->M_writer_error->setText("It must be (a-z)/(A-Z).");
            ui->M_writer_error->show();

        } else {
            ui->M_writer_error->hide();
            if(!isCategoryValid) {
                ui->M_category_error->setText("It must be (a-z)/(A-Z).");
                ui->M_category_error->show();

            } else {
                ui->M_category_error->hide();
                if(!isPDateValid) {
                    ui->M_pDate_error->setText("Enter a past Date.");
                    ui->M_pDate_error->show();

                } else {
                    ui->M_pDate_error->hide();
                    if(!isPagesValid) {
                        ui->M_pages_error->setText("It must be an integer and > 0.");
                        ui->M_pages_error->show();

                    } else {
                        ui->M_pages_error->hide();
                        if(isIssueValid) {
                            Magazine newbook;
                            success = newbook.addBook(t_title, w_writer, c_category, p_PDate, to_string(pa_pages), s_situation, i_issue);
                            id = newbook.getBookID();
                        }
                    }
                }
            }
        }
    }
    if(success) {
        ui->frame_9->hide();
        ui->Addsuccess_text_2->show();

        ui->S_ID_2->setText(QString::fromStdString(id));
        ui->S_title_2->setText(QString::fromStdString(t_title));
        ui->S_writer_2->setText(QString::fromStdString(w_writer));
        ui->S_category_2->setText(QString::fromStdString(c_category));
        ui->S_pDate_2->setText(QString::fromStdString(p_PDate));
        ui->S_pages_2->setText(QString::fromStdString(to_string(pa_pages)));
        ui->S_Issue->setText(QString::fromStdString(i_issue));
        s_situation ? ui->S_exist_2->setText("YES") : ui->S_exist_2->setText("NO");
        MainWindow::clean();
    }
}

void MainWindow::on_MainMenu_textBook_4_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->frame_9->show();
    ui->Addsuccess_text_2->hide();
    MainWindow::clean();
}

void MainWindow::on_R_cancel_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    MainWindow::clean();
}

void MainWindow::on_R_back_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    MainWindow::clean();
}

void MainWindow::on_R_addBook_clicked() {
    bool success;
    string id;

    std::string t_title = ui->R_title->text().toStdString();
    std::string w_writer = ui->R_writer->text().toStdString();
    std::string c_category = ui->R_category->text().toStdString();
    std::string p_PDate = ui->R_pDate->date().toString("yyyy-MM-dd").toStdString();
    bool ok = false;
    int pa_pages = ui->R_pages->text().trimmed().toInt(&ok);
    bool s_situation = ui->R_situation->isChecked();

    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid = ok && (pa_pages > 0);

    if(!isTitleValid) {
        ui->R_title_error->setText("It must be (a-z)/(A-Z).");
        ui->R_title_error->show();

    } else {
        ui->R_title_error->hide();
        if(!isWriterValid) {
            ui->R_writer_error->setText("It must be (a-z)/(A-Z).");
            ui->R_writer_error->show();

        } else {
            ui->R_writer_error->hide();
            if(!isCategoryValid) {
                ui->R_category_error->setText("It must be (a-z)/(A-Z).");
                ui->R_category_error->show();

            } else {
                ui->R_category_error->hide();
                if(!isPDateValid) {
                    ui->R_pDate_error->setText("Enter a past Date.");
                    ui->R_pDate_error->show();

                } else {
                    ui->R_pDate_error->hide();
                    if(!isPagesValid) {
                        ui->R_pages_error->setText("It must be an integer and > 0.");
                        ui->R_pages_error->show();

                    } else {
                        ui->M_pages_error->hide();

                        ReferenceBook newbook;
                        success = newbook.addBook(t_title, w_writer, c_category, p_PDate, to_string(pa_pages), s_situation);
                        id = newbook.getBookID();

                    }
                }
            }
        }
    }
    if(success) {
        ui->frame_11->hide();
        ui->Addsuccess_text_3->show();

        ui->S_ID_3->setText(QString::fromStdString(id));
        ui->S_title_3->setText(QString::fromStdString(t_title));
        ui->S_writer_3->setText(QString::fromStdString(w_writer));
        ui->S_category_3->setText(QString::fromStdString(c_category));
        ui->S_pDate_3->setText(QString::fromStdString(p_PDate));
        ui->S_pages_3->setText(QString::fromStdString(to_string(pa_pages)));
        s_situation ? ui->S_exist_3->setText("YES") : ui->S_exist_3->setText("NO");
        MainWindow::clean();
    }
}

void MainWindow::on_MainMenu_textBook_5_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->frame_11->show();
    ui->Addsuccess_text_3->hide();
    MainWindow::clean();
}

void MainWindow::clean() {
    ui->TB_title->clear();
    ui->TB_writer_2->clear();
    ui->TB_major->clear();
    ui->TB_category->clear();
    ui->TB_pages->clear();
    ui->TB_level->setValue(1);

    ui->M_title->clear();
    ui->M_writer->clear();
    ui->M_category->clear();
    ui->M_pages->clear();
    ui->M_issue->setValue(1);

    ui->R_title->clear();
    ui->R_writer->clear();
    ui->R_category->clear();
    ui->R_pages->clear();
}

// ==========================================================================
// page 9 -> 3
void MainWindow::on_search_bookID_clicked() {
    ui->S_table->setRowCount(0);
    ui->S_table_3->setRowCount(0);
    ui->S_table_4->setRowCount(0);
    Book myBook;
    std::string I_ID = ui->bookID_search->text().toStdString();
    int input_choice = 1;
    myBook.searchBook(input_choice, I_ID, ui->S_table, ui->S_table_3, ui->S_table_4);
}

void MainWindow::on_MainMenu_textBook_2_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->S_table->setRowCount(0);
    ui->S_table->clearContents();
    ui->S_table_3->setRowCount(0);
    ui->S_table_3->clearContents();
    ui->S_table_4->setRowCount(0);
    ui->S_table_4->clearContents();
    ui->title_search->clear();
    ui->S_table_2->clearContents();
    ui->S_table_2->setRowCount(0);
    ui->S_table_5->setRowCount(0);
    ui->S_table_5->clearContents();
    ui->S_table_6->setRowCount(0);
    ui->S_table_6->clearContents();
    ui->bookID_search->clear();
}

void MainWindow::on_search_title_clicked() {
    ui->S_table_2->setRowCount(0);
    ui->S_table_5->setRowCount(0);
    ui->S_table_6->setRowCount(0);
    Book myBook;
    std::string title_t = ui->title_search->text().toStdString();
    int input_choice = 2;
    myBook.searchBook(input_choice, title_t, ui->S_table_2, ui->S_table_6, ui->S_table_5);
}

void MainWindow::on_MainMenu_textBook_3_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->S_table->setRowCount(0);
    ui->S_table->clearContents();
    ui->S_table_3->setRowCount(0);
    ui->S_table_3->clearContents();
    ui->S_table_4->setRowCount(0);
    ui->S_table_4->clearContents();
    ui->title_search->clear();
    ui->S_table_2->clearContents();
    ui->S_table_2->setRowCount(0);
    ui->S_table_5->setRowCount(0);
    ui->S_table_5->clearContents();
    ui->S_table_6->setRowCount(0);
    ui->S_table_6->clearContents();
    ui->bookID_search->clear();
}

void MainWindow::on_Back_Search_ID_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    ui->S_table->setRowCount(0);
    ui->S_table->clearContents();
    ui->S_table_3->setRowCount(0);
    ui->S_table_3->clearContents();
    ui->S_table_4->setRowCount(0);
    ui->S_table_4->clearContents();
    ui->title_search->clear();
    ui->S_table_2->clearContents();
    ui->S_table_2->setRowCount(0);
    ui->S_table_5->setRowCount(0);
    ui->S_table_5->clearContents();
    ui->S_table_6->setRowCount(0);
    ui->S_table_6->clearContents();
    ui->bookID_search->clear();
}

void MainWindow::on_Back_Search_Title_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    ui->S_table->setRowCount(0);
    ui->S_table->clearContents();
    ui->S_table_3->setRowCount(0);
    ui->S_table_3->clearContents();
    ui->S_table_4->setRowCount(0);
    ui->S_table_4->clearContents();
    ui->title_search->clear();
    ui->S_table_2->clearContents();
    ui->S_table_2->setRowCount(0);
    ui->S_table_5->setRowCount(0);
    ui->S_table_5->clearContents();
    ui->S_table_6->setRowCount(0);
    ui->S_table_6->clearContents();
    ui->bookID_search->clear();
}

// ==========================================================================
// page 9 -> 4
void MainWindow::on_search_delete_clicked() {
    Book temp;
    int flag;
    ui->search_delete->setDisabled(true);
    ui->bookID_search_delete->setDisabled(true);
    std::string id = ui->bookID_search_delete->text().toStdString();
    flag = temp.deleteBookSearch(id, ui->C_BID, ui->C_title, ui->C_writer, ui->C_category, ui->C_pDate, ui->C_pages, ui->C_exist);

    ui->frame_17->hide();
    ui->S_table_7->setRowCount(0);
    ui->S_table_8->setRowCount(0);
    ui->S_table_9->setRowCount(0);
    ui->S_table_7->clearContents();
    ui->S_table_8->clearContents();
    ui->S_table_9->clearContents();
    ui->title_search_2->clear();
    count = 1;

    if(!(flag == 4) ) {
        ui->frame_15->show();
    } else {
        ui->notFound->setText("Book Not Found!, Try Searching it First.");
        ui->frame_13->show();
    }
    ui->save_num->setText(QString::fromStdString(std::to_string(flag)));
}

void MainWindow::on_MainMenu_Delete_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->frame_15->hide();
    ui->frame_13->hide();
    ui->search_delete->setEnabled(true);
    ui->bookID_search_delete->setEnabled(true);
    ui->faild->hide();
    ui->frame_17->hide();
    ui->S_table_7->setRowCount(0);
    ui->S_table_8->setRowCount(0);
    ui->S_table_9->setRowCount(0);
    ui->S_table_7->clearContents();
    ui->S_table_8->clearContents();
    ui->S_table_9->clearContents();
    ui->title_search_2->clear();
    count = 1;
}

void MainWindow::on_cancelDelete_clicked() {
    ui->frame_15->hide();
    ui->frame_13->hide();
    ui->search_delete->setEnabled(true);
    ui->bookID_search_delete->setEnabled(true);
}

void MainWindow::on_confirm_delete_clicked() {
    Book temp;
    bool flag;
    std::string id = ui->bookID_search_delete->text().toStdString();
    std::string choice = ui->save_num->text().toStdString();
    flag = temp.deleteBook(id, choice);
    if(flag) {
        ui->frame_15->hide();
        ui->frame_13->hide();
        ui->frame_16->show();
    } else {
        ui->faild->show();
        ui->frame_15->hide();
        ui->faild->setText("Couldn't Delete The Book, Try Again.");
        ui->frame_13->show();
    }
}

void MainWindow::on_OK_1_clicked() {
    ui->frame_13->hide();
    ui->faild->hide();
    ui->search_delete->setEnabled(true);
    ui->bookID_search_delete->setEnabled(true);
}

void MainWindow::on_OK_2_clicked() {
    ui->frame_16->hide();
    ui->search_delete->setEnabled(true);
    ui->bookID_search_delete->setEnabled(true);
    ui->bookID_search_delete->clear();
}

void MainWindow::on_search_Title_Delete_clicked() {
    bool checked = count % 2 == 0 ? false : true;
    if(checked) {
        ui->frame_13->hide();
        ui->frame_15->hide();
        ui->frame_16->hide();
        ui->frame_17->show();
        ui->search_delete->setEnabled(true);
        ui->bookID_search_delete->setEnabled(true);
    } else {
        ui->frame_17->hide();
        ui->search_delete->setEnabled(true);
        ui->bookID_search_delete->setEnabled(true);
    }
    count++;
}

void MainWindow::on_search_title_2_clicked() {
    ui->S_table_7->setRowCount(0);
    ui->S_table_8->setRowCount(0);
    ui->S_table_9->setRowCount(0);
    Book myBook;
    std::string title_t = ui->title_search_2->text().toStdString();
    int input_choice = 2;
    myBook.searchBook(input_choice, title_t, ui->S_table_7, ui->S_table_8, ui->S_table_9);
}

void MainWindow::on_Back_Delete_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    ui->frame_15->hide();
    ui->search_delete->setEnabled(true);
    ui->bookID_search_delete->setEnabled(true);
    ui->faild->hide();
    ui->frame_17->hide();
    ui->S_table_7->setRowCount(0);
    ui->S_table_8->setRowCount(0);
    ui->S_table_9->setRowCount(0);
    ui->S_table_7->clearContents();
    ui->S_table_8->clearContents();
    ui->S_table_9->clearContents();
    ui->title_search_2->clear();
    count = 1;
}

// ==========================================================================
// page 9 -> 5
void MainWindow::on_search_edit_clicked() {
    TextBook temp;
    bool flag;
    ui->search_edit->setDisabled(true);
    ui->bookID_search_Edit->setDisabled(true);
    std::string id = ui->bookID_search_Edit->text().toStdString();
    flag = temp.search_edit(id, ui->save_BID, ui->title_lineEdit, ui->writer_lineEdit,ui->category_lineEdit,
                            ui->major_lineEdit, ui->pDate_lineEdit, ui->pages_lineEdit,
                            ui->level_lineEdit, ui->exist_lineEdit, ui->save_view, ui->save_borrow);

    ui->frame_20->hide();
    ui->S_table_10->setRowCount(0);
    ui->title_search_3->clear();
    count_1 = 1;
    if(flag) {
        ui->frame_28->show();
        ui->frame_30->hide();
        ui->t_error->hide();
        ui->w_error->hide();
        ui->m_error->hide();
        ui->c_error->hide();
        ui->pD_error->hide();
        ui->p_error->hide();
        ui->l_error->hide();
    } else {
        ui->edit_notFound->show();
        ui->edit_notFound->setText("Book Not Found!, Try Searching it First.");
        ui->frame_30->show();
    }
}

void MainWindow::on_cancelEdit_clicked() {
    ui->frame_28->hide();
    ui->title_lineEdit->clear();
    ui->writer_lineEdit->clear();
    ui->category_lineEdit->clear();
    ui->level_lineEdit->clear();
    ui->exist_lineEdit->clear();
    ui->pages_lineEdit->clear();
    ui->pDate_lineEdit->clear();
    ui->major_lineEdit->clear();
    ui->search_edit->setEnabled(true);
    ui->bookID_search_Edit->setEnabled(true);
    ui->t_error->hide();
    ui->w_error->hide();
    ui->m_error->hide();
    ui->c_error->hide();
    ui->pD_error->hide();
    ui->p_error->hide();
    ui->l_error->hide();
}

void MainWindow::on_OK_edit_clicked() {
    ui->frame_30->hide();
    ui->edit_faild->hide();
    ui->search_edit->setEnabled(true);
    ui->bookID_search_Edit->setEnabled(true);
}

void MainWindow::on_confirm_edit_clicked() {
    bool success;
    std::string i_id = ui->save_BID->text().toStdString();
    std::string t_title = ui->title_lineEdit->text().toStdString();
    std::string w_writer = ui->writer_lineEdit->text().toStdString();
    std::string c_category = ui->category_lineEdit->text().toStdString();
    std::string p_PDate = ui->pDate_lineEdit->text().toStdString();
    std::string pa_pages = ui->pages_lineEdit->text().toStdString();
    std::string l_level = ui->level_lineEdit->text().toStdString();
    std::string m_major = ui->major_lineEdit->text().toStdString();
    bool s_situation = (ui->exist_lineEdit->text().toStdString()) == "YES" ? true : false;
    std::string v_view = ui->save_view->text().toStdString();
    std::string b_borrow = ui->save_borrow->text().toStdString();


    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isMajorValid = Validation::isValidString(m_major);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid =(stoi(pa_pages) > 0);
    bool isLevelValid = Validation::isValidLevel(l_level);

    if(!isTitleValid) {
        ui->t_error->setText("It must be (a-z)/(A-Z).");
        ui->t_error->show();

    } else {
        ui->t_error->hide();
        if(!isWriterValid) {
            ui->w_error->setText("It must be (a-z)/(A-Z).");
            ui->w_error->show();

        } else {
            ui->w_error->hide();
            if(!isMajorValid) {
                ui->m_error->setText("It must be (a-z)/(A-Z).");
                ui->m_error->show();

            } else {
                ui->m_error->hide();
                if(!isCategoryValid) {
                    ui->c_error->setText("It must be (a-z)/(A-Z).");
                    ui->c_error->show();

                } else {
                    ui->c_error->hide();
                    if(!isPDateValid) {
                        ui->pD_error->setText("Enter a past Date.");
                        ui->pD_error->show();

                    } else {
                        ui->pD_error->hide();
                        if(!isPagesValid) {
                            ui->p_error->setText("It must be an integer and > 0.");
                            ui->p_error->show();

                        } else {
                            ui->p_error->hide();
                            if(!isLevelValid) {
                                ui->l_error->setText("It must be Between 1-10.");
                                ui->l_error->show();

                            } else {
                                ui->l_error->hide();
                                TextBook book;
                                success = book.editBook(i_id,t_title, w_writer, c_category, p_PDate, pa_pages, s_situation, l_level, m_major, v_view, b_borrow);
                            }
                        }
                    }
                }
            }
        }
    }
    if(success) {
        ui->frame_19->show();
        ui->frame_28->hide();
        ui->title_lineEdit->clear();
        ui->writer_lineEdit->clear();
        ui->category_lineEdit->clear();
        ui->level_lineEdit->clear();
        ui->exist_lineEdit->clear();
        ui->pages_lineEdit->clear();
        ui->pDate_lineEdit->clear();
        ui->major_lineEdit->clear();
        ui->search_edit->setEnabled(true);
        ui->bookID_search_Edit->setEnabled(true);
    } else {
        ui->edit_notFound->hide();
        ui->edit_faild->show();
        ui->edit_faild->setText("Couldn't Edit The Book, Try Again.");
        ui->frame_30->show();
    }
}

void MainWindow::on_Back_Edit_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    ui->title_search_3->clear();
    ui->frame_28->hide();
    ui->frame_30->hide();
    ui->search_edit->setEnabled(true);
    ui->bookID_search_Edit->setEnabled(true);
    ui->title_lineEdit->clear();
    ui->writer_lineEdit->clear();
    ui->category_lineEdit->clear();
    ui->level_lineEdit->clear();
    ui->exist_lineEdit->clear();
    ui->pages_lineEdit->clear();
    ui->pDate_lineEdit->clear();
    ui->major_lineEdit->clear();
    ui->bookID_search_Edit->clear();
    ui->edit_faild->hide();
    ui->edit_notFound->hide();
    ui->t_error->hide();
    ui->w_error->hide();
    ui->m_error->hide();
    ui->c_error->hide();
    ui->pD_error->hide();
    ui->p_error->hide();
    ui->l_error->hide();
    ui->frame_20->hide();
    ui->S_table_10->setRowCount(0);
    count_1 = 1;
}

void MainWindow::on_OK_edit_1_clicked() {
    ui->frame_19->hide();
    ui->search_edit->setEnabled(true);
    ui->bookID_search_Edit->setEnabled(true);
}

void MainWindow::on_MainMenu_Edit_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->title_search_3->clear();
    ui->frame_28->hide();
    ui->frame_30->hide();
    ui->search_edit->setEnabled(true);
    ui->bookID_search_Edit->setEnabled(true);
    ui->title_lineEdit->clear();
    ui->writer_lineEdit->clear();
    ui->category_lineEdit->clear();
    ui->level_lineEdit->clear();
    ui->exist_lineEdit->clear();
    ui->pages_lineEdit->clear();
    ui->pDate_lineEdit->clear();
    ui->major_lineEdit->clear();
    ui->bookID_search_Edit->clear();
    ui->edit_faild->hide();
    ui->edit_notFound->hide();
    ui->t_error->hide();
    ui->w_error->hide();
    ui->m_error->hide();
    ui->c_error->hide();
    ui->pD_error->hide();
    ui->p_error->hide();
    ui->l_error->hide();
    ui->frame_17->hide();
    ui->S_table_10->setRowCount(0);
    count_1 = 1;
}

void MainWindow::on_search_Title_Edit_clicked() {
    bool checked = count_1 % 2 == 0 ? false : true;
    if(checked) {
        ui->frame_19->hide();
        ui->frame_28->hide();
        ui->frame_30->hide();
        ui->frame_20->show();
        ui->search_edit->setEnabled(true);
        ui->bookID_search_Edit->setEnabled(true);
    } else {
        ui->frame_20->hide();
        ui->search_edit->setEnabled(true);
        ui->bookID_search_Edit->setEnabled(true);
    }
    count_1++;
}

void MainWindow::on_search_title_3_clicked() {
    ui->S_table_10->setRowCount(0);
    TextBook myBook;
    std::string title_t = ui->title_search_3->text().toStdString();
    myBook.searchBook(title_t, ui->S_table_10);
}

void MainWindow::on_tabWidget_3_currentChanged(int index) {
    if(!(index == 0)) {
        ui->frame_24->hide();
        ui->frame_26->hide();
        ui->bookID_search_Edit_5->clear();
        ui->bookID_search_Edit_6->clear();
    }
    if(!(index == 1)) {
        ui->frame_20->hide();
        ui->frame_26->hide();
        ui->bookID_search_Edit->clear();
        ui->bookID_search_Edit_6->clear();
    }
    if(index == 3) {
        ui->frame_20->hide();
        ui->frame_24->hide();
        ui->bookID_search_Edit->clear();
        ui->bookID_search_Edit_5->clear();
    }
}

/* --------------------------------------*/
void MainWindow::on_Back_Edit_3_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    ui->title_search_4->clear();
    ui->frame_37->hide();
    ui->frame_38->hide();
    ui->search_edit_5->setEnabled(true);
    ui->bookID_search_Edit_5->setEnabled(true);
    ui->title_lineEdit_5->clear();
    ui->writer_lineEdit_5->clear();
    ui->category_lineEdit_5->clear();
    ui->issue_lineEdit->clear();
    ui->exist_lineEdit_5->clear();
    ui->pages_lineEdit_5->clear();
    ui->pDate_lineEdit_5->clear();
    ui->bookID_search_Edit_5->clear();
    ui->edit_faild_5->hide();
    ui->edit_notFound_5->hide();
    ui->t_error_5->hide();
    ui->w_error_5->hide();
    ui->c_error_5->hide();
    ui->pD_error_5->hide();
    ui->p_error_5->hide();
    ui->i_error->hide();
    ui->frame_24->hide();
    ui->S_table_14->setRowCount(0);
    count_1 = 1;
}

void MainWindow::on_search_Title_Edit_3_clicked() {
    bool checked = count_1 % 2 == 0 ? false : true;
    if(checked) {
        ui->frame_23->hide();
        ui->frame_37->hide();
        ui->frame_38->hide();
        ui->frame_24->show();
        ui->search_edit_5->setEnabled(true);
        ui->bookID_search_Edit_5->setEnabled(true);
    } else {
        ui->frame_24->hide();
        ui->search_edit_5->setEnabled(true);
        ui->bookID_search_Edit_5->setEnabled(true);
    }
    count_1++;
}

void MainWindow::on_MainMenu_Edit_3_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->title_search_4->clear();
    ui->frame_37->hide();
    ui->frame_38->hide();
    ui->search_edit_5->setEnabled(true);
    ui->bookID_search_Edit_5->setEnabled(true);
    ui->title_lineEdit_5->clear();
    ui->writer_lineEdit_5->clear();
    ui->category_lineEdit_5->clear();
    ui->issue_lineEdit->clear();
    ui->exist_lineEdit_5->clear();
    ui->pages_lineEdit_5->clear();
    ui->pDate_lineEdit_5->clear();
    ui->bookID_search_Edit_5->clear();
    ui->edit_faild_5->hide();
    ui->edit_notFound_5->hide();
    ui->t_error_5->hide();
    ui->w_error_5->hide();
    ui->c_error_5->hide();
    ui->pD_error_5->hide();
    ui->p_error_5->hide();
    ui->i_error->hide();
    ui->frame_24->hide();
    ui->S_table_14->setRowCount(0);
    count_1 = 1;
}

void MainWindow::on_search_edit_5_clicked() {
    Magazine temp;
    bool flag;
    ui->search_edit_5->setDisabled(true);
    ui->bookID_search_Edit_5->setDisabled(true);
    std::string id = ui->bookID_search_Edit_5->text().toStdString();
    flag = temp.search_edit(id, ui->save_BID_5, ui->title_lineEdit_5, ui->writer_lineEdit_5, ui->category_lineEdit_5, ui->pDate_lineEdit_5,
                            ui->pages_lineEdit_5, ui->issue_lineEdit, ui->exist_lineEdit_5, ui->save_view_5, ui->save_borrow_5);

    ui->frame_24->hide();
    ui->S_table_14->setRowCount(0);
    ui->title_search_4->clear();
    count_1 = 1;
    if(flag) {
        ui->frame_37->show();
        ui->frame_38->hide();
        ui->t_error_5->hide();
        ui->w_error_5->hide();
        ui->c_error_5->hide();
        ui->pD_error_5->hide();
        ui->p_error_5->hide();
        ui->i_error->hide();
    } else {
        ui->edit_notFound_5->show();
        ui->edit_notFound_5->setText("Book Not Found!, Try Searching it First.");
        ui->frame_38->show();
    }
}

void MainWindow::on_search_title_4_clicked() {
    ui->S_table_14->setRowCount(0);
    Magazine myBook;
    std::string title_t = ui->title_search_4->text().toStdString();
    myBook.searchBook(title_t, ui->S_table_14);
}

void MainWindow::on_cancelEdit_5_clicked() {
    ui->frame_37->hide();
    ui->title_lineEdit_5->clear();
    ui->writer_lineEdit_5->clear();
    ui->category_lineEdit_5->clear();
    ui->issue_lineEdit->clear();
    ui->exist_lineEdit_5->clear();
    ui->pages_lineEdit_5->clear();
    ui->pDate_lineEdit_5->clear();
    ui->search_edit_5->setEnabled(true);
    ui->bookID_search_Edit_5->setEnabled(true);
    ui->t_error_5->hide();
    ui->w_error_5->hide();
    ui->c_error_5->hide();
    ui->pD_error_5->hide();
    ui->p_error_5->hide();
    ui->i_error->hide();
}

void MainWindow::on_confirm_edit_5_clicked() {
    bool success;
    std::string i_id = ui->save_BID_5->text().toStdString();
    std::string t_title = ui->title_lineEdit_5->text().toStdString();
    std::string w_writer = ui->writer_lineEdit_5->text().toStdString();
    std::string c_category = ui->category_lineEdit_5->text().toStdString();
    std::string p_PDate = ui->pDate_lineEdit_5->text().toStdString();
    std::string pa_pages = ui->pages_lineEdit_5->text().toStdString();
    std::string i_issue = ui->issue_lineEdit->text().toStdString();
    bool s_situation = (ui->exist_lineEdit_5->text().toStdString()) == "YES" ? true : false;
    std::string v_view = ui->save_view_5->text().toStdString();
    std::string b_borrow = ui->save_borrow_5->text().toStdString();


    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid =(stoi(pa_pages) > 0);
    bool isIssueValid = Validation::isValidIssue(i_issue);

    if(!isTitleValid) {
        ui->t_error_5->setText("It must be (a-z)/(A-Z).");
        ui->t_error_5->show();

    } else {
        ui->t_error_5->hide();
        if(!isWriterValid) {
            ui->w_error_5->setText("It must be (a-z)/(A-Z).");
            ui->w_error_5->show();

        } else {
            ui->w_error_5->hide();
            if(!isCategoryValid) {
                ui->c_error_5->setText("It must be (a-z)/(A-Z).");
                ui->c_error_5->show();

            } else {
                ui->c_error_5->hide();
                if(!isPDateValid) {
                    ui->pD_error_5->setText("Enter a past Date.");
                    ui->pD_error_5->show();

                } else {
                    ui->pD_error_5->hide();
                    if(!isPagesValid) {
                        ui->p_error_5->setText("It must be an integer and > 0.");
                        ui->p_error_5->show();

                    } else {
                        ui->p_error_5->hide();
                        if(!isIssueValid) {
                            ui->i_error->setText("It must be Between 1-10.");
                            ui->i_error->show();

                        } else {
                            ui->i_error->hide();
                            Magazine book;
                            success = book.editBook(i_id,t_title, w_writer, c_category, p_PDate, pa_pages, s_situation, i_issue, v_view, b_borrow);
                        }
                    }
                }
            }
        }
    }

    if(success) {
        ui->frame_23->show();
        ui->frame_37->hide();
        ui->title_lineEdit_5->clear();
        ui->writer_lineEdit_5->clear();
        ui->category_lineEdit_5->clear();
        ui->issue_lineEdit->clear();
        ui->exist_lineEdit_5->clear();
        ui->pages_lineEdit_5->clear();
        ui->pDate_lineEdit_5->clear();
        ui->bookID_search_Edit_5->clear();
        ui->search_edit_5->setEnabled(true);
        ui->bookID_search_Edit_5->setEnabled(true);
    } else {
        ui->edit_notFound_5->hide();
        ui->edit_faild_5->show();
        ui->edit_faild_5->setText("Couldn't Edit The Book, Try Again.");
        ui->frame_38->show();
    }
}

void MainWindow::on_OK_edit_9_clicked() {
    ui->frame_23->hide();
    ui->search_edit_5->setEnabled(true);
    ui->bookID_search_Edit_5->setEnabled(true);
}

void MainWindow::on_OK_edit_8_clicked() {
    ui->frame_38->hide();
    ui->edit_faild_5->hide();
    ui->search_edit_5->setEnabled(true);
    ui->bookID_search_Edit_5->setEnabled(true);
}

/* --------------------------------------*/
void MainWindow::on_Back_Edit_4_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    ui->title_search_5->clear();
    ui->frame_42->hide();
    ui->frame_44->hide();
    ui->search_edit_6->setEnabled(true);
    ui->bookID_search_Edit_6->setEnabled(true);
    ui->title_lineEdit_6->clear();
    ui->writer_lineEdit_6->clear();
    ui->category_lineEdit_6->clear();
    ui->exist_lineEdit_6->clear();
    ui->pages_lineEdit_6->clear();
    ui->pDate_lineEdit_6->clear();
    ui->bookID_search_Edit_6->clear();
    ui->edit_faild_6->hide();
    ui->edit_notFound_6->hide();
    ui->t_error_6->hide();
    ui->w_error_6->hide();
    ui->c_error_6->hide();
    ui->pD_error_6->hide();
    ui->p_error_6->hide();
    ui->frame_26->hide();
    ui->S_table_15->setRowCount(0);
    count_2 = 1;
}

void MainWindow::on_search_Title_Edit_4_clicked() {
    bool checked = count_2 % 2 == 0 ? false : true;
    if(checked) {
        ui->frame_41->hide();
        ui->frame_42->hide();
        ui->frame_44->hide();
        ui->frame_26->show();
        ui->search_edit_6->setEnabled(true);
        ui->bookID_search_Edit_6->setEnabled(true);
    } else {
        ui->frame_26->hide();
        ui->search_edit_6->setEnabled(true);
        ui->bookID_search_Edit_6->setEnabled(true);
    }
    count_2++;
}

void MainWindow::on_MainMenu_Edit_4_clicked() {
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->title_search_5->clear();
    ui->frame_42->hide();
    ui->frame_44->hide();
    ui->search_edit_6->setEnabled(true);
    ui->bookID_search_Edit_6->setEnabled(true);
    ui->title_lineEdit_6->clear();
    ui->writer_lineEdit_6->clear();
    ui->category_lineEdit_6->clear();
    ui->exist_lineEdit_6->clear();
    ui->pages_lineEdit_6->clear();
    ui->pDate_lineEdit_6->clear();
    ui->bookID_search_Edit_6->clear();
    ui->edit_faild_6->hide();
    ui->edit_notFound_6->hide();
    ui->t_error_6->hide();
    ui->w_error_6->hide();
    ui->c_error_6->hide();
    ui->pD_error_6->hide();
    ui->p_error_6->hide();
    ui->frame_26->hide();
    ui->S_table_15->setRowCount(0);
    count_2 = 1;
}

void MainWindow::on_search_edit_6_clicked() {
    ReferenceBook temp;
    bool flag;
    ui->search_edit_6->setDisabled(true);
    ui->bookID_search_Edit_6->setDisabled(true);
    std::string id = ui->bookID_search_Edit_6->text().toStdString();
    flag = temp.search_edit(id, ui->save_BID_6, ui->title_lineEdit_6, ui->writer_lineEdit_6, ui->category_lineEdit_6, ui->pDate_lineEdit_6,
                            ui->pages_lineEdit_6, ui->exist_lineEdit_6, ui->save_view_6, ui->save_borrow_6);

    ui->frame_26->hide();
    ui->S_table_15->setRowCount(0);
    ui->title_search_5->clear();
    count_2 = 1;
    if(flag) {
        ui->frame_42->show();
        ui->frame_44->hide();
        ui->t_error_6->hide();
        ui->w_error_6->hide();
        ui->c_error_6->hide();
        ui->pD_error_6->hide();
        ui->p_error_6->hide();
    } else {
        ui->edit_notFound_6->show();
        ui->edit_notFound_6->setText("Book Not Found!, Try Searching it First.");
        ui->frame_44->show();
    }
}

void MainWindow::on_search_title_5_clicked() {
    ui->S_table_15->setRowCount(0);
    ReferenceBook myBook;
    std::string title_t = ui->title_search_5->text().toStdString();
    myBook.searchBook(title_t, ui->S_table_15);
}

void MainWindow::on_cancelEdit_6_clicked() {
    ui->frame_42->hide();
    ui->title_lineEdit_6->clear();
    ui->writer_lineEdit_6->clear();
    ui->category_lineEdit_6->clear();
    ui->exist_lineEdit_6->clear();
    ui->pages_lineEdit_6->clear();
    ui->pDate_lineEdit_6->clear();
    ui->search_edit_6->setEnabled(true);
    ui->bookID_search_Edit_6->setEnabled(true);
    ui->t_error_6->hide();
    ui->w_error_6->hide();
    ui->c_error_6->hide();
    ui->pD_error_6->hide();
    ui->p_error_6->hide();
}

void MainWindow::on_confirm_edit_6_clicked() {
    bool success;
    std::string i_id = ui->save_BID_6->text().toStdString();
    std::string t_title = ui->title_lineEdit_6->text().toStdString();
    std::string w_writer = ui->writer_lineEdit_6->text().toStdString();
    std::string c_category = ui->category_lineEdit_6->text().toStdString();
    std::string p_PDate = ui->pDate_lineEdit_6->text().toStdString();
    std::string pa_pages = ui->pages_lineEdit_6->text().toStdString();
    bool s_situation = (ui->exist_lineEdit_6->text().toStdString()) == "YES" ? true : false;
    std::string v_view = ui->save_view_6->text().toStdString();
    std::string b_borrow = ui->save_borrow_6->text().toStdString();

    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid =Validation::isValidPages(cleanString(pa_pages));

    if(!isTitleValid) {
        ui->t_error_6->setText("It must be (a-z)/(A-Z).");
        ui->t_error_6->show();

    } else {
        ui->t_error_6->hide();
        if(!isWriterValid) {
            ui->w_error_6->setText("It must be (a-z)/(A-Z).");
            ui->w_error_6->show();

        } else {
            ui->w_error_6->hide();
            if(!isCategoryValid) {
                ui->c_error_6->setText("It must be (a-z)/(A-Z).");
                ui->c_error_6->show();

            } else {
                ui->c_error_6->hide();
                if(!isPDateValid) {
                    ui->pD_error_6->setText("Enter a past Date.");
                    ui->pD_error_6->show();

                } else {
                    ui->pD_error_6->hide();
                    if(!isPagesValid) {
                        ui->p_error_6->setText("It must be an integer and > 0.");
                        ui->p_error_6->show();

                    } else {
                        ui->p_error_6->hide();
                        ReferenceBook book;
                        success = book.editBook(i_id,t_title, w_writer, c_category, p_PDate, pa_pages, s_situation, v_view, b_borrow);
                    }
                }
            }
        }
    }

    if(success) {
        ui->frame_41->show();
        ui->frame_42->hide();
        ui->title_lineEdit_6->clear();
        ui->writer_lineEdit_6->clear();
        ui->category_lineEdit_6->clear();
        ui->exist_lineEdit_6->clear();
        ui->pages_lineEdit_6->clear();
        ui->pDate_lineEdit_6->clear();
        ui->bookID_search_Edit_6->clear();
        ui->search_edit_6->setEnabled(true);
        ui->bookID_search_Edit_6->setEnabled(true);
    } else {
        ui->edit_notFound_6->hide();
        ui->edit_faild_6->show();
        ui->edit_faild_6->setText("Couldn't Edit The Book, Try Again.");
        ui->frame_44->show();
    }
}

void MainWindow::on_OK_edit_10_clicked() {
    ui->frame_41->hide();
    ui->search_edit_6->setEnabled(true);
    ui->bookID_search_Edit_6->setEnabled(true);
}

void MainWindow::on_OK_edit_11_clicked() {
    ui->frame_44->hide();
    ui->edit_faild_6->hide();
    ui->search_edit_6->setEnabled(true);
    ui->bookID_search_Edit_6->setEnabled(true);
}

/* -------------------------------------------------------------------------------------------------------*/
