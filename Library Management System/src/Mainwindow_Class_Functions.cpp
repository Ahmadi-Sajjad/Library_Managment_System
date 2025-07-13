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
        settings.endGroup();
    }
}

string cleanString(const string &s);

string doubleFormat(const string& number_string);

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
                Book::setFirstBookID(last_BID);
                RegularUser::setFirstUserID(last_UID);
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

void MainWindow::on_themeToggle_clicked() {
    if (isLightTheme) {
        loadStyleSheet(":/styles/dark_theme.qss");
        // You could also change the button's icon here
        // ui->toggleThemeButton->setIcon(QIcon(":/icons/moon.png"));
    } else {
        loadStyleSheet(":/styles/light_theme.qss");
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
    }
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
    string userName = ui->username_librarian->text().toStdString();
    string password = ui->password_librarian->text().toStdString();

    bool isUsernameValid = user.doseUserNameExist(userName, 1) && !(userName.empty());
    bool isPasswordValid = user.dosePasswordMatch(userName, password) && !(password.empty());

    if (!isUsernameValid) {
        ui->error_login_librarian->setText("Username does not exist.");
        ui->error_login_librarian->show();
    } else {
        ui->error_login_librarian->hide();

        if (isPasswordValid) {
            ui->wrong_pass_librarian->hide();
            ui->attempts_librarian->hide();

            m_librarianLoginAttempts = 3;

            if (ui->stackedWidget) {
                ui->stackedWidget->setCurrentIndex(8);
            }
            ui->librarian_userName->setText(QString::fromStdString(userName));
            ui->userID_librarian->setText(QString::fromStdString(user.getUserID(userName)));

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

            ui->frame_menu->hide();
            count_5 = 1;

            if(ui->stackedWidget) {
                ui->stackedWidget->setCurrentIndex(7);
            }
            ui->regular_userName->setText(QString::fromStdString(userName));
            ui->userID_regular->clear();
            ui->userID_regular->setText(QString::fromStdString(user.getUserID(userName)));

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

    } else { ui->error_name_regular->hide(); }

    if(!islastNameValid) {
        ui->error_lastname_regular->setText("It must be (a-z)/(A-Z).");
        ui->error_lastname_regular->show();

    } else { ui->error_lastname_regular->hide(); }

    if(!isUsernameValid) {
        ui->error_Susername_regular->setText("It must be 5 to 16 digits.");
        ui->error_Susername_regular->show();

    } else if(user.doseUserNameExist(userName, 2)) {
        ui->error_Susername_regular->setText("UserName already Taken.");
        ui->error_Susername_regular->show();

    } else { ui->error_Susername_regular->hide(); }

    if(!isPasswordValid) {
        ui->Swrong_pass_regular->setText("It must be at least 5 digit.");
        ui->Swrong_pass_regular->show();

    } else { ui->Swrong_pass_regular->hide(); }

    if(isNameValid && islastNameValid && isUsernameValid && isPasswordValid && !user.doseUserNameExist(userName, 2)) {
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
    string r_role = ui->comboBox_Role->currentText().toStdString();
    string key = ui->SKey->text().toStdString();

    bool isNameValid = Validation::isValidString(name);
    bool islastNameValid = Validation::isValidString(lastName);
    bool isUsernameValid = Validation::isValidUserName(userName);
    bool isPasswordValid = Validation::isValidPassword(password);

    if (!isNameValid) {
        ui->error_name_librarian->setText("It must be (a-z)/(A-Z).");
        ui->error_name_librarian->show();
        ui->Sname_librarian->clear();
    } else {
        ui->error_name_librarian->hide();
    }

    if (!islastNameValid) {
        ui->error_lastname_librarian->setText("It must be (a-z)/(A-Z).");
        ui->error_lastname_librarian->show();
        ui->Slastname_librarian->clear();
    } else {
        ui->error_lastname_librarian->hide();
    }

    if (!isUsernameValid) {
        ui->error_Susername_librarian->setText("It must be 5 to 16 digits.");
        ui->error_Susername_librarian->show();

    } else if (user.doseUserNameExist(userName, 1)) {
        ui->error_Susername_librarian->setText("UserName already Taken.");
        ui->error_Susername_librarian->show();
    } else {
        ui->error_Susername_librarian->hide();
    }

    if (!isPasswordValid) {
        ui->Swrong_pass_librarian->setText("It must be at least 5 digit.");
        ui->Swrong_pass_librarian->show();
    } else {
        ui->Swrong_pass_librarian->hide();
    }

    if(r_role.empty()) {
        ui->Srole_error->setText("Select a Role.");
        ui->Srole_error->show();
    } else {
        ui->Srole_error->hide();
    }

    if(key.empty()) {
        ui->Skey_error->clear();
        ui->Skey_error->setText("Enter the Key.");
        ui->Skey_error->show();
    } else {
        ui->Skey_error->hide();
        if(cleanString(key) != cleanString(signUpKey)) {
            ui->Skey_error->clear();
            ui->Skey_error->setText("Wrong key.");
            ui->Skey_error->show();
        } else {
            ui->Skey_error->hide();
        }
    }

    if ((cleanString(key) == cleanString(signUpKey)) && !r_role.empty() && isNameValid && islastNameValid && isUsernameValid && isPasswordValid && !user.doseUserNameExist(userName, 1)) {
        ui->frame_signUp_librarian->hide();
        success = user.addUser(name, lastName, userName, password, r_role);

        if (success) {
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
// page 7
void MainWindow::on_L_logout_clicked()
{
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(2);
    }
    ui->username_librarian->clear();
    ui->password_librarian->clear();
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

void MainWindow::on_L_fines_managment_clicked() {
    if(ui->stackedWidget_4) {
        ui->stackedWidget_4->setCurrentIndex(0);
    }
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(14);
    }
}

void MainWindow::on_L_log_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(15);
    }
    if (ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(0);
    }

    string id = ui->userID_librarian->text().toStdString();
    UserLevel level = Librarian::set_get_level(id, GET, STAFF);


    if (level != LEVEL_NOT_FOUND && level != DONE) {
        ui->comboBox->setCurrentIndex(0);
        this->updateLogFilterComboBox(level);
        Logger::getInstance().showLogs(ui->listlogs, level);
    } else {
        cout << "Error: Could not determine user level for the given ID.";
    }
}

void MainWindow::on_L_reports_clicked() {
    if (ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(15);
    }
    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(1);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
// page 8
void MainWindow::on_R_logout_clicked()
{
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
    ui->username_regular->clear();
    ui->password_regular->clear();
    ui->frame_menu->hide();
    count_5 = 1;
}

void MainWindow::on_R_borrow_clicked() {
    ui->Btable->setColumnCount(8);
    QStringList headers;
    headers << "ID" << "Type" << "Title" << "Writer" << "Category" << "Published" << "Available" << "Issue";
    ui->Btable->setHorizontalHeaderLabels(headers);
    ui->Btable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->Btable->setRowCount(0);

    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(11);
    }
    ui->frame_menu->hide();
    count_5 = 1;
}

void MainWindow::on_bookShelf_clicked() {
    ui->label_B->show();
    ui->label_R->hide();
    string uid = ui->userID_regular->text().toStdString();
    ui->B_R_table->setColumnCount(8);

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
    bool check = count_5 % 2 == 0 ? false : true;
    string id = ui->userID_regular->text().toStdString();

    ui->P8_fine->clear();
    ui->P8_balance->clear();

    double fine, balance;
    RegularUser::moneyManagement(id, FINE, fine);
    RegularUser::moneyManagement(id, BALANCE, balance);

    string fineStr = doubleFormat(to_string(fine)) + " $";
    string balanceStr = doubleFormat(to_string(balance)) + " $";
    ui->P8_balance->setText(QString::fromStdString(cleanString(balanceStr)));
    ui->P8_fine->setText(QString::fromStdString(cleanString(fineStr)));

    double currentFine = 0.0;
    RegularUser::moneyManagement(id, FINE, currentFine);
    if(currentFine == 0) { ui->PAY->setDisabled(true); } else { ui->PAY->setEnabled(true); }

    if(check) {
        ui->frame_menu->show();
    } else {
        ui->frame_menu->hide();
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

    double currentBalance = 0.0;
    double currentFine = 0.0;
    double dump;

    BookStatus fineStatus = RegularUser::moneyManagement(id, FINE, currentFine);
    BookStatus balanceStatus = RegularUser::moneyManagement(id, BALANCE, currentBalance);

    if (balanceStatus != SUCCESS || fineStatus != SUCCESS || currentFine <= 0) {
        return;
    }

    ui->frame_63->hide();
    ui->frame_64->hide();

    if (currentBalance < currentFine) {
        ui->frame_63->show();
        return;
    }

    RegularUser::moneyManagement(id, FINE, dump, SUBTRACT, currentFine);

    RegularUser::moneyManagement(id, BALANCE, dump, SUBTRACT, currentFine);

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
    bool all = ui->checkBox_1->isChecked();
    bool rating = ui->checkBox_2->isChecked();
    bool view = ui->checkBox_3->isChecked();
    bool borrow = ui->checkBox_4->isChecked();

    if(all) { Book::showAllBooks(ui->popularBooks); }
    if(rating) { Book::showAllBooks(ui->popularBooks, RATE); }
    if(view) { Book::showAllBooks(ui->popularBooks, VIEW); }
    if(borrow) { Book::showAllBooks(ui->popularBooks, BORROW); }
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

    Librarian user;
    int found = user.deleteUserSearch(id,ui->UID, ui->UID_name, ui->UID_lastName, ui->UID_userName, ui->UID_password, ui->UID_balance, ui->UID_fine);
    if(found == 1 || found == 2) {
        ui->frame_59->show();
        ui->frame_33->hide();
        ui->Edit_fine->setEnabled(true);
        ui->waive_amount->setEnabled(true);
    } else {
        ui->frame_33->show();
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

    double currentFine = 0.0;
    BookStatus status = RegularUser::moneyManagement(id, FINE, currentFine);

    if (status != SUCCESS) {
        return;
    }

    double waiveAmount = 0.0;
    try {
        waiveAmount = stod(waiveAmountStr);
    } catch (const invalid_argument& e) {
        ui->error_number->show();
        return;
    }

    if (waiveAmount <= 0) {
        ui->label_40->show();
        return;
    }

    if (waiveAmount > currentFine) { waiveAmount = currentFine; }

    double dump;
    BookStatus input = RegularUser::moneyManagement(id, FINE, dump, SUBTRACT, waiveAmount);

    ui->waive_amount->clear();
    ui->UID_fine->clear();
    ui->UID->clear();

    if(input != SUCCESS){ return; }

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

    if (id.empty() || inputAmountStr.empty()) {
        ui->error_number_2->show();
        return;
    }

    try {
        inputAmount = stod(inputAmountStr);
    } catch (const invalid_argument& e) {
        ui->error_number_2->show();
        return;
    }

    ui->error_number_2->hide();

    if (inputAmount <= 0) {
        ui->error_number_2->show();
        return;
    }

    if(cleanString(key) == cleanString(balanceKey)) {
        BookStatus done = RegularUser::moneyManagement(id, BALANCE, dump, ADD, inputAmount);

        ui->error_key_2->hide();
        if(done == SUCCESS) {
            ui->frame_60->show();
            ui->frame_34->setDisabled(true);
            ui->mainMenu_balance->setDisabled(true);
        } else {
            ui->frame_62->show();
        }
    } else {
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
    string id = ui->userID_librarian->text().toStdString();
    UserLevel level = Librarian::set_get_level(id, GET, STAFF);
    this->updateLogFilterComboBox(level);
    switch(index) {
        case 0 : {
            if (level != LEVEL_NOT_FOUND && level != DONE) {
                this->updateLogFilterComboBox(level);
                Logger::getInstance().showLogs(ui->listlogs, level);
            } else {
                cout << "Error: Could not determine user level for the given ID.";
            }
            break;
        }
        case 1:
            Logger::getInstance().showLogs(ui->listlogs, STAFF);
            break;
        case 2:
            Logger::getInstance().showLogs(ui->listlogs, S_ACCOUNTANT);
            break;

        case 3:
            Logger::getInstance().showLogs(ui->listlogs, S_ASSISTANT);
            break;

        case 4:
            Logger::getInstance().showLogs(ui->listlogs, S_MANAGER);
            break;

        case 5:
            Logger::getInstance().showLogs(ui->listlogs, S_HEAD_LIBRARIAN);
            break;

        default:
            break;
    }
}

void MainWindow::updateLogFilterComboBox(UserLevel currentUserLevel) {
    QStandardItemModel* model = qobject_cast<QStandardItemModel*>(ui->comboBox->model());
    if (!model) return;

    for (int i = 0; i < ui->comboBox->count(); ++i) {
        if (auto* item = model->item(i)) {
            item->setEnabled(true);
        }
    }

    switch (currentUserLevel) {
        case STAFF:
            model->item(2)->setEnabled(false);
            model->item(3)->setEnabled(false);
            model->item(4)->setEnabled(false);
            model->item(5)->setEnabled(false);
            break;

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
    ui->avgTime->clear();
    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(3);
    }
    string rate, time;
    string output = RegularUser::getAvgLoan();

    stringstream ss(output);
    getline(ss, rate, ',');
    getline(ss, time);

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
    bool all = ui->all->isChecked();
    bool rating = ui->rate->isChecked();
    bool view = ui->view->isChecked();
    bool borrow = ui->borrow->isChecked();

    if(all) { Book::showAllBooks(ui->popularBooks_3); }
    if(rating) { Book::showAllBooks(ui->popularBooks_3, RATE); }
    if(view) { Book::showAllBooks(ui->popularBooks_3, VIEW); }
    if(borrow) { Book::showAllBooks(ui->popularBooks_3, BORROW); }
}

// ==========================================================================
// page 15 -> 4
void MainWindow::on_statistical_reportsBack_clicked() {
    if(ui->stackedWidget_5) {
        ui->stackedWidget_5->setCurrentIndex(1);
    }
    ui->avgTime->clear();
}

