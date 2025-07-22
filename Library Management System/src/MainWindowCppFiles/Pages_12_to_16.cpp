#include "include/Log_And_Validation_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"
#include "Mainwindow_Class.hpp"
#include "ui_mainwindow.h"
#include <QStandardItemModel>
#include <QMainWindow>
#include <filesystem>
#include <QSettings>

using namespace std;

string cleanString(const string &s);

string levelToString(UserLevel level);

string doubleFormat(const string& number_string);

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
    ui->frame_59->show();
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

/* -------------------------------------------------------------------------------------------------------*/
