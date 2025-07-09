#include "Mainwindow_Class.hpp"
#include "include/Validation_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "ui_mainwindow.h"
#include "include/User_Managment_Class.hpp"
#include <filesystem>
#include <QIcon>
#include <QTableView>
#include <QFile>
#include <QTextStream>
#include <QList>

using namespace std;
namespace fs = std::filesystem;

int MainWindow::count = 1;
int MainWindow::count_1 = 1;
int MainWindow::count_2 = 1;
int MainWindow::count_3 = 1;
int MainWindow::count_4 = 1;
bool MainWindow::isLightTheme = true;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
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

    fs::create_directories("CSVs Files");
    fs::create_directories("CSVs Files/Book");
    fs::create_directories("CSVs Files/Book/BIDs");
    fs::create_directories("CSVs Files/General");
    fs::create_directories("CSVs Files/Librarians");
    fs::create_directories("CSVs Files/Librarians/Logs");
    fs::create_directories("CSVs Files/Regular Users");
    fs::create_directories("CSVs Files/Regular Users/Reserve");
    fs::create_directories("CSVs Files/Regular Users/Borrow");
    fs::create_directories("CSVs Files/Regular Users/Logs");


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
    std::string userName = ui->username_librarian->text().toStdString();
    std::string password = ui->password_librarian->text().toStdString();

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

    if (isNameValid && islastNameValid && isUsernameValid && isPasswordValid && !user.doseUserNameExist(userName, 1)) {
        ui->frame_signUp_librarian->hide();
        success = user.addUser(name, lastName, userName, password);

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
// page 8
void MainWindow::on_R_logout_clicked()
{
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(1);
    }
    ui->username_regular->clear();
    ui->password_regular->clear();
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

/* -------------------------------------------------------------------------------------------------------*/
// page 11
void MainWindow::on_Back_button_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
}

void MainWindow::on_Borrow_button_clicked() {
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(1);
    }
    Book book;
    std::string title = ui->BsearchInput->text().toStdString();
    book.searchByTitle(title, ui->Btable);
}

void MainWindow::on_Reserve_button_clicked() {
    ui->label_B->hide();
    ui->label_R->show();
    string uid = ui->userID_regular->text().toStdString();
    ui->B_R_table->setColumnCount(8);

    QStringList headers;
    headers << "Book Type" << "ID" << "Title" << "Writer" << "Category" << "Publish Year" << "Reserve Date" << "Reserve Time";
    ui->B_R_table->setHorizontalHeaderLabels(headers);
    ui->B_R_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(12);
    }

    RegularUser user;
    user.showReservations(uid, ui->B_R_table);
}

void MainWindow::on_Return_button_clicked() {
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(3);
    }

    string uid = ui->userID_regular->text().toStdString();
    ui->Rtable->setColumnCount(8);

    QStringList headers;
    headers << "Book Type" << "ID" << "Title" << "Writer" << "Category" << "Publish Year" << "Pages" << "Rating";
    ui->Rtable->setHorizontalHeaderLabels(headers);
    ui->Rtable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    RegularUser user;
    user.showBorrow(uid, ui->Rtable);
}

// ==========================================================================
// page 11 -> 2
void MainWindow::on_Bsearch_clicked() {
    Book book;
    std::string title = ui->BsearchInput->text().toStdString();
    book.searchByTitle(title, ui->Btable);
}

void MainWindow::on_Bback_clicked() {
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->Btable->setRowCount(0);
    ui->BsearchInput->clear();
    ui->BbookID_input->clear();
    ui->Btitle_line->clear();
    ui->Bwriter_line->clear();
    ui->Bcategory_line->clear();
    ui->Bpublished_line->clear();
    ui->Bmajor_line->clear();
    ui->Bpages_line->clear();
    ui->Bissue_line->clear();
    ui->Bnext->setDisabled(true);
    ui->Bsubmit->setEnabled(true);
}

void MainWindow::on_Bcancel_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->Btable->setRowCount(0);
    ui->BsearchInput->clear();
    ui->BbookID_input->clear();
    ui->Btitle_line->clear();
    ui->Bwriter_line->clear();
    ui->Bcategory_line->clear();
    ui->Bpublished_line->clear();
    ui->Bmajor_line->clear();
    ui->Bpages_line->clear();
    ui->Bissue_line->clear();
    ui->Bnext->setDisabled(true);
    ui->Bsubmit->setEnabled(true);
}

