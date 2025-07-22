#include "include/Log_And_Validation_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"
#include "Mainwindow_Class.hpp"
#include "ui_mainwindow.h"
#include <filesystem>
#include <QIcon>
#include <QTableView>
#include <QFile>
#include <QTextStream>
#include <QList>
#include <QStandardItemModel>
#include <QSettings>

using namespace std;
namespace fs = std::filesystem;

int MainWindow::count = 1;
int MainWindow::count_1 = 1;
int MainWindow::count_2 = 1;
int MainWindow::count_3 = 1;
int MainWindow::count_4 = 1;
int MainWindow::count_5 = 1;
int MainWindow::count_6 = 1;
int MainWindow::count_7 = 1;
int MainWindow::count_8 = 1;
bool MainWindow::isFromRegularUser = false;
bool MainWindow::isLightTheme = true;

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    initializeSettings();

    setFixedSize(this->size());
    setWindowIcon(QIcon(":/icons/main_icon.png"));

    gold_star = QIcon(":/icons/gold_star.png");
    black_star = QIcon(":/icons/star_black_outline.png");
    white_star = QIcon(":/icons/star_white_outline.png");

    ui->star1->setIcon(gold_star);
    ui->star2->setIcon(gold_star);
    ui->star3->setIcon(gold_star);
    ui->star4->setIcon(gold_star);
    ui->star5->setIcon(gold_star);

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
    ui->dump->hide();
    ui->dump_1->hide();
    ui->id_notFound_book->hide();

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

    ui->frame_47->hide();
    ui->frame_48->hide();
    ui->frame_49->hide();
    ui->frame_51->hide();

    ui->frame_53->hide();
    ui->frame_55->hide();
    ui->frame_56->hide();
    ui->frame_57->hide();

    ui->frame_33->hide();
    ui->Edit_fine->setDisabled(true);
    ui->waive_amount->setDisabled(true);

    ui->frame_60->hide();
    ui->error_number_2->hide();
    ui->error_key_2->hide();
    ui->frame_66->hide();

    ui->errorTitleAsearch->hide();
    ui->errorWriterAsearch->hide();
    ui->errorCategoryAsearch->hide();

    ui->errorTitleAsearch_2->hide();
    ui->errorWriterAsearch_2->hide();
    ui->errorCategoryAsearch_2->hide();

    ui->error_name->hide();
    ui->error_lastName->hide();
    ui->error_userName->hide();
    ui->error_password->hide();
    ui->bookBorrowed->hide();
    ui->bookUnavailable->hide();
    ui->bookUnavailable_2->hide();
    ui->error_fileSystem->hide();
    ui->reserveSuccess->hide();
    ui->alreadyInInventory->hide();

    ui->Bnext->setDisabled(true);
    ui->label_40->hide();
    ui->error_number->hide();
    ui->frame_62->hide();
    ui->frame_63->hide();
    ui->frame_64->hide();

    ui->frame_67->hide();
    ui->frame_68->hide();
    ui->label_265->hide();
    ui->label_266->hide();
    ui->widget_151->hide();

    ui->cancelReservation->hide();
    ui->frame_69->hide();
    ui->BookNotFound->hide();
    ui->reserveCancelSuccess->hide();

    ui->Borrow_Reserve_error->hide();
    ui->widget_168->hide();
    ui->label_277->hide();
    ui->fine_error->hide();

    ui->frame_71->hide();
    ui->frame_72->hide();

    ui->saveChanges->setDisabled(true);
    ui->loanDaysSpinBox->setMinimum(1);
    ui->expirySpinBox->setMinimum(1);
    ui->maxBorrowSpinBox->setMinimum(1);
    ui->maxReserveSpinBox->setMinimum(0);
    ui->fineTextBookSpinBox->setMinimum(0.0);
    ui->fineMagazineSpinBox->setMinimum(0.0);
    ui->changesSuccess->hide();
    ui->label_339->hide();

    ui->EsettingName->hide();
    ui->EsettingLastName->hide();
    ui->EsettingUserName->hide();
    ui->saveChanges_2->setDisabled(true);
    ui->changesSuccess_2->hide();

    fs::create_directories("CSVs Files");
    fs::create_directories("CSVs Files/Book");
    fs::create_directories("CSVs Files/Book/BIDs");
    fs::create_directories("CSVs Files/General");
    fs::create_directories("CSVs Files/Logs");
    fs::create_directories("CSVs Files/Regular Users");
    fs::create_directories("CSVs Files/Regular Users/Reserve");
    fs::create_directories("CSVs Files/Regular Users/Borrow");
    fs::create_directories("CSVs Files/Regular Users/Loan History");

    MainWindow::loadIDs();

}

MainWindow::~MainWindow() {
    delete ui;
    MainWindow::saveIDs();
}

void MainWindow::initializeSettings() {
    QString settingsPath = "settings.ini";

    if (!QFile::exists(settingsPath)) {
        QSettings settings(settingsPath, QSettings::IniFormat);

        settings.beginGroup("LibraryRules");
        settings.setValue("MaxLoanDays", 14);
        settings.setValue("FinePerDay_TextBook", 5.0);
        settings.setValue("FinePerDay_Magazine", 2.0);
        settings.setValue("ReservationExpiryHours", 24);
        settings.setValue("MaxBorrowAmount", 5);
        settings.setValue("MaxReservationQueue", 10);
        settings.endGroup();

        settings.beginGroup("Paths");
        settings.setValue("ID_File", "CSVs Files/General/IDs.csv");
        settings.setValue("UserFile", "CSVs Files/General/RegularUsers.csv");
        settings.setValue("LibrarianFile", "CSVs Files/General/Librarians.csv");
        settings.setValue("BorrowDir", "CSVs Files/Regular Users/Borrow/");
        settings.setValue("ReserveDir", "CSVs Files/Regular Users/Reserve/");
        settings.setValue("LoanHistoryDir", "CSVs Files/Regular Users/Loan History/");
        settings.setValue("Book_TextBook_File", "CSVs Files/Book/AddTextBook.csv");
        settings.setValue("Book_Magazine_File", "CSVs Files/Book/AddMagazine.csv");
        settings.setValue("Book_ReferenceBook_File", "CSVs Files/Book/AddReferenceBook.csv");
        settings.setValue("LogDir", "CSVs Files/Logs/");
        settings.setValue("BookIDs", "CSVs Files/Book/BIDs/");
        settings.endGroup();

        settings.beginGroup("Security");
        settings.setValue("SignUpKey", "Ahmadi");
        settings.setValue("BalanceKey", "Ahmadi");
        settings.endGroup();

        settings.sync();
    }
}

string cleanString(const string &s);

string doubleFormat(const string& number_string);

string levelToString(UserLevel level);

void MainWindow::saveIDs() {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string idFilePath = settings.value("Paths/ID_File", "CSVs Files/General/IDs.csv").toString().toStdString();
    int last_UID = RegularUser::getLastUserID();
    int last_BID = Book::getLastBookID();

    std::ofstream outputFile(idFilePath);
    if (outputFile.is_open()) {
        Logger::getInstance().log(INFO, "ID_Management", "Saving last IDs. BookID: BI" + to_string(last_BID) + ", UserID: " + to_string(last_UID));

        outputFile << "Book ID,User ID\n";
        outputFile << last_BID << "," << last_UID << ",\n";
        outputFile.close();
    } else {
        Logger::getInstance().log(ERROR, "ID_Management", "Failed to open IDs.csv for saving.");
    }
}

