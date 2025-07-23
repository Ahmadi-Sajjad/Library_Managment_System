#include "include/Log_And_Validation_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"
#include "Mainwindow_Class.hpp"
#include "ui_mainwindow.h"
#include <QStandardItemModel>
#include <QMouseEvent>
#include <QTextStream>
#include <QPushButton>
#include <QToolButton>
#include <QTableView>
#include <filesystem>
#include <QSettings>
#include <QtGlobal>
#include <utility>
#include <QIcon>
#include <QFile>
#include <QList>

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
    this->resetAllViews();

    setWindowFlags(Qt::FramelessWindowHint);

    connect(ui->minimize, &QPushButton::clicked, this, &MainWindow::showMinimized);
    connect(ui->close, &QPushButton::clicked, this, &MainWindow::close);

    initializeSettings();
    setButtonCursors();

    setFixedSize(this->size());
    setWindowIcon(QIcon(":/icons/main_icon.png"));

    gold_star = QIcon(":/icons/gold_star.png");
    black_star = QIcon(":/icons/star_black_outline.png");
    white_star = QIcon(":/icons/star_white_outline.png");

    ui->themeToggle->setIcon(QIcon(":/icons/moon.png"));
    ui->themeToggle_2->setIcon(QIcon(":/icons/moon.png"));
    ui->themeToggle_3->setIcon(QIcon(":/icons/moon.png"));
    ui->menu->setIcon(QIcon(":/icons/black.png"));
    ui->menu_2->setIcon(QIcon(":/icons/black.png"));
    ui->close->setIcon(QIcon(":/icons/closeBlack.png"));
    ui->minimize->setIcon(QIcon(":/icons/minimize-black.svg"));
    ui->closeReserve->setIcon(QIcon(":/icons/closeBlack.png"));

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

    ui->frame_76->hide();
    ui->frame_77->hide();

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

void MainWindow::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && ui->frame_75->geometry().contains(event->pos())) {
        m_dragPosition = event->globalPosition().toPoint() - this->pos();
        m_isDragging = true;
        event->accept();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event) {
    if (m_isDragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPosition().toPoint() - m_dragPosition);
        event->accept();
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_isDragging = false;
        event->accept();
    }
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

void MainWindow::resetAllViews() {
    QList<QStackedWidget*> stackedWidgets = this->findChildren<QStackedWidget*>();
    for (QStackedWidget* widget : std::as_const(stackedWidgets)) {
        widget->setCurrentIndex(0);
    }

    QList<QTabWidget*> tabWidgets = this->findChildren<QTabWidget*>();
    for (QTabWidget* widget : std::as_const(tabWidgets)) {
        widget->setCurrentIndex(0);
    }

    Logger::getInstance().log(INFO, "UIReset", "All stacked and tabbed widgets have been reset to index 0.");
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

void MainWindow::setButtonCursors() {
    QList<QPushButton*> pushButtons = this->findChildren<QPushButton*>();
    for (QPushButton* button : std::as_const(pushButtons)) {
        button->setCursor(Qt::PointingHandCursor);
    }

    QList<QToolButton*> toolButtons = this->findChildren<QToolButton*>();
    for (QToolButton* button : std::as_const(toolButtons)) {
        button->setCursor(Qt::PointingHandCursor);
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

        ui->themeToggle->setIcon(QIcon(":/icons/sun.png"));
        ui->themeToggle_2->setIcon(QIcon(":/icons/sun.png"));
        ui->themeToggle_3->setIcon(QIcon(":/icons/sun.png"));

        ui->close->setIcon(QIcon(":/icons/closeWhite.png"));
        ui->minimize->setIcon(QIcon(":/icons/minimize-white.svg"));
        ui->closeReserve->setIcon(QIcon(":/icons/closeWhite.png"));

        ui->menu->setIcon(QIcon(":/icons/white.png"));
        ui->menu_2->setIcon(QIcon(":/icons/white.png"));
    } else {
        loadStyleSheet(":/styles/light_theme.qss");
        Logger::getInstance().log(INFO, "Appearance", "Theme toggled to LightMode.");

        ui->themeToggle->setIcon(QIcon(":/icons/moon.png"));
        ui->themeToggle_2->setIcon(QIcon(":/icons/moon.png"));
        ui->themeToggle_3->setIcon(QIcon(":/icons/moon.png"));

        ui->close->setIcon(QIcon(":/icons/closeBlack.png"));
        ui->minimize->setIcon(QIcon(":/icons/minimize-black.svg"));
        ui->closeReserve->setIcon(QIcon(":/icons/closeBlack.png"));

        ui->menu->setIcon(QIcon(":/icons/black.png"));
        ui->menu_2->setIcon(QIcon(":/icons/black.png"));
    }
    isLightTheme = !isLightTheme;
}

void MainWindow::on_themeToggle_2_clicked() {
    this->on_themeToggle_clicked();
}

void MainWindow::on_themeToggle_3_clicked() {
    this->on_themeToggle_clicked();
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
