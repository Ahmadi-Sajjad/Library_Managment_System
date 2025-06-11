#include "Mainwindow_Class.hpp"
#include "include/Validation_Class.hpp"
#include "ui_mainwindow.h"
using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_librarianLoginAttempts = 3;
    m_regularLoginAttempts = 3;
    ui->signUp_success_regular->hide();
    ui->signUp_success_librarian->hide();
}

MainWindow::~MainWindow()
{
    delete ui;
}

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

void MainWindow::on_back_regular_login_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
    ui->username_regular->clear();
    ui->password_regular->clear();
}

void MainWindow::on_back_librarian_login_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
    ui->username_librarian->clear();
    ui->password_librarian->clear();
}

void MainWindow::on_login_librarian_login_clicked()
{
    QString qUserName = ui->username_librarian->text();
    std::string userName = qUserName.toStdString();
    QString qPassword = ui->password_librarian->text();
    std::string password = qPassword.toStdString();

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

void MainWindow::on_login_regular_login_clicked()
{
    QString qUserName = ui->username_regular->text();
    std::string userName = qUserName.toStdString();
    QString qPassword = ui->password_regular->text();
    std::string password = qPassword.toStdString();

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

void MainWindow::on_Sback_regular_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
}

void MainWindow::on_signUpRegular_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(5);
    }
}

void MainWindow::on_Sback_librarian_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
}

void MainWindow::on_signUpLibrarian_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(6);
    }
}

void MainWindow::on_signUp_regular_clicked()
{
    QString qname = ui->Sname_regular->text();
    std::string name = qname.toStdString();
    QString qlastName = ui->Slastname_regular->text();
    std::string lastName = qlastName.toStdString();
    QString qUserName = ui->Susername_regular->text();
    std::string userName = qUserName.toStdString();
    QString qPassword = ui->Spassword_regular->text();
    std::string password = qPassword.toStdString();

    bool isNameValid = Validation::isValidName(name);
    bool islastNameValid = Validation::isValidName(lastName);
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

void MainWindow::on_signUp_librarian_clicked()
{
        QString qname = ui->Sname_librarian->text();
        std::string name = qname.toStdString();
        QString qlastName = ui->Slastname_librarian->text();
        std::string lastName = qlastName.toStdString();
        QString qUserName = ui->Susername_librarian->text();
        std::string userName = qUserName.toStdString();
        QString qPassword = ui->Spassword_librarian->text();
        std::string password = qPassword.toStdString();

        bool isNameValid = Validation::isValidName(name);
        bool islastNameValid = Validation::isValidName(lastName);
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

void MainWindow::on_L_logout_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
}

void MainWindow::on_R_logout_clicked()
{
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
}