void MainWindow::loadIDs() {
    QSettings settings("settings.ini", QSettings::IniFormat);
    string idFilePath = settings.value("Paths/ID_File", "CSVs Files/General/IDs.csv").toString().toStdString();

    ifstream inputFile(idFilePath);
    if (inputFile.is_open()) {
        string line;
        string last_BID_str, last_UID_str;

        getline(inputFile, line);

        if (getline(inputFile, line)) {
            stringstream ss(line);
            getline(ss, last_BID_str, ',');
            getline(ss, last_UID_str, ',');

            try {
                int last_BID = stoi(last_BID_str);
                int last_UID = stoi(last_UID_str);
                Book::setFirstBookID(last_BID);
                RegularUser::setFirstUserID(last_UID);

                Logger::getInstance().log(INFO, "ID_Management", "Successfully loaded IDs. BookID set to: BI" + last_BID_str + ", UserID set to: " + last_UID_str);
            } catch (const invalid_argument& ia) {
                Logger::getInstance().log(WARNING, "ID_Management", "Corrupt data in IDs.csv. Using default IDs (1000).");

                Book::setFirstBookID(1000);
                RegularUser::setFirstUserID(1000);
            }
        }
        inputFile.close();
    } else {
        Logger::getInstance().log(WARNING, "ID_Management", "IDs.csv not found. Using default IDs (1000).");
        Book::setFirstBookID(1000);
        RegularUser::setFirstUserID(1000);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 0
void MainWindow::on_regularusersButton_clicked() {
    Logger::getInstance().log(INFO, "UINavigation", "Navigated to Regular User login page; attempts reset.");
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
    m_regularLoginAttempts = 3;
    ui->login_regular_login->setEnabled(true);
    ui->attempts_regular->hide();
}

void MainWindow::on_librariansButton_clicked() {
    Logger::getInstance().log(INFO, "UINavigation", "Navigated to Librarian login page; attempts reset.");
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
    m_librarianLoginAttempts = 3;
    ui->login_librarian_login->setEnabled(true);
    ui->attempts_librarian->hide();
}

void MainWindow::on_themeToggle_clicked() {
    if (isLightTheme) {
        loadStyleSheet(":/styles/dark_theme.qss");
        Logger::getInstance().log(INFO, "Appearance", "Theme toggled to DarkMode.");
        // You could also change the button's icon here
        // ui->toggleThemeButton->setIcon(QIcon(":/icons/moon.png"));
    } else {
        loadStyleSheet(":/styles/light_theme.qss");
        Logger::getInstance().log(INFO, "Appearance", "Theme toggled to LightMode.");
        // ui->toggleThemeButton->setIcon(QIcon(":/icons/sun.png"));
    }
    isLightTheme = !isLightTheme;
}

void MainWindow::loadStyleSheet(const QString &sheetName) {
    QFile file(sheetName);
    if (file.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&file);
        QString styleSheet = stream.readAll();
        qApp->setStyleSheet(styleSheet);
        file.close();

        Logger::getInstance().log(DEBUG, "Appearance", "Successfully loaded stylesheet: " + sheetName.toStdString());
    } else {
        Logger::getInstance().log(ERROR, "Appearance", "Failed to open stylesheet file: " + sheetName.toStdString());
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 1
void MainWindow::on_loginRegular_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(4);
    }
    ui->error_login_regular->hide();
}

void MainWindow::on_backRegular_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(0);
    }
}

void MainWindow::on_signUpRegular_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(5);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 2
void MainWindow::on_loginLibrarian_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(3);
    }
    ui->error_login_librarian->hide();
}

void MainWindow::on_backLibrarian_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(0);
    }
}

void MainWindow::on_signUpLibrarian_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(6);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 3
void MainWindow::on_back_librarian_login_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
    ui->username_librarian->clear();
    ui->password_librarian->clear();
}