void MainWindow::on_Bsubmit_clicked() {
    bool found = false;
    std::string id = ui->BbookID_input->text().toStdString();
    string input = Book::findFileForBID(id);

    if(input == "CSVs Files/Book/AddTextBook.csv") {
        TextBook book;
        found = book.search_edit(id, ui->dump, ui->Btitle_line, ui->Bwriter_line, ui->Bcategory_line, ui->Bmajor_line, ui->Bpublished_line, ui->Bpages_line, ui->dump_1, ui->dump, ui->dump, ui->dump, ui->dump);
        ui->Bissue_line->setDisabled(true);
    } else if(input == "CSVs Files/Book/AddMagazine.csv") {
        Magazine book;
        found = book.search_edit(id, ui->dump, ui->Btitle_line, ui->Bwriter_line, ui->Bcategory_line,  ui->Bpublished_line, ui->Bpages_line, ui->Bissue_line, ui->dump_1, ui->dump, ui->dump, ui->dump, ui->dump);
        ui->Bmajor_line->setDisabled(true);
    } else if(input == "CSVs Files/Book/AddReferenceBook.csv") {
        ReferenceBook book;
        found = book.search_edit(id, ui->dump, ui->Btitle_line, ui->Bwriter_line, ui->Bcategory_line,  ui->Bpublished_line, ui->Bpages_line, ui->dump_1, ui->dump, ui->dump, ui->dump, ui->dump);
        ui->Bissue_line->setDisabled(true);
        ui->Bmajor_line->setDisabled(true);
    }

    if(!found) {
        ui->Btitle_line->clear();
        ui->Bwriter_line->clear();
        ui->Bcategory_line->clear();
        ui->Bpublished_line->clear();
        ui->Bmajor_line->clear();
        ui->Bpages_line->clear();
        ui->Bissue_line->clear();
        ui->Bnext->setDisabled(true);
        ui->Bsubmit->setEnabled(true);
    } else {
        ui->Bnext->setEnabled(true);
        ui->Bsubmit->setDisabled(true);
    }
}

void MainWindow::on_Bnext_clicked() {
    string bid = ui->BbookID_input->text().toStdString();
    string uid = ui->userID_regular->text().toStdString();
    if (uid.empty()) { return; }

    RegularUser user;
    BookStatus result = user.borrowBook(uid, bid);

    if (ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(2);
    }

    ui->bookBorrowed->hide();
    ui->bookUnavailable->hide();
    ui->bookUnavailable_2->hide();
    ui->alreadyInInventory->hide();
    ui->error_fileSystem->hide();

    switch (result) {
    case SUCCESS:
        ui->bookBorrowed->show();
        break;
    case UNAVAILABLE:
        ui->bookUnavailable->show();
        break;
    case RESERVED_NOT_YOUR_TURN:
        ui->bookUnavailable_2->show();
        break;
    case INBORROW:
        ui->BBookShelf_2->setEnabled(true);
        ui->label_210->setText("The Book is already in your inventory");
        ui->alreadyInInventory->show();
        break;
    case IMPOSSIBLE:
        ui->BBookShelf_2->setDisabled(true);
        ui->label_210->setText("You Cannot Borrow a Reference Book");
        ui->alreadyInInventory->show();
        break;
    case FILE_ERROR:
    case GENERAL_ERROR:
        ui->error_fileSystem->show();
        break;
    default:
        break;
    }

    if (result != UNAVAILABLE) {
        ui->Btable->setRowCount(0);
        ui->BsearchInput->clear();
        ui->BbookID_input->clear();
        ui->Btitle_line->clear();
        ui->Bwriter_line->clear();
        ui->Bcategory_line->clear();
        ui->Bpublished_line->clear();
        ui->Bmajor_line->clear();
        ui->Bpages_line->clear();
        ui->Bissue_line->clear();
        ui->Bnext->setDisabled(true);
        ui->Bsubmit->setEnabled(true);
    }
    Book::increment_decrement_function(bid,VIEW,ADD);
}

// ==========================================================================
// page 11 -> 3
void MainWindow::on_MainMenu_1_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->bookBorrowed->hide();
}

void MainWindow::on_MainMenu_2_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->bookUnavailable->hide();
    ui->Btable->setRowCount(0);
    ui->BsearchInput->clear();
    ui->BbookID_input->clear();
    ui->Btitle_line->clear();
    ui->Bwriter_line->clear();
    ui->Bcategory_line->clear();
    ui->Bpublished_line->clear();
    ui->Bmajor_line->clear();
    ui->Bpages_line->clear();
    ui->Bissue_line->clear();
    ui->Bnext->setDisabled(true);
    ui->Bsubmit->setEnabled(true);
}