void MainWindow::on_login_librarian_login_clicked() {
    Librarian user;
    string userName = ui->username_librarian->text().toStdString();
    string password = ui->password_librarian->text().toStdString();
    string userID = user.getUserID(userName);

    Logger::getInstance().log(INFO, "Authentication", "Librarian login attempt for user: " + userName);

    bool isUsernameValid = user.doseUserNameExist(userName, 1) && !(userName.empty());
    bool isPasswordValid = user.dosePasswordMatch(userName, password) && !(password.empty());

    if (!isUsernameValid) {
        Logger::getInstance().log(WARNING, "Authentication", "Librarian login failed for '" + userName + "': Username does not exist.");
        ui->error_login_librarian->setText("Username does not exist.");
        ui->error_login_librarian->show();
    } else {
        ui->error_login_librarian->hide();

        if (isPasswordValid) {
            ui->wrong_pass_librarian->hide();
            ui->attempts_librarian->hide();

            Logger::getInstance().log(INFO, "Authentication", "Librarian '" + userName + "' (ID: " + userID + ") logged in successfully.");

            m_librarianLoginAttempts = 3;

            if (ui->stackedWidget) {
                ui->stackedWidget->setCurrentIndex(8);
            }
            ui->librarian_userName->setText(QString::fromStdString(userName));
            ui->userID_librarian->setText(QString::fromStdString(userID));

            ui->frame_menu_2->hide();
            count_8 = 1;

            string r_role = cleanString(levelToString(Librarian::set_get_level(userID, GET, ACCOUNTANT)));
            string role = r_role == "HeadLibrarian" ? "Head Librarian" : r_role;
            ui->librarian_role->clear();
            ui->librarian_role->setText(QString::fromStdString(role));

        } else {
            m_librarianLoginAttempts--;

            Logger::getInstance().log(WARNING, "Authentication", "Incorrect password for librarian '" + userName + "'. " + to_string(m_librarianLoginAttempts) + " attempts remaining.");

            ui->password_librarian->clear();

            if (m_librarianLoginAttempts > 0) {
                QString message = QString("Wrong Password. %1 attempts left.").arg(m_librarianLoginAttempts);
                ui->wrong_pass_librarian->setText(message);
                ui->wrong_pass_librarian->show();
            } else {

                Logger::getInstance().log(ERROR, "Security", "Librarian account '" + userName + "' locked due to too many failed attempts.");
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
void MainWindow::on_back_regular_login_clicked() {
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

    Logger::getInstance().log(INFO, "Authentication", "Regular User login attempt for user: " + userName);

    bool isUsernameValid = user.doseUserNameExist(userName, 2) && !(userName.empty());
    bool isPasswordValid = user.dosePasswordMatch(userName, password) && !(password.empty());

    if (!isUsernameValid) {
        Logger::getInstance().log(WARNING, "Authentication", "Regular User login failed for '" + userName + "': Username does not exist.");
        ui->error_login_regular->setText("Username does not exist.");
        ui->error_login_regular->show();
    } else {
        ui->error_login_regular->hide();

        if (isPasswordValid) {
            string userID = user.getUserID(userName);
            Logger::getInstance().log(INFO, "Authentication", "Regular User '" + userName + "' (ID: " + userID + ") logged in successfully.");

            ui->wrong_pass_regular->hide();
            ui->attempts_regular->hide();
            ui->password_regular->clear();
            m_regularLoginAttempts = 3;
            ui->frame_menu->hide();
            count_5 = 1;

            if (ui->stackedWidget) {
                ui->stackedWidget->setCurrentIndex(7);
            }
            ui->regular_userName->setText(QString::fromStdString(userName));
            ui->userID_regular->clear();
            ui->userID_regular->setText(QString::fromStdString(userID));

        } else {
            string userID = user.getUserID(userName);
            m_regularLoginAttempts--;
            Logger::getInstance().log(WARNING, "Authentication", "Incorrect password for user '" + userName + "' (ID: " + userID + "). " + to_string(m_regularLoginAttempts) + " attempts remaining.");

            ui->password_regular->clear();

            if (m_regularLoginAttempts > 0) {
                QString message = QString("Wrong Password. %1 attempts left.").arg(m_regularLoginAttempts);
                ui->wrong_pass_regular->setText(message);
                ui->wrong_pass_regular->show();
            } else {
                Logger::getInstance().log(ERROR, "Security", "Regular User account '" + userName + "' (ID: " + userID + ") locked due to too many failed attempts.");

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
void MainWindow::on_Sback_regular_clicked() {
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

    Logger::getInstance().log(INFO, "AccountCreation", "Attempting to create a new regular user account with username: " + userName);

    bool isNameValid = Validation::isValidString(name);
    bool islastNameValid = Validation::isValidString(lastName);
    bool isUsernameValid = Validation::isValidUserName(userName);
    bool isPasswordValid = Validation::isValidPassword(password);

    if(!isNameValid) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Sign-up for '" + userName + "' failed: Invalid first name.");
        ui->error_name_regular->setText("It must be (a-z)/(A-Z).");
        ui->error_name_regular->show();

    } else { ui->error_name_regular->hide(); }

    if(!islastNameValid) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Sign-up for '" + userName + "' failed: Invalid last name.");
        ui->error_lastname_regular->setText("It must be (a-z)/(A-Z).");
        ui->error_lastname_regular->show();

    } else { ui->error_lastname_regular->hide(); }

    if(!isUsernameValid) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Sign-up for '" + userName + "' failed: Invalid username format.");
        ui->error_Susername_regular->setText("It must be 5 to 16 digits.");
        ui->error_Susername_regular->show();

    } else if(user.doseUserNameExist(userName, 2)) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Sign-up for '" + userName + "' failed: Username already exists.");
        ui->error_Susername_regular->setText("UserName already Taken.");
        ui->error_Susername_regular->show();

    } else { ui->error_Susername_regular->hide(); }

    if(!isPasswordValid) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Sign-up for '" + userName + "' failed: Invalid password format.");
        ui->Swrong_pass_regular->setText("It must be at least 5 digit.");
        ui->Swrong_pass_regular->show();

    } else { ui->Swrong_pass_regular->hide(); }

    if(isNameValid && islastNameValid && isUsernameValid && isPasswordValid && !user.doseUserNameExist(userName, 2)) {
        ui->frame_signUp_regular->hide();
        ui->signUp_success_regular->show();
        success = user.addUser(name, lastName, userName, password);

        if(success) {
            Logger::getInstance().log(INFO, "AccountCreation", "Successfully created new regular user account: " + userName);
            ui->label_8->show();
            ui->label_138->hide();
        } else {
            Logger::getInstance().log(ERROR, "AccountCreation", "Failed to add user '" + userName + "' to CSV file.");
            ui->label_8->hide();
            ui->label_138->setText("Error Signing Up, Please Try again.");
            ui->label_138->show();
        }
        ui->signUp_success_regular->show();
    }
}

void MainWindow::on_MainMenu_regular_clicked() {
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
void MainWindow::on_Sback_librarian_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
    ui->Sname_librarian->clear();
    ui->Slastname_librarian->clear();
    ui->Susername_librarian->clear();
    ui->Spassword_librarian->clear();
    ui->SKey->clear();
    ui->comboBox_Role->setCurrentIndex(0);
}

void MainWindow::on_signUp_librarian_clicked() {
    bool success = false;
    Librarian user;
    string name = ui->Sname_librarian->text().toStdString();
    string lastName = ui->Slastname_librarian->text().toStdString();
    string userName = ui->Susername_librarian->text().toStdString();
    string password = ui->Spassword_librarian->text().toStdString();
    string r_role = ui->comboBox_Role->currentText().toStdString();
    string key = ui->SKey->text().toStdString();

    QSettings settings("settings.ini", QSettings::IniFormat);
    string correctKey = settings.value("Security/SignUpKey", "default_key").toString().toStdString();

    Logger::getInstance().log(INFO, "AccountCreation", "Attempting to create a new librarian account with username: " + userName);

    bool isNameValid = Validation::isValidString(name);
    bool islastNameValid = Validation::isValidString(lastName);
    bool isUsernameValid = Validation::isValidUserName(userName);
    bool isPasswordValid = Validation::isValidPassword(password);

    if (!isNameValid) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Librarian sign-up for '" + userName + "' failed: Invalid first name.");
        ui->error_name_librarian->setText("It must be (a-z)/(A-Z).");
        ui->error_name_librarian->show();
        ui->Sname_librarian->clear();
    } else {
        ui->error_name_librarian->hide();
    }

    if (!islastNameValid) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Librarian sign-up for '" + userName + "' failed: Invalid last name.");
        ui->error_lastname_librarian->setText("It must be (a-z)/(A-Z).");
        ui->error_lastname_librarian->show();
        ui->Slastname_librarian->clear();
    } else {
        ui->error_lastname_librarian->hide();
    }

    if (!isUsernameValid) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Librarian sign-up for '" + userName + "' failed: Invalid username format.");
        ui->error_Susername_librarian->setText("It must be 5 to 16 digits.");
        ui->error_Susername_librarian->show();

    } else if (user.doseUserNameExist(userName, 1)) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Librarian sign-up for '" + userName + "' failed: Username already exists.");
        ui->error_Susername_librarian->setText("UserName already Taken.");
        ui->error_Susername_librarian->show();
    } else {
        ui->error_Susername_librarian->hide();
    }

    if (!isPasswordValid) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Librarian sign-up for '" + userName + "' failed: Invalid password format.");
        ui->Swrong_pass_librarian->setText("It must be at least 5 digit.");
        ui->Swrong_pass_librarian->show();
    } else {
        ui->Swrong_pass_librarian->hide();
    }

    if(r_role.empty()) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Librarian sign-up for '" + userName + "' failed: No role selected.");
        ui->Srole_error->setText("Select a Role.");
        ui->Srole_error->show();
    } else {
        ui->Srole_error->hide();
    }

    if(key.empty()) {
        Logger::getInstance().log(WARNING, "AccountCreation", "Librarian sign-up for '" + userName + "' failed: No security key entered.");
        ui->Skey_error->clear();
        ui->Skey_error->setText("Enter the Key.");
        ui->Skey_error->show();
    } else {
        ui->Skey_error->hide();
        if(cleanString(key) != cleanString(correctKey)) {
            ui->Skey_error->clear();
            ui->Skey_error->setText("Wrong key.");
            ui->Skey_error->show();
        } else {
            ui->Skey_error->hide();
        }
    }

    if ((cleanString(key) == cleanString(correctKey)) && !r_role.empty() && isNameValid && islastNameValid && isUsernameValid && isPasswordValid && !user.doseUserNameExist(userName, 1)) {
        ui->frame_signUp_librarian->hide();
        success = user.addUser(name, lastName, userName, password, r_role);

        if (success) {
            Logger::getInstance().log(INFO, "AccountCreation", "Successfully created new librarian account: " + userName + " with role: " + r_role);
            ui->label_25->show();
            ui->label_139->hide();
            ui->SKey->clear();
            ui->comboBox_Role->setCurrentIndex(0);
        } else {
            Logger::getInstance().log(CRITICAL, "AccountCreation", "Failed to add librarian '" + userName + "' to CSV file. Check file permissions.");
            ui->label_25->hide();
            ui->label_139->setText("Error Signing Up, Please Try again.");
            ui->label_139->show();
        }
        ui->signUp_success_librarian->show();
    }
}

void MainWindow::on_MainMenu_librarian_clicked() {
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
// page 7
void MainWindow::on_L_logout_clicked() {
    ui->frame_menu_2->hide();
    count_8 = 1;

    string id = ui->userID_librarian->text().toStdString();
    Logger::getInstance().log(INFO, "Authentication", "Librarian logged out. ID: " + id);
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(0);
    }
    ui->username_librarian->clear();
    ui->password_librarian->clear();
}

void MainWindow::on_L_add_book_clicked() {
    ui->frame_menu_2->hide();
    count_8 = 1;
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(9);
    }
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
}

void MainWindow::on_L_User_managment_clicked() {
    ui->frame_menu_2->hide();
    count_8 = 1;
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(10);
    }
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
}

void MainWindow::on_L_fines_managment_clicked() {
    ui->frame_menu_2->hide();
    count_8 = 1;
    if(ui->stackedWidget_4) {
        ui->stackedWidget_4->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(14);
    }
}

void MainWindow::on_L_log_clicked() {
    ui->frame_menu_2->hide();
    count_8 = 1;
    string id = ui->userID_librarian->text().toStdString();
    Logger::getInstance().log(INFO, "UINavigation", "Librarian '" + id + "' navigated to the Log Viewer.");

    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(15);
    }
    if (ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(0);
    }

    UserLevel level = Librarian::set_get_level(id, GET, ACCOUNTANT);

    if (level != LEVEL_NOT_FOUND) {
        ui->comboBox->setCurrentIndex(0);
        this->updateLogFilterComboBox(level);

        Logger::getInstance().showLogs(ui->listlogs, level);
    } else {
        Logger::getInstance().log(CRITICAL, "UserDB", "Could not determine user level for librarian ID: " + id);
    }
}