void MainWindow::on_MainMenu_3_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->bookUnavailable_2->hide();
}

void MainWindow::on_MainMenu_4_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->error_fileSystem->hide();
}

void MainWindow::on_MainMenu_6_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->reserveSuccess->hide();
    ui->Btable->setRowCount(0);
    ui->BsearchInput->clear();
    ui->BbookID_input->clear();
    ui->Btitle_line->clear();
    ui->Bwriter_line->clear();
    ui->Bcategory_line->clear();
    ui->Bpublished_line->clear();
    ui->Bmajor_line->clear();
    ui->Bpages_line->clear();
    ui->Bissue_line->clear();
    ui->Bnext->setDisabled(true);
    ui->Bsubmit->setEnabled(true);
}

void MainWindow::on_MainMenu_7_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->alreadyInInventory->hide();
}

void MainWindow::on_BreserveBook_clicked() {
    string bid = ui->BbookID_input->text().toStdString();
    string uid = ui->userID_regular->text().toStdString();
    bid = cleanString(bid);
    if(uid.empty()) { return;}

    RegularUser user;
    bool result = user.reserveBook(bid,uid);

    ui->bookUnavailable->hide();
    if(result) {
        ui->label_209->setText("Reservation Successfull");
        ui->reserveSuccess->show();
    } else {
        ui->label_209->setText("Unexpected Error!!!");
        ui->reserveSuccess->show();
    }
}

void MainWindow::on_BBookShelf_clicked() {
    MainWindow::on_bookShelf_clicked();
    ui->bookBorrowed->hide();
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
}

void MainWindow::on_BBookShelf_2_clicked() {
    MainWindow::on_bookShelf_clicked();
    ui->alreadyInInventory->hide();
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
}

// ==========================================================================
// page 11 -> 4
void MainWindow::on_Rback_clicked() {
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->Rtable->setRowCount(0);
    ui->RbookID_input->clear();
    ui->Rtitle_line->clear();
    ui->Rwriter_line->clear();
    ui->Rcategory_line->clear();
    ui->Rpublished_line->clear();
    ui->Rmajor_line->clear();
    ui->Rpages_line->clear();
    ui->Rissue_line->clear();
    ui->Rlevel_line->clear();
    ui->Rnext->setDisabled(true);
    ui->Rsubmit->setEnabled(true);
}

void MainWindow::on_Rcancel_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->Rtable->setRowCount(0);
    ui->RbookID_input->clear();
    ui->Rtitle_line->clear();
    ui->Rwriter_line->clear();
    ui->Rcategory_line->clear();
    ui->Rpublished_line->clear();
    ui->Rmajor_line->clear();
    ui->Rpages_line->clear();
    ui->Rissue_line->clear();
    ui->Rlevel_line->clear();
    ui->Rnext->setDisabled(true);
    ui->Rsubmit->setEnabled(true);
}

void MainWindow::on_Rsubmit_clicked() {
    bool found = false;
    std::string id = ui->RbookID_input->text().toStdString();
    string input = Book::findFileForBID(id);

    if(input == "CSVs Files/Book/AddTextBook.csv") {
        TextBook book;
        found = book.search_edit(id, ui->dump, ui->Rtitle_line, ui->Rwriter_line, ui->Rcategory_line, ui->Rmajor_line, ui->Rpublished_line, ui->Rpages_line, ui->dump_1, ui->dump, ui->dump, ui->dump, ui->dump);
        ui->Rissue_line->setDisabled(true);
    } else if(input == "CSVs Files/Book/AddMagazine.csv") {
        Magazine book;
        found = book.search_edit(id, ui->dump, ui->Rtitle_line, ui->Rwriter_line, ui->Rcategory_line,  ui->Rpublished_line, ui->Rpages_line, ui->Rissue_line, ui->dump_1, ui->dump, ui->dump, ui->dump, ui->dump);
        ui->Rlevel_line->setDisabled(true);
        ui->Rmajor_line->setDisabled(true);
    } else if(input == "CSVs Files/Book/AddReferenceBook.csv") {
        ReferenceBook book;
        found = book.search_edit(id, ui->dump, ui->Rtitle_line, ui->Rwriter_line, ui->Rcategory_line,  ui->Rpublished_line, ui->Rpages_line, ui->dump_1, ui->dump, ui->dump, ui->dump, ui->dump);
        ui->Rissue_line->setDisabled(true);
        ui->Rlevel_line->setDisabled(true);
        ui->Rmajor_line->setDisabled(true);
    }

    if(!found) {
        ui->Rtitle_line->clear();
        ui->Rwriter_line->clear();
        ui->Rcategory_line->clear();
        ui->Rpublished_line->clear();
        ui->Rmajor_line->clear();
        ui->Rpages_line->clear();
        ui->Rissue_line->clear();
        ui->Rlevel_line->clear();
        ui->Rnext->setDisabled(true);
        ui->Rsubmit->setEnabled(true);
    } else {
        ui->Rnext->setEnabled(true);
        ui->Rsubmit->setDisabled(true);
    }
}