void MainWindow::on_L_reports_clicked() {
    ui->frame_menu_2->hide();
    count_8 = 1;
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(15);
    }
    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(1);
    }
}

void MainWindow::on_menu_2_clicked() {
    bool showMenu = (count_8 % 2 == 0);
    if (showMenu) {
        ui->frame_menu_2->hide();
    } else {
        ui->frame_menu_2->show();
    }
    count_8++;
}

void MainWindow::on_deleteAccount_2_clicked() {
    ui->frame_71->show();
    ui->frame_menu_2->setDisabled(true);
    ui->frame_3->setDisabled(true);
    ui->menu_2->setDisabled(true);
}

void MainWindow::on_DCancel_2_clicked() {
    ui->frame_71->hide();
    ui->frame_menu_2->hide();
    count_8 = 1;
    ui->frame_menu_2->setEnabled(true);
    ui->frame_3->setEnabled(true);
    ui->menu_2->setEnabled(true);
}

void MainWindow::on_DConfirm_2_clicked() {
    this->on_menu_2_clicked();
    Librarian user;
    string id = ui->userID_librarian->text().toStdString();

    Logger::getInstance().log(WARNING, "AccountAction", "Librarian '" + id + "' has initiated self-account deletion.");

    ui->frame_71->hide();

    if(user.deleteUser(id, L_USER)) {
        Logger::getInstance().log(INFO, "AccountAction", "Librarian account '" + id + "' was successfully deleted. User logged out.");
        if(ui->stackedWidget) {
            ui->stackedWidget->setCurrentIndex(0);
        }
        ui->frame_menu_2->setEnabled(true);
        ui->frame_3->setEnabled(true);
        ui->menu_2->setEnabled(true);
    } else {
        Logger::getInstance().log(CRITICAL, "AccountAction", "Failed to delete librarian account for ID: '" + id + "'.");
        ui->frame_72->show();
    }
    ui->username_librarian->clear();
    ui->password_librarian->clear();
}

void MainWindow::on_DOK_2_clicked() {
    ui->frame_72->hide();
    ui->frame_menu_2->setEnabled(true);
    ui->frame_3->setEnabled(true);
    ui->menu_2->setEnabled(true);
}

void MainWindow::on_settings_clicked() {
    ui->frame_menu_2->hide();
    count_8 = 1;
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(16);
    }
    this->on_generalSettings_clicked();
}

/* -------------------------------------------------------------------------------------------------------*/
// page 8
void MainWindow::on_R_logout_clicked() {
    string id = ui->userID_regular->text().toStdString();
    Logger::getInstance().log(INFO, "Authentication", "Regular User logged out. ID: " + id);
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(0);
    }
    ui->username_regular->clear();
    ui->password_regular->clear();
    ui->frame_menu->hide();
    count_5 = 1;
}

void MainWindow::on_R_borrow_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(11);
    }
    ui->frame_menu->hide();
    count_5 = 1;
}

void MainWindow::on_bookShelf_clicked() {
    ui->label_B->show();
    ui->label_R->hide();
    ui->cancelReservation->hide();
    string uid = ui->userID_regular->text().toStdString();
    ui->B_R_table->setColumnCount(8);

    Logger::getInstance().log(INFO, "UserActivity", "User '" + uid + "' viewed their bookshelf (borrowed books).");

    QStringList headers;
    headers << "Book Type" << "ID" << "Title" << "Writer" << "Category" << "Publish Year" << "Pages" << "Rating";
    ui->B_R_table->setHorizontalHeaderLabels(headers);
    ui->B_R_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(12);
    }

    RegularUser user;
    user.showBorrow(uid, ui->B_R_table);
    ui->frame_menu->hide();
    count_5 = 1;
}

void MainWindow::on_R_popular_books_clicked() {
    ui->label_R_3->hide();
    ui->label_R_2->show();
    ui->widget_29->show();
    ui->filter->show();
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(13);
    }

    ui->popularBooks->setColumnCount(9);
    QStringList headers;
    headers << "Type" << "ID" << "Title" << "Writer" << "Category" << "Published" << "View" << "Borrow" << "Rating";
    ui->popularBooks->setHorizontalHeaderLabels(headers);
    ui->popularBooks->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    Logger::getInstance().log(DEBUG, "BookData", "Loading all books into the popular books table.");
    Book::showAllBooks(ui->popularBooks);

    ui->checkBox_1->setChecked(true);
    ui->frame_menu->hide();
    count_5 = 1;
}

void MainWindow::on_R_loan_history_clicked() {
    ui->label_R_3->show();
    ui->label_R_2->hide();
    ui->widget_29->hide();
    ui->filter->hide();
    string id = ui->userID_regular->text().toStdString();

    Logger::getInstance().log(INFO, "UserActivity", "User '" + id + "' viewed their loan history.");

    ui->popularBooks->setColumnCount(8);
    QStringList headers;
    headers << "Type" << "ID" << "Title" << "Writer" << "Category" << "Publish Year" << "Borrow Date" << "Return Date";
    ui->popularBooks->setHorizontalHeaderLabels(headers);
    ui->popularBooks->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(13);
    }

    RegularUser::showLoanHistory(id, ui->popularBooks);
    ui->frame_menu->hide();
    count_5 = 1;
}

void MainWindow::on_menu_clicked() {
    bool showMenu = (count_5 % 2 == 0);
    string id = ui->userID_regular->text().toStdString();

    double fine = 0.0;
    double balance = 0.0;
    RegularUser::moneyManagement(id, FINE, fine);
    RegularUser::moneyManagement(id, BALANCE, balance);

    string fineStr = doubleFormat(to_string(fine)) + " $";
    string balanceStr = doubleFormat(to_string(balance)) + " $";
    ui->P8_fine->setText(QString::fromStdString(cleanString(fineStr)));
    ui->P8_balance->setText(QString::fromStdString(cleanString(balanceStr)));

    if (fine <= 0) {
        ui->PAY->setDisabled(true);
    } else {
        ui->PAY->setEnabled(true);
    }

    if (showMenu) {
        ui->frame_menu->hide();
    } else {
        ui->frame_menu->show();
    }
    count_5++;
}

void MainWindow::on_ADD_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(14);
    }
    if(ui->stackedWidget_4) {
        ui->stackedWidget_4->setCurrentIndex(1);
    }
    this->on_menu_clicked();
    ui->frame_34->setEnabled(true);
    ui->error_number_2->hide();
    ui->error_key_2->hide();
    count_5 = 1;
}

void MainWindow::on_PAY_clicked() {
    string id = ui->userID_regular->text().toStdString();

    Logger::getInstance().log(INFO, "Transaction", "Payment process initiated for user: " + id);

    double currentBalance = 0.0;
    double currentFine = 0.0;
    double dump;

    BookStatus fineStatus = RegularUser::moneyManagement(id, FINE, currentFine);
    BookStatus balanceStatus = RegularUser::moneyManagement(id, BALANCE, currentBalance);

    if (balanceStatus != SUCCESS || fineStatus != SUCCESS) { return; }
    if (currentFine <= 0) {
        Logger::getInstance().log(DEBUG, "Transaction", "Payment process for user '" + id + "' halted: No outstanding fine.");
        return;
    }

    ui->frame_63->hide();
    ui->frame_64->hide();

    if (currentBalance < currentFine) {
        Logger::getInstance().log(WARNING, "Transaction", "Payment failed for user '" + id + "': Insufficient balance. Has: " + to_string(currentBalance) + ", Needs: " + to_string(currentFine));
        ui->frame_63->show();
        return;
    }

    RegularUser::moneyManagement(id, BALANCE, dump, SUBTRACT, currentFine);
    RegularUser::moneyManagement(id, FINE, dump, SUBTRACT, currentFine);

    Logger::getInstance().log(INFO, "Transaction", "User '" + id + "' successfully paid a fine of " + to_string(currentFine));
    ui->frame_64->show();
    this->on_menu_clicked();
    ui->frame_4->setDisabled(true);
}

void MainWindow::on_P8_ok_clicked() {
    ui->frame_64->hide();
    ui->frame_4->setEnabled(true);
}

void MainWindow::on_P8_cancel_clicked() {
    ui->frame_63->hide();
    ui->frame_64->hide();
    ui->frame_4->setEnabled(true);
    this->on_menu_clicked();
}