void MainWindow::on_Rnext_clicked() {
    string bid = ui->RbookID_input->text().toStdString();
    string uid = ui->userID_regular->text().toStdString();
    if (uid.empty()) { return; }

    RegularUser user;
    BookStatus result = user.returnBook(uid, bid);

    if (ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(4);
    }

    ui->returned->hide();
    ui->notBorrowed->hide();
    ui->fileSystem_error->hide();
    ui->rateing->hide();
    ui->MainMenu_R2->hide();

    switch (result) {
    case SUCCESS:
        ui->returned->show();
        ui->rateing->show();
        break;
    case NOT_BORROWED:
        ui->notBorrowed->show();
        break;
    case FILE_ERROR:
    case GENERAL_ERROR:
        ui->error_fileSystem->show();
        break;
    default:
        break;
    }

    ui->Rtable->setRowCount(0);
    ui->Rtitle_line->clear();
    ui->Rwriter_line->clear();
    ui->Rcategory_line->clear();
    ui->Rpublished_line->clear();
    ui->Rmajor_line->clear();
    ui->Rpages_line->clear();
    ui->Rissue_line->clear();
    ui->Rlevel_line->clear();
    ui->Rnext->setDisabled(true);
    ui->Rsubmit->setEnabled(true);
}

// ==========================================================================
// page 11 -> 5
void MainWindow::on_MainMenu_R1_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->fileSystem_error->hide();
    ui->RbookID_input->clear();
}

void MainWindow::on_MainMenu_R2_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->returned->hide();
    ui->RbookID_input->clear();
}

void MainWindow::on_MainMenu_R3_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->notBorrowed->hide();
    ui->RbookID_input->clear();
}

void MainWindow::on_rate_submit_clicked() {
    ui->MainMenu_R2->show();
    ui->rateing->hide();
    string bid = ui->RbookID_input->text().toStdString();
    bid = cleanString(bid);
    switch(this->rate) {
        case ONE_STAR: Book::increment_decrement_function(bid, SUM, ADD, 1);
            break;
        case TWO_STAR: Book::increment_decrement_function(bid, SUM, ADD, 2);
            break;
        case THREE_STAR: Book::increment_decrement_function(bid, SUM, ADD, 3);
            break;
        case FOUR_STAR: Book::increment_decrement_function(bid, SUM, ADD, 4);
            break;
        case FIVE_STAR: Book::increment_decrement_function(bid, SUM, ADD, 5);
            break;
        default:
            break;
    }
    Book::increment_decrement_function(bid, COUNT, ADD);
}

void MainWindow::updateStarIcons(int rating) {

    QList<QToolButton*> stars;

    stars.append(ui->star1);
    stars.append(ui->star2);
    stars.append(ui->star3);
    stars.append(ui->star4);
    stars.append(ui->star5);

    const QIcon& unselectedStar = isLightTheme ? black_star : white_star;

    for (int i = 0; i < stars.size(); ++i) {
        if (i < rating) {
            stars[i]->setIcon(gold_star);
        } else {
            stars[i]->setIcon(unselectedStar);
        }
    }
}

void MainWindow::on_star1_clicked() {
    this->rate = ONE_STAR;
    updateStarIcons(1);
}

void MainWindow::on_star2_clicked() {
    this->rate = TWO_STAR;
    updateStarIcons(2);
}

void MainWindow::on_star3_clicked() {
    this->rate = THREE_STAR;
    updateStarIcons(3);
}

void MainWindow::on_star4_clicked() {
    this->rate = FOUR_STAR;
    updateStarIcons(4);
}

void MainWindow::on_star5_clicked() {
    this->rate = FIVE_STAR;
    updateStarIcons(5);
}

void MainWindow::on_BBookShelf_5_clicked() {
    MainWindow::on_bookShelf_clicked();
    ui->notBorrowed->hide();
    ui->Rtable->setRowCount(0);
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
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
}