void MainWindow::on_P8_addBalance_clicked() {
    ui->frame_64->hide();
    ui->frame_63->hide();
    ui->frame_4->setEnabled(true);

    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(14);
    }
    if(ui->stackedWidget_4) {
        ui->stackedWidget_4->setCurrentIndex(1);
    }
    ui->frame_34->setEnabled(true);
    ui->error_number_2->hide();
    ui->error_key_2->hide();
    count_5 = 1;
    this->on_menu_clicked();
}

void MainWindow::on_deleteAccount_clicked() {
    ui->frame_67->show();
    ui->frame_menu->setDisabled(true);
    ui->frame_4->setDisabled(true);
    ui->menu->setDisabled(true);
}

void MainWindow::on_DCancel_clicked() {
    ui->frame_67->hide();
    this->on_menu_clicked();
    ui->frame_menu->setEnabled(true);
    ui->frame_4->setEnabled(true);
    ui->menu->setEnabled(true);
}

void MainWindow::on_DConfirm_clicked() {
    double fine;
    Librarian user;

    string id = ui->userID_regular->text().toStdString();
    int borrowCount = Book::getBorrowCountForUser(id);
    RegularUser::moneyManagement(id, FINE, fine);

    Logger::getInstance().log(WARNING, "AccountAction", "User '" + id + "' has initiated self-account deletion.");

    ui->frame_67->hide();
    ui->label_265->hide();
    ui->label_266->hide();

    if(borrowCount > 0) {
        Logger::getInstance().log(WARNING, "AccountAction", "Account deletion failed for user '" + id + "': User has " + to_string(borrowCount) + " outstanding books to return.");
        ui->label_265->clear();
        ui->label_265->setText("Please Return Borrowed Books First.");
        ui->label_265->show();
        ui->frame_68->show();
        this->on_menu_clicked();
        return;
    }

    if(fine > 0) {
        Logger::getInstance().log(WARNING, "AccountAction", "Account deletion failed for user '" + id + "': User has an outstanding fine of " + to_string(fine) + ".");
        ui->label_265->clear();
        ui->label_265->setText("Error: Please Pay Your Fines First.");
        ui->label_265->show();
        ui->frame_68->show();
        this->on_menu_clicked();
        return;
    }

    if(user.deleteUser(id, R_USER)) {
        Logger::getInstance().log(INFO, "AccountAction", "Regular user account '" + id + "' was successfully deleted. User logged out.");
        if(ui->stackedWidget) {
            ui->stackedWidget->setCurrentIndex(0);
        }
        ui->username_regular->clear();
        ui->frame_menu->setEnabled(true);
        ui->frame_4->setEnabled(true);
        ui->menu->setEnabled(true);
    } else {
        Logger::getInstance().log(CRITICAL, "AccountAction", "Failed to delete regular user account for ID: '" + id + "'. The deleteUser method returned false.");
        ui->label_266->clear();
        ui->label_266->setText("Error: Couldn't Delete Your Account.");
        ui->label_266->show();
        ui->frame_68->show();
    }
    this->on_menu_clicked();
}

void MainWindow::on_DOK_clicked() {
    ui->frame_68->hide();
    ui->frame_menu->setEnabled(true);
    ui->frame_4->setEnabled(true);
    ui->menu->setEnabled(true);
}

void MainWindow::on_LBookShelf_clicked() {
    isFromRegularUser = true;
    Book::listAllBooks(ui->allBook, NONE);
    ui->AcheckBox_1->setChecked(false);
    ui->AcheckBox_2->setChecked(false);
    ui->AcheckBox_3->setChecked(false);
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(9);
    }
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(5);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 12
void MainWindow::on_BackBookShelf_clicked() {
    if(ui->label_B->isVisible()) {
        if(ui->stackedWidget) {
            ui->stackedWidget->setCurrentIndex(7);
        }
    } else {
        if(ui->stackedWidget) {
            ui->stackedWidget->setCurrentIndex(11);
        }
        if(ui->stackedWidget_3) {
            ui->stackedWidget_3->setCurrentIndex(0);
        }
    }
    ui->B_R_table->setRowCount(0);
    ui->label_B->hide();
    ui->label_R->hide();
    ui->cancelReservation->hide();
    ui->frame_69->hide();
    ui->BbookID_input_reserve->clear();
    ui->BookNotFound->hide();
    ui->reserveCancelSuccess->hide();
    count_7 = 1;
}

void MainWindow::on_cancelReservation_clicked() {
    bool check = (count_7 % 2 == 0) ? false : true;

    if(check) {
        ui->frame_69->show();
    } else {
        ui->frame_69->hide();
    }
    ui->BbookID_input_reserve->clear();
    ui->BookNotFound->hide();
    ui->reserveCancelSuccess->hide();
    count_7++;
}

void MainWindow::on_closeReserve_clicked() {
    ui->frame_69->hide();
    count_7 = 1;
    ui->BbookID_input_reserve->clear();
    ui->BookNotFound->hide();
    ui->reserveCancelSuccess->hide();
}

void MainWindow::on_CancelReserve_clicked() {
    string userID = ui->userID_regular->text().toStdString();
    string bookID = ui->BbookID_input_reserve->text().toStdString();

    if (userID.empty() || bookID.empty()) {
        Logger::getInstance().log(WARNING, "CancelReserve", "Attempted to cancel reservation with an empty User ID or Book ID.");
        return;
    }

    Logger::getInstance().log(INFO, "CancelReserve", "User '" + userID + "' initiated cancellation for book '" + bookID + "'.");

    bool result = RegularUser::cancelReservation(bookID, userID);

    if(result) {
        Logger::getInstance().log(INFO, "CancelReserve", "Successfully canceled reservation for user '" + userID + "', book '" + bookID + "'.");
        ui->reserveCancelSuccess->show();
        ui->BookNotFound->hide();
        RegularUser user;
        user.showReservations(userID, ui->B_R_table);
    } else {
        Logger::getInstance().log(ERROR, "CancelReserve", "Cancellation failed for user '" + userID + "', book '" + bookID + "'. Check previous logs for reason.");
        ui->reserveCancelSuccess->hide();
        ui->BookNotFound->clear();
        ui->BookNotFound->setText("Error: Cancelation Failed.");
        ui->BookNotFound->show();
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 13
void MainWindow::on_BackPBook_clicked() {
    ui->popularBooks->setRowCount(0);
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    ui->label_R_3->hide();
    ui->label_R_2->show();
    ui->widget_29->show();
    ui->filter->show();
}

void MainWindow::on_filter_clicked() {
    Logger::getInstance().log(INFO, "BookFilter", "Filter button clicked.");

    bool all = ui->checkBox_1->isChecked();
    bool rating = ui->checkBox_2->isChecked();
    bool view = ui->checkBox_3->isChecked();
    bool borrow = ui->checkBox_4->isChecked();

    if (rating) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Applying sort by Rating.");
        Book::showAllBooks(ui->popularBooks, RATE);
    } else if (view) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Applying sort by Views.");
        Book::showAllBooks(ui->popularBooks, VIEW);
    } else if (borrow) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Applying sort by Borrows.");
        Book::showAllBooks(ui->popularBooks, BORROW);
    } else if (all) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Displaying all books with default sort.");
        Book::showAllBooks(ui->popularBooks, ALL);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 14
void MainWindow::on_search_fine_clicked() {
    original_frame_height = 91;
    bool expand = (count_6 % 2 != 0);
    int expandedHeight = 460;

    if (expand) {
        ui->frame_22->resize(ui->frame_22->width(), expandedHeight);
            ui->frame_59->hide();
    } else {
        ui->frame_22->resize(ui->frame_22->width(), original_frame_height);
        ui->frame_59->show();
    }
    ui->frame_33->hide();
    ui->table_fine->setRowCount(0);
    ui->name_search_fine->clear();
    count_6++;
}

void MainWindow::on_back_fine_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    ui->bookID_search_fine->clear();
    ui->UID->clear();
    ui->UID_name->clear();
    ui->UID_lastName->clear();
    ui->UID_userName->clear();
    ui->UID_password->clear();
    ui->UID_fine->clear();
    ui->UID_balance->clear();
    ui->frame_33->hide();
    ui->Edit_fine->setDisabled(true);
    ui->waive_amount->setDisabled(true);
    ui->bookID_search_fine->setEnabled(true);
    ui->select_fine->setEnabled(true);
    count_6 = 1;
}

void MainWindow::on_select_fine_clicked() {
    string id = ui->bookID_search_fine->text().toStdString();

    Logger::getInstance().log(INFO, "UserFineSearch", "Librarian initiated a search for user ID: " + id);

    Librarian user;
    int found = user.deleteUserSearch(id, ui->UID, ui->UID_name, ui->UID_lastName, ui->UID_userName, ui->UID_password, ui->UID_balance, ui->UID_fine);

    if (found == 1) {
        ui->frame_59->show();
        ui->frame_33->hide();

        string fineStr = ui->UID_fine->text().toStdString();
        double fine = 0.0;
        try {
            fine = stod(fineStr.substr(0, fineStr.find('$')));
        } catch (const std::exception&) {
            fine = 0.0;
        }

        Logger::getInstance().log(DEBUG, "UserFineSearch", "User " + id + " found with fine: " + to_string(fine));

        if (fine > 0) {
            ui->Edit_fine->setEnabled(true);
            ui->waive_amount->setEnabled(true);
        } else {
            ui->Edit_fine->setDisabled(true);
            ui->waive_amount->setDisabled(true);
        }

    } else {
        Logger::getInstance().log(WARNING, "UserFineSearch", "Search for ID '" + id + "' did not find a regular user with fine details.");
        ui->frame_33->show();
        ui->frame_59->hide();
        ui->Edit_fine->setDisabled(true);
        ui->waive_amount->setDisabled(true);
    }

    ui->frame_22->resize(ui->frame_22->width(), original_frame_height);
    ui->table_fine->setRowCount(0);
    ui->name_search_fine->clear();
    ui->bookID_search_fine->setDisabled(true);
    ui->select_fine->setDisabled(true);
}

void MainWindow::on_search_fine_1_clicked() {
    string name = ui->name_search_fine->text().toStdString();
    Librarian user;
    user.searchUserFine(name, ui->table_fine);
}

void MainWindow::on_ok_fine_clicked() {
    ui->frame_33->hide();
    ui->bookID_search_fine->clear();
    ui->bookID_search_fine->setEnabled(true);
    ui->select_fine->setEnabled(true);
}

void MainWindow::on_cancel_fine_clicked() {
    ui->bookID_search_fine->clear();
    ui->UID->clear();
    ui->UID_name->clear();
    ui->UID_lastName->clear();
    ui->UID_userName->clear();
    ui->UID_password->clear();
    ui->UID_fine->clear();
    ui->UID_balance->clear();
    ui->Edit_fine->setDisabled(true);
    ui->waive_amount->setDisabled(true);
    ui->bookID_search_fine->setEnabled(true);
    ui->select_fine->setEnabled(true);
    ui->frame_33->hide();
}

void MainWindow::on_Edit_fine_clicked() {
    string id = ui->UID->text().toStdString();
    string waiveAmountStr = ui->waive_amount->text().toStdString();

    ui->error_number->hide();
    ui->label_40->hide();

    if (id.empty() || waiveAmountStr.empty()) {
        return;
    }

    Logger::getInstance().log(INFO, "FineManagement", "Librarian initiated fine waiver for user: " + id);

    double currentFine = 0.0;
    BookStatus status = RegularUser::moneyManagement(id, FINE, currentFine);

    if (status != SUCCESS) {
        Logger::getInstance().log(ERROR, "FineManagement", "Failed to retrieve fine for user: " + id);
        return;
    }

    double waiveAmount = 0.0;
    try {
        waiveAmount = stod(waiveAmountStr);
    } catch (const invalid_argument& e) {
        Logger::getInstance().log(WARNING, "FineManagement", "Invalid waive amount entered: '" + waiveAmountStr + "'");
        ui->error_number->show();
        return;
    }

    if (waiveAmount <= 0) {
        Logger::getInstance().log(WARNING, "FineManagement", "Waive amount must be positive. Entered: " + waiveAmountStr);
        ui->label_40->show();
        return;
    }

    if (waiveAmount > currentFine) {
        Logger::getInstance().log(DEBUG, "FineManagement", "Waive amount (" + to_string(waiveAmount) + ") capped to current fine (" + to_string(currentFine) + ") for user: " + id);
        waiveAmount = currentFine;
    }

    double dump;
    Logger::getInstance().log(INFO, "FineManagement", "Waiving fine of " + to_string(waiveAmount) + " for user: " + id);
    BookStatus input = RegularUser::moneyManagement(id, FINE, dump, SUBTRACT, waiveAmount);

    ui->waive_amount->clear();
    ui->UID_fine->clear();
    ui->UID->clear();

    if(input != SUCCESS){
        Logger::getInstance().log(ERROR, "FineManagement", "Failed to apply fine waiver for user: " + id);
        return;
    }

    ui->UID->clear();
    ui->UID_name->clear();
    ui->UID_lastName->clear();
    ui->UID_userName->clear();
    ui->UID_password->clear();
    ui->UID_fine->clear();
    ui->UID_balance->clear();

    Librarian user;
    user.deleteUserSearch(id,ui->UID, ui->UID_name, ui->UID_lastName, ui->UID_userName, ui->UID_password, ui->UID_balance, ui->UID_fine);
}

void MainWindow::on_listAll_fine_clicked() {
    Logger::getInstance().log(INFO, "UserFineReport", "Librarian requested a list of all users with fines.");

    Librarian user;
    user.searchUserFine("", ui->table_fine);
    ui->name_search_fine->clear();
}

// ==========================================================================
// page 14 -> 2
void MainWindow::on_mainMenu_balance_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_4) {
        ui->stackedWidget_4->setCurrentIndex(0);
    }
    ui->amount_balance->clear();
    ui->key_balance->clear();
    ui->frame_62->hide();
}

void MainWindow::on_cancel_balance_clicked() {
    ui->amount_balance->clear();
    ui->key_balance->clear();
    ui->frame_62->hide();
}

void MainWindow::on_add_balance_clicked() {
    string inputAmountStr = ui->amount_balance->text().toStdString();
    string key = ui->key_balance->text().toStdString();
    string id = ui->userID_regular->text().toStdString();
    double inputAmount = 0;
    double dump;

    ui->error_number_2->hide();
    ui->error_key_2->hide();

    Logger::getInstance().log(INFO, "Transaction", "Balance addition process initiated for user: " + id);

    if (id.empty() || inputAmountStr.empty()) {
        ui->error_number_2->show();
        return;
    }

    try {
        inputAmount = stod(inputAmountStr);
    } catch (const invalid_argument& e) {
        Logger::getInstance().log(WARNING, "Transaction", "Invalid balance amount entered: '" + inputAmountStr + "' for user " + id);
        ui->error_number_2->show();
        return;
    }

    ui->error_number_2->hide();

    if (inputAmount <= 0) {
        Logger::getInstance().log(WARNING, "Transaction", "Non-positive balance amount entered: " + to_string(inputAmount));
        ui->error_number_2->show();
        return;
    }

    QSettings settings("settings.ini", QSettings::IniFormat);
    string correctKey = settings.value("Security/BalanceKey", "default_key").toString().toStdString();

    if(cleanString(key) == cleanString(correctKey)) {
        BookStatus done = RegularUser::moneyManagement(id, BALANCE, dump, ADD, inputAmount);

        ui->error_key_2->hide();
        if(done == SUCCESS) {
            Logger::getInstance().log(INFO, "Transaction", "Successfully added " + to_string(inputAmount) + " to balance for user: " + id);
            ui->frame_60->show();
            ui->frame_34->setDisabled(true);
            ui->mainMenu_balance->setDisabled(true);
        } else {
            Logger::getInstance().log(ERROR, "Transaction", "Failed to add balance for user " + id + ". moneyManagement returned an error.");
            ui->frame_62->show();
        }
    } else {
        Logger::getInstance().log(ERROR, "Security", "Incorrect balance key entered for user " + id + ". Attempted key: '" + key + "'");
        ui->error_key_2->show();
    }
}

void MainWindow::on_ok_balance_clicked() {
    ui->frame_62->hide();
    ui->amount_balance->clear();
    ui->key_balance->clear();
}

void MainWindow::on_returnpage_clicked() {
    ui->frame_60->hide();
    ui->amount_balance->clear();
    ui->key_balance->clear();

    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_4) {
        ui->stackedWidget_4->setCurrentIndex(0);
    }
    ui->amount_balance->clear();
    ui->key_balance->clear();
    ui->frame_62->hide();
    ui->mainMenu_balance->setEnabled(true);
    this->on_menu_clicked();
}

/* -------------------------------------------------------------------------------------------------------*/
// page 15
void MainWindow::on_BackLogs_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(0);
    }
    ui->listlogs->clear();
}

void MainWindow::on_comboBox_currentIndexChanged(int index) {
    map<int, UserLevel> filterMap = {
        {1, S_STAFF},
        {2, S_ACCOUNTANT},
        {3, S_ASSISTANT},
        {4, S_MANAGER},
        {5, S_HEAD_LIBRARIAN}
    };

    UserLevel selectedFilter;
    if (index == 0) {
        string id = ui->userID_librarian->text().toStdString();
        selectedFilter = Librarian::set_get_level(id, GET, ACCOUNTANT);
    } else {
        selectedFilter = filterMap[index];
    }

    Logger::getInstance().log(DEBUG, "LoggerView", "Log filter changed. Showing view for level.");
    Logger::getInstance().showLogs(ui->listlogs, selectedFilter);
}

void MainWindow::updateLogFilterComboBox(UserLevel currentUserLevel) {
    Logger::getInstance().log(DEBUG, "UIAccess", "Updating log filter combo box for user level: " + levelToString(currentUserLevel));

    QStandardItemModel* model = qobject_cast<QStandardItemModel*>(ui->comboBox->model());
    if (!model) return;

    for (int i = 0; i < ui->comboBox->count(); ++i) {
        if (auto* item = model->item(i)) {
            item->setEnabled(true);
        }
    }

    switch (currentUserLevel) {
        case ACCOUNTANT:
            model->item(3)->setEnabled(false);
            model->item(4)->setEnabled(false);
            model->item(5)->setEnabled(false);
            break;

        case ASSISTANT:
            model->item(4)->setEnabled(false);
            model->item(5)->setEnabled(false);
            break;

        case MANAGER:
            model->item(5)->setEnabled(false);
            break;

        case TECHNICIAN:
        case HEAD_LIBRARIAN:
            break;

        default:
            for (int i = 1; i < ui->comboBox->count(); ++i) {
                if (auto* item = model->item(i)) {
                    item->setEnabled(false);
                }
            }
            break;
    }
}

// ==========================================================================
// page 15 -> 2
void MainWindow::on_reportsBack_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(0);
    }
}

void MainWindow::on_popular_Books_clicked() {
    ui->label_Filter->show();
    ui->widget_357->show();
    ui->filterPopularBook->show();
    ui->label_Fine->hide();

    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(2);
    }

    ui->popularBooks_3->setColumnCount(9);
    QStringList headers;
    headers << "Type" << "ID" << "Title" << "Writer" << "Category" << "Published" << "View" << "Borrow" << "Rating";
    ui->popularBooks_3->setHorizontalHeaderLabels(headers);
    ui->popularBooks_3->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    Book::showAllBooks(ui->popularBooks_3);
    ui->all->setChecked(true);
}

void MainWindow::on_userFInes_clicked() {
    ui->label_Filter->hide();
    ui->widget_357->hide();
    ui->filterPopularBook->hide();
    ui->label_Fine->show();

    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(2);
    }

    ui->popularBooks_3->setColumnCount(6);
    QStringList headers;
    headers << "ID" << "Name" << "Last Name" << "User Name" << "Fine" << "Balance";
    ui->popularBooks_3->setHorizontalHeaderLabels(headers);
    ui->popularBooks_3->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    RegularUser::showUserFines(ui->popularBooks_3);
}

void MainWindow::on_analysis_clicked() {
    Logger::getInstance().log(INFO, "AnalyticsReport", "User navigated to the main analysis page.");

    ui->avgTime->clear();
    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(3);
    }

    string output = RegularUser::getAvgLoan();
    string rate;
    string time;

    size_t commaPos = output.find(',');
    if (commaPos != string::npos) {
        rate = output.substr(0, commaPos);
        time = output.substr(commaPos + 1);
    } else {
        rate = "N/A";
        time = output;
    }

    ui->tableQueueline->setColumnCount(7);
    QStringList headers;
    headers << "Type" << "ID" << "Title" << "Writer" << "Category" << "Publication Date" << "Waiting Count";
    ui->tableQueueline->setHorizontalHeaderLabels(headers);
    ui->tableQueueline->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->avgTime->setText(QString::fromStdString((" " + time)));
    ui->onTimeRate->setText(QString::fromStdString((" " + rate)));
    RegularUser::reserveQueueCount(ui->tableQueueline);
}

// ==========================================================================
// page 15 -> 3
void MainWindow::on_BackPopularBook_clicked() {
    ui->popularBooks_3->setRowCount(0);
    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(1);
    }
}

void MainWindow::on_filterPopularBook_clicked() {
    Logger::getInstance().log(INFO, "BookFilter", "Popular books filter applied.");

    bool all = ui->all->isChecked();
    bool rating = ui->rate->isChecked();
    bool view = ui->view->isChecked();
    bool borrow = ui->borrow->isChecked();

    if (rating) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Sorting popular books by: Rating");
        Book::showAllBooks(ui->popularBooks_3, RATE);
    } else if (view) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Sorting popular books by: Views");
        Book::showAllBooks(ui->popularBooks_3, VIEW);
    } else if (borrow) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Sorting popular books by: Borrows");
        Book::showAllBooks(ui->popularBooks_3, BORROW);
    } else if (all) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Displaying all popular books with default sort.");
        Book::showAllBooks(ui->popularBooks_3, ALL);
    }
}

// ==========================================================================
// page 15 -> 4
void MainWindow::on_statistical_reportsBack_clicked() {
    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(1);
    }
    ui->avgTime->clear();
}

/* -------------------------------------------------------------------------------------------------------*/
// page 16
void MainWindow::on_generalSettings_clicked() {
    Logger::getInstance().log(INFO, "Settings", "Loading application settings into UI.");
    QSettings settings("settings.ini", QSettings::IniFormat);

    int loanDays = settings.value("LibraryRules/MaxLoanDays").toInt();
    double fineTextBook = settings.value("LibraryRules/FinePerDay_TextBook").toDouble();
    double fineMagazine = settings.value("LibraryRules/FinePerDay_Magazine").toDouble();
    int expiry = settings.value("LibraryRules/ReservationExpiryHours").toInt();
    int maxBorrows = settings.value("LibraryRules/MaxBorrowAmount").toInt();
    int maxQueue = settings.value("LibraryRules/MaxReservationQueue").toInt();
    QString signUpKey = settings.value("Security/SignUpKey").toString();
    QString balanceKey = settings.value("Security/BalanceKey").toString();

    m_originalLoanDays = loanDays;
    m_originalFineTextBook = fineTextBook;
    m_originalFineMagazine = fineMagazine;
    m_originalExpiryHours = expiry;
    m_originalMaxBorrows = maxBorrows;
    m_originalMaxQueue = maxQueue;
    m_originalSignUpKey = signUpKey;
    m_originalBalanceKey = balanceKey;

    ui->loanDaysSpinBox->setValue(loanDays);
    ui->fineTextBookSpinBox->setValue(fineTextBook);
    ui->fineMagazineSpinBox->setValue(fineMagazine);
    ui->expirySpinBox->setValue(expiry);
    ui->maxBorrowSpinBox->setValue(maxBorrows);
    ui->maxReserveSpinBox->setValue(maxQueue);
    ui->signUpKeyLineEdit->setText(signUpKey);
    ui->balanceKeyLineEdit->setText(balanceKey);

    ui->saveChanges->setEnabled(false);

    if(ui->stackedWidget_6) {
        ui->stackedWidget_6->setCurrentIndex(0);
    }
}

void MainWindow::on_cancelGeneral_clicked() {
    ui->changesSuccess->hide();
    ui->saveChanges->setDisabled(true);
    this->on_generalSettings_clicked();
}

void MainWindow::on_applySettings_clicked() {
    bool hasChanged = (ui->loanDaysSpinBox->value() != m_originalLoanDays ||
                       ui->fineTextBookSpinBox->value() != m_originalFineTextBook ||
                       ui->fineMagazineSpinBox->value() != m_originalFineMagazine ||
                       ui->expirySpinBox->value() != m_originalExpiryHours ||
                       ui->maxBorrowSpinBox->value() != m_originalMaxBorrows ||
                       ui->maxReserveSpinBox->value() != m_originalMaxQueue ||
                       ui->signUpKeyLineEdit->text() != m_originalSignUpKey ||
                       ui->balanceKeyLineEdit->text() != m_originalBalanceKey);

    if (hasChanged) {
        Logger::getInstance().log(INFO, "Settings", "Settings have been modified. Enabling save button.");
        ui->saveChanges->setEnabled(true);
    } else {
        Logger::getInstance().log(DEBUG, "Settings", "Apply clicked, but no settings were changed.");
        ui->saveChanges->setEnabled(false);
    }
}

void MainWindow::on_saveChanges_clicked() {
    Logger::getInstance().log(INFO, "Settings", "Librarian is attempting to save new application settings.");
    QSettings settings("settings.ini", QSettings::IniFormat);

    settings.setValue("LibraryRules/MaxLoanDays", ui->loanDaysSpinBox->value());
    settings.setValue("LibraryRules/FinePerDay_TextBook", ui->fineTextBookSpinBox->value());
    settings.setValue("LibraryRules/FinePerDay_Magazine", ui->fineMagazineSpinBox->value());
    settings.setValue("LibraryRules/ReservationExpiryHours", ui->expirySpinBox->value());
    settings.setValue("LibraryRules/MaxBorrowAmount", ui->maxBorrowSpinBox->value());
    settings.setValue("LibraryRules/MaxReservationQueue", ui->maxReserveSpinBox->value());
    settings.setValue("Security/SignUpKey", ui->signUpKeyLineEdit->text());
    settings.setValue("Security/BalanceKey", ui->balanceKeyLineEdit->text());

    settings.sync();

    if (settings.status() == QSettings::NoError) {
        Logger::getInstance().log(INFO, "Settings", "Settings were saved successfully to settings.ini.");

        ui->changesSuccess->show();
        ui->saveChanges->setDisabled(true);
        ui->frame_73->setDisabled(true);

        this->on_generalSettings_clicked();
    } else {
        QString statusMsg = QString::number(settings.status());
        Logger::getInstance().log(CRITICAL, "Settings", "Failed to write settings to settings.ini. Status: " + statusMsg.toStdString());
    }
}

void MainWindow::on_mainMenuSettings_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
}

void MainWindow::on_OK_5_clicked() {
    ui->frame_73->setEnabled(true);
    ui->changesSuccess->hide();
}
// ==========================================================================
// page 16 -> 2
void MainWindow::on_LuserSettings_clicked() {
    string id = ui->userID_librarian->text().toStdString();

    ui->i_id->clear();
    ui->n_name->clear();
    ui->l_lastName->clear();
    ui->u_userName->clear();
    ui->p_password->clear();

    ui->i_id->setText(QString::fromStdString(id));
    this->saveRole = Librarian::set_get_level(id, GET, ACCOUNTANT);
    Librarian user;
    bool check = user.search_edit_user(id, ui->dump, ui->n_name, ui->l_lastName, ui->u_userName, ui->p_password, ui->label_339, ui->label_339, ui->dump);

    if(check) {
        this->saveName = ui->n_name->text().toStdString();
        this->saveLastName = ui->l_lastName->text().toStdString();
        this->saveUserName = ui->u_userName->text().toStdString();
        this->savePassword = ui->p_password->text().toStdString();

        ui->EsettingName->hide();
        ui->EsettingLastName->hide();
        ui->EsettingUserName->hide();
        ui->EsettingPassword->hide();

        this->saveUserName = ui->u_userName->text().toStdString();
        if(ui->stackedWidget_6) {
            ui->stackedWidget_6->setCurrentIndex(1);
        }
    }
}

void MainWindow::on_cancelGeneral_2_clicked() {
    this->on_LuserSettings_clicked();
    ui->changesSuccess_2->hide();
    ui->saveChanges_2->setDisabled(true);
}

void MainWindow::on_applySettings_2_clicked() {
    Librarian user;
    string name = ui->n_name->text().toStdString();
    string lastName = ui->l_lastName->text().toStdString();
    string userName = ui->u_userName->text().toStdString();
    string pass = ui->p_password->text().toStdString();

    bool hasChanged = (name != this->saveName || lastName != this->saveLastName || userName != this->saveUserName || pass != this->savePassword);

    bool isValidName = Validation::isValidString(name);
    bool isValidLastName = Validation::isValidString(lastName);
    bool isValidUserName = Validation::isValidUserName(userName);
    bool isValidPass = Validation::isValidPassword(pass);

    if (!isValidName) {
        Logger::getInstance().log(WARNING, "UserSettings", "Validation failed for name: '" + name + "'");
        ui->EsettingName->show();
    } else {
        ui->EsettingName->hide();
    }

    if (!isValidLastName) {
        Logger::getInstance().log(WARNING, "UserSettings", "Validation failed for last name: '" + lastName + "'");
        ui->EsettingLastName->show();
    } else {
        ui->EsettingLastName->hide();
    }

    if (cleanString(this->saveUserName) != cleanString(userName)) {
        if (!isValidUserName) {
            Logger::getInstance().log(WARNING, "UserSettings", "Validation failed for new username: '" + userName + "' (Invalid format).");
            ui->EsettingUserName->setText("It must be 5 to 16 digits.");
            ui->EsettingUserName->show();
        } else if (user.doseUserNameExist(userName, 1)) {
            Logger::getInstance().log(WARNING, "UserSettings", "Validation failed for new username: '" + userName + "' (Already exists).");
            ui->EsettingUserName->setText("UserName already Taken.");
            ui->EsettingUserName->show();
            isValidUserName = false;
        } else {
            ui->EsettingUserName->hide();
        }
    } else {
        isValidUserName = true;
        ui->EsettingUserName->hide();
    }

    if (!isValidPass) {
        ui->EsettingPassword->setText("It must be at least 5 digit.");
        ui->EsettingPassword->show();
    } else {
        ui->EsettingPassword->hide();
    }

    if (isValidName && isValidLastName && isValidUserName && isValidPass && hasChanged) {
        Logger::getInstance().log(INFO, "UserSettings", "All user settings fields validated successfully. Enabling save button.");
        ui->saveChanges_2->setEnabled(true);
    } else {
        ui->saveChanges_2->setEnabled(false);
    }
}

void MainWindow::on_saveChanges_2_clicked(){
    string id = ui->userID_librarian->text().toStdString();
    Librarian user;

    string name = ui->n_name->text().toStdString();
    string lastName = ui->l_lastName->text().toStdString();
    string userName = ui->u_userName->text().toStdString();
    string password = ui->p_password->text().toStdString();
    string dump = "dump";

    Logger::getInstance().log(INFO, "UserSettings", "Librarian '" + id + "' is saving changes to their profile.");
    bool result = user.editUser(id, L_USER, name, lastName, userName, password, dump, dump, this->saveRole);

    if(result) {
        Logger::getInstance().log(INFO, "UserSettings", "Successfully saved changes for '" + id + "'.");

        ui->changesSuccess_2->show();
        ui->saveChanges_2->setDisabled(true);
        ui->frame_74->setDisabled(true);
    } else {
        Logger::getInstance().log(CRITICAL, "UserSettings", "Failed to save changes for '" + id + "'. The editUser method returned false.");
    }
    this->on_LuserSettings_clicked();
}

void MainWindow::on_OK_clicked() {
    ui->frame_74->setEnabled(true);
    ui->changesSuccess_2->hide();
}
