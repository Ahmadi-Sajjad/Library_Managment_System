#include "include/Log_And_Validation_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"
#include "Mainwindow_Class.hpp"
#include "ui_mainwindow.h"
#include <QMainWindow>
#include <filesystem>
#include <QSettings>

using namespace std;


string cleanString(const string &s);

string levelToString(UserLevel level);

string doubleFormat(const string& number_string);

UserLevel stringToLevel(const string& roleStr) {
    string cleanRole = cleanString(roleStr);

    if (cleanRole == "HeadLibrarian") return HEAD_LIBRARIAN;
    if (cleanRole == "Technician")    return TECHNICIAN;
    if (cleanRole == "Manager")       return MANAGER;
    if (cleanRole == "Assistant")     return ASSISTANT;
    if (cleanRole == "Accountant")    return ACCOUNTANT;

    return LEVEL_NOT_FOUND;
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

void MainWindow::on_remove_user_clicked() {
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(2);
    }
}

void MainWindow::on_Edit_user_clicked() {
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(3);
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
    Librarian user;
    string I_ID = ui->userID_search->text().toStdString();
    user.searchUser(BY_ID, I_ID, ui->UID_table_1);
}

void MainWindow::on_search_title_UID_clicked() {
    ui->UID_table_2->setRowCount(0);
    Librarian user;
    string I_ID = ui->title_search_UID->text().toStdString();
    user.searchUser(BY_NAME, I_ID, ui->UID_table_2);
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
        Librarian user;
        user.listAllUsers(ui->allUsers_table);
    }
}

void MainWindow::on_alluser_list_back_clicked() {
    ui->UID_table_1->setRowCount(0);
    ui->allUsers_table->setRowCount(0);
    ui->userID_search->clear();
    ui->tabWidget_4->setCurrentIndex(0);
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
}

// ==========================================================================
// page 10 -> 3
void MainWindow::on_search_delete_user_clicked() {
    Librarian user;
    string id = ui->userID_search_delete->text().toStdString();
    string myID = ui->userID_librarian->text().toStdString();

    Logger::getInstance().log(INFO, "UserDelete", "Librarian initiated a search for user ID '" + id + "' to delete.");

    count_3 = 1;
    ui->frame_51->hide();
    ui->UID_table_3->setRowCount(0);

    if(cleanString(myID) == cleanString(id)) {
        Logger::getInstance().log(WARNING, "UserDelete", "User '" + myID + "' attempted to delete their own account. Action blocked.");
        ui->frame_76->show();
        return;
    }

    int found = user.deleteUserSearch(id, ui->UID_D_ID, ui->UID_D_name, ui->UID_D_lastName, ui->UID_D_userName, ui->UID_D_pass, ui->UID_D_balance, ui->UID_D_fine);

    if (found == 1 || found == 2) {
        string userType = (found == 1) ? "Regular User" : "Librarian";
        Logger::getInstance().log(DEBUG, "UserDelete", "Found " + userType + " with ID '" + id + "'. Displaying details.");

        ui->frame_47->show();
        ui->frame_48->hide();
        ui->frame_49->hide();
        ui->UID_D_type->setText(QString::fromStdString(userType));
    } else {
         Logger::getInstance().log(WARNING, "UserDelete", "Search for user ID '" + id + "' found no results.");
        ui->UID_notFound->setText("User Not Found!");
        ui->UID_notFound->show();
        ui->UID_failed->hide();
        ui->frame_47->hide();
        ui->frame_48->show();
    }
    ui->userID_search_delete->setDisabled(true);
    ui->search_delete_user->setDisabled(true);
}

void MainWindow::on_UID_OK_2_clicked() {
    ui->frame_48->hide();
    ui->UID_notFound->hide();
    ui->UID_failed->hide();
    ui->userID_search_delete->setEnabled(true);
    ui->search_delete_user->setEnabled(true);
}

void MainWindow::on_UID_OK_clicked() {
    ui->frame_49->hide();
    ui->UID_notFound->hide();
    ui->UID_failed->hide();
    ui->userID_search_delete->setEnabled(true);
    ui->search_delete_user->setEnabled(true);
}

void MainWindow::on_UID_cancelDelete_clicked() {
    ui->frame_47->hide();
    ui->UID_D_ID->clear();
    ui->UID_D_name->clear();
    ui->UID_D_lastName->clear();
    ui->UID_D_userName->clear();
    ui->UID_D_pass->clear();
    ui->UID_D_balance->clear();
    ui->UID_D_fine->clear();
    ui->UID_D_type->clear();
    ui->userID_search_delete->setEnabled(true);
    ui->search_delete_user->setEnabled(true);
}

void MainWindow::on_UID_Back_Delete_clicked() {
    ui->frame_47->hide();
    ui->frame_48->hide();
    ui->frame_49->hide();
    ui->userID_search_delete->clear();
    ui->userID_search_delete->setEnabled(true);
    ui->search_delete_user->setEnabled(true);
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
    count_3 = 1;
    ui->frame_51->hide();
}

void MainWindow::on_UID_MainMenu_Delete_clicked() {
    ui->frame_47->hide();
    ui->frame_48->hide();
    ui->frame_49->hide();
    ui->userID_search_delete->clear();
    ui->userID_search_delete->setEnabled(true);
    ui->search_delete_user->setEnabled(true);
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
    count_3 = 1;
    ui->frame_51->hide();
}

void MainWindow::on_search_Name_Delete_clicked() {
    bool checked = count_3 % 2 == 0 ? false : true;
    if(checked) {
        ui->frame_51->show();
    } else {
        ui->frame_51->hide();
        ui->UID_table_3->setRowCount(0);
    }
    count_3++;
}

void MainWindow::on_search_name_clicked() {
    ui->UID_table_3->setRowCount(0);
    Librarian user;
    string I_ID = ui->name_search->text().toStdString();
    user.searchUser(BY_NAME, I_ID, ui->UID_table_3);
}

void MainWindow::on_UID_confirm_delete_clicked() {
    Librarian user;
    bool flag = false;
    string id = ui->userID_search_delete->text().toStdString();
    General choice;
    string userTypeStr;

    Logger::getInstance().log(INFO, "UserDelete", "Librarian confirmed deletion for user ID: '" + id + "'");

    string str = id.substr(0,2);

    if(str == "LI") {
        choice = L_USER;
        userTypeStr = "Librarian";
    } else if(str == "UI") {
        choice = R_USER;
        userTypeStr = "Regular User";
    } else {
        choice = NONE;
        userTypeStr = "Invalid Type";
    }

    if (choice != NONE) {
        flag = user.deleteUser(id, choice);
    } else {
        Logger::getInstance().log(WARNING, "UserDelete", "Deletion failed: Invalid user ID format for '" + id + "'.");
    }

    if(flag) {
        Logger::getInstance().log(INFO, "UserDelete", "Successfully deleted " + userTypeStr + " with ID: '" + id + "'");
        ui->frame_47->hide();
        ui->frame_48->hide();
        ui->frame_49->show();
    } else {
        Logger::getInstance().log(ERROR, "UserDelete", "Overall deletion process failed for user ID: '" + id + "'.");
        ui->UID_notFound->hide();
        ui->frame_49->hide();
        ui->UID_failed->setText("Couldn't Delete User Account, Try Again.");
        ui->UID_failed->show();
        ui->frame_48->show();
    }
}

void MainWindow::on_UID_OK_5_clicked() {
    ui->frame_76->hide();
    ui->userID_search_delete->clear();
}

// ==========================================================================
// page 10 -> 4
void MainWindow::on_UID_Back_edit_clicked() {
    ui->frame_53->hide();
    ui->frame_55->hide();
    ui->frame_56->hide();
    ui->userID_search_edit->clear();
    ui->userID_search_edit->setEnabled(true);
    ui->search_edit_user->setEnabled(true);
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
    count_4 = 1;
    ui->frame_57->hide();
    ui->error_name->hide();
    ui->error_lastName->hide();
    ui->error_userName->hide();
    ui->error_password->hide();
    ui->name_search_2->clear();
    ui->error_balance->hide();
    ui->error_fine->hide();
}

void MainWindow::on_UID_MainMenu_edit_clicked() {
    ui->frame_53->hide();
    ui->frame_55->hide();
    ui->frame_56->hide();
    ui->userID_search_edit->clear();
    ui->userID_search_edit->setEnabled(true);
    ui->search_edit_user->setEnabled(true);
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(8);
    }
    if(ui->stackedWidget_2) {
        ui->stackedWidget_2->setCurrentIndex(0);
    }
    count_4 = 1;
    ui->frame_57->hide();
    ui->error_name->hide();
    ui->error_lastName->hide();
    ui->error_userName->hide();
    ui->error_password->hide();
    ui->name_search_2->clear();
    ui->error_balance->hide();
    ui->error_fine->hide();
}

void MainWindow::on_search_Name_edit_clicked() {
    bool checked = count_4 % 2 == 0 ? false : true;
    if(checked) {
        ui->frame_57->show();
    } else {
        ui->frame_57->hide();
        ui->UID_table_4->setRowCount(0);
    }
    count_4++;
}

void MainWindow::on_UID_cancelEdit_clicked() {
    ui->frame_55->hide();
    ui->edit->clear();
    ui->edit_2->clear();
    ui->edit_3->clear();
    ui->edit_4->clear();
    ui->edit_5->clear();
    ui->edit_6->clear();
    ui->edit_7->clear();
    ui->edit_8->clear();
    ui->userID_search_edit->setEnabled(true);
    ui->search_edit_user->setEnabled(true);
    ui->error_name->hide();
    ui->error_lastName->hide();
    ui->error_userName->hide();
    ui->error_password->hide();
}

void MainWindow::on_UID_OK_4_clicked() {
    ui->frame_56->hide();
    ui->UID_notFound_edit->hide();
    ui->UID_failed_edit->hide();
    ui->userID_search_edit->setEnabled(true);
    ui->search_edit_user->setEnabled(true);
}

void MainWindow::on_UID_OK_3_clicked() {
    ui->frame_53->hide();
    ui->UID_notFound_edit->hide();
    ui->UID_failed_edit->hide();
    ui->userID_search_edit->setEnabled(true);
    ui->search_edit_user->setEnabled(true);
}

void MainWindow::on_search_name_2_clicked() {
    ui->UID_table_4->setRowCount(0);
    Librarian user;
    std::string I_ID = ui->name_search_2->text().toStdString();
    user.searchUser(BY_NAME, I_ID, ui->UID_table_4);
}

void MainWindow::on_search_edit_user_clicked() {
    string id = ui->userID_search_edit->text().toStdString();
    string userID = ui->userID_librarian->text().toStdString();

    Logger::getInstance().log(INFO, "UserEdit", "Librarian initiated a search for user ID '" + id + "' to edit.");

    ui->frame_57->hide();
    count_4 = 1;
    ui->UID_table_4->setRowCount(0);

    if(cleanString(userID) == cleanString(id)) {
        Logger::getInstance().log(WARNING, "UserDelete", "User '" + userID + "' attempted to edit their own account. Action blocked.");
        ui->frame_77->show();
        return;
    }

    UserLevel level = Librarian::set_get_level(userID, GET, TECHNICIAN);
    UserLevel levelID = Librarian::set_get_level(id, GET, TECHNICIAN);

    Librarian user;
    bool found = user.search_edit_user(id, ui->edit, ui->edit_6, ui->edit_2, ui->edit_3, ui->edit_7, ui->edit_4, ui->edit_8, ui->edit_5);

    if (found) {
        Logger::getInstance().log(DEBUG, "UserEdit", "Found user '" + id + "'. Displaying edit form.");
        ui->frame_55->show();
        ui->frame_53->hide();
        ui->frame_56->hide();

        if(id.find("LI") != string::npos) {
            switch(levelID) {
            case HEAD_LIBRARIAN: ui->comboBox_2->setCurrentIndex(0); break;
            case TECHNICIAN: ui->comboBox_2->setCurrentIndex(1); break;
            case MANAGER: ui->comboBox_2->setCurrentIndex(2); break;
            case ASSISTANT: ui->comboBox_2->setCurrentIndex(3); break;
            case ACCOUNTANT: ui->comboBox_2->setCurrentIndex(4); break;
            default:
                break;
            }
        }

        if (level == TECHNICIAN || level == HEAD_LIBRARIAN) {
            ui->widget_151->show();
        } else {
            ui->widget_151->hide();
        }

    } else {
        Logger::getInstance().log(WARNING, "UserEdit", "Search for user ID '" + id + "' found no results.");
        ui->UID_notFound_edit->setText("User Not Found!");
        ui->UID_notFound_edit->show();
        ui->UID_failed_edit->hide();
        ui->frame_55->hide();
        ui->frame_53->show();
    }
    ui->userID_search_edit->setEnabled(true);
    ui->search_edit_user->setEnabled(true);
}

void MainWindow::on_UID_confirm_edit_clicked() {
    Librarian user;
    bool flag;
    string id = ui->userID_search_edit->text().toStdString();

    General choice;
    string userTypeStr;
    string str = id.substr(0,2);

    string name = ui->edit_6->text().toStdString();
    string lastName = ui->edit_2->text().toStdString();
    string userName = ui->edit_3->text().toStdString();
    string pass = ui->edit_7->text().toStdString();
    string balance = ui->edit_4->text().toStdString();
    string fine = ui->edit_8->text().toStdString();
    string role = ui->comboBox_2->currentText().toStdString();

    Logger::getInstance().log(INFO, "UserEdit", "Librarian confirmed edits for user ID: " + id);

    if(str == "LI") {
        choice = L_USER;
        userTypeStr = "Librarian";
    } else if(str == "UI") {
        choice = R_USER;
        userTypeStr = "Regular User";
    } else {
        choice = NONE;
        userTypeStr = "Invalid Type";
    }

    bool isValidName = Validation::isValidString(name);
    bool isValidLastName = Validation::isValidString(lastName);
    bool isValiduserName = Validation::isValidUserName(userName);
    bool isValidPassword = Validation::isValidPassword(pass);
    bool isValidBalance = false;
    bool isValidFine = false;

    if (choice == R_USER) {
        isValidBalance = Validation::isValidDouble(balance);
        isValidFine = Validation::isValidDouble(fine);
    } else {
        isValidBalance = true;
        isValidFine = true;
    }

    if(!isValidName) {
        Logger::getInstance().log(WARNING, "UserValidation", "Edit failed for " + id + ": Invalid name.");
        ui->error_name->show();
        ui->error_name->setText("It must be (a-z)/(A-Z).");
    } else { ui->error_name->hide(); }

    if(!isValidLastName) {
        Logger::getInstance().log(WARNING, "UserValidation", "Edit failed for " + id + ": Invalid last name.");
        ui->error_lastName->show();
        ui->error_lastName->setText("It must be (a-z)/(A-Z).");
    } else { ui->error_lastName->hide(); }

    if(!isValiduserName) {
        Logger::getInstance().log(WARNING, "UserValidation", "Edit failed for " + id + ": Invalid user name.");
        ui->error_userName->show();
        ui->error_userName->setText("It must be 5 to 16 digits.");
    } else { ui->error_userName->hide(); }

    if(!isValidPassword) {
        Logger::getInstance().log(WARNING, "UserValidation", "Edit failed for " + id + ": Invalid password.");
        ui->error_password->show();
        ui->error_password->setText("It must be at least 5 digit.");
    } else { ui->error_password->hide(); }

    if(!isValidBalance) {
        Logger::getInstance().log(WARNING, "UserValidation", "Edit failed for " + id + ": Invalid balance.");
        ui->error_balance->show();
        ui->error_balance->setText("It must be positive.");
    } else { ui->error_balance->hide(); }

    if(!isValidFine) {
        Logger::getInstance().log(WARNING, "UserValidation", "Edit failed for " + id + ": Invalid fine.");
        ui->error_fine->show();
        ui->error_fine->setText("It must be positive.");
    } else { ui->error_fine->hide(); }

    if ((choice != NONE) && isValidName && isValidLastName && isValiduserName && isValidPassword && isValidBalance && isValidFine) {
        UserLevel input = stringToLevel(cleanString(role));
        flag = user.editUser(id, choice, name, lastName, userName, pass, balance, fine, input);
        ui->widget_151->hide();

        if(flag) {
            Logger::getInstance().log(INFO, "UserEdit", "Successfully saved changes for user ID: " + id);
            ui->frame_55->hide();
            ui->frame_53->hide();
            ui->frame_56->show();
            ui->name_search_2->clear();

        } else {
            Logger::getInstance().log(ERROR, "UserEdit", "editUser method returned false for ID: " + id + ". File write may have failed.");
            ui->UID_notFound_edit->hide();
            ui->frame_56->hide();
            ui->UID_failed_edit->setText("Couldn't Edit User's Info, Try Again.");
            ui->UID_failed_edit->show();
            ui->frame_53->show();
        }
    }
}

void MainWindow::on_UID_OK_6_clicked() {
    ui->frame_77->hide();
    ui->userID_search_edit->clear();
}

/* -------------------------------------------------------------------------------------------------------*/
// page 11
void MainWindow::on_Back_button_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
}

void MainWindow::on_Borrow_button_clicked() {
    string title = ui->BsearchInput->text().toStdString();
    Logger::getInstance().log(INFO, "BookSearch", "User initiated a search for borrowing. Title: '" + title + "'");

    ui->Btable->setColumnCount(9);
    QStringList headers;
    headers << "ID" << "Type" << "Title" << "Writer" << "Category" << "Published" << "Available" << "Issue";
    ui->Btable->setHorizontalHeaderLabels(headers);
    ui->Btable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->Btable->setRowCount(0);

    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(1);
    }

    Book book;
    book.searchByTitle(title, ui->Btable);
}

void MainWindow::on_Reserve_button_clicked() {
    ui->label_B->hide();
    ui->label_R->show();
    ui->cancelReservation->show();
    string uid = ui->userID_regular->text().toStdString();

    Logger::getInstance().log(INFO, "UserActivity", "User '" + uid + "' viewed their reservation list.");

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

void MainWindow::on_AsearchButton_clicked() {
    ui->table_Asearch_2->setColumnCount(7);
    QStringList headers = {"Type", "ID", "Title", "Writer", "Category", "Published", "Rating"};
    ui->table_Asearch_2->setHorizontalHeaderLabels(headers);
    ui->table_Asearch_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(5);
    }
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
    string id = ui->BbookID_input->text().toStdString();
    string input = Book::findFileForBID(id);
    ui->id_notFound_book->hide();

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
        ui->id_notFound_book->show();
    } else {
        ui->Bnext->setEnabled(true);
        ui->Bsubmit->setDisabled(true);
        ui->id_notFound_book->hide();
    }
}

void MainWindow::on_Bnext_clicked() {
    string bid = ui->BbookID_input->text().toStdString();
    string uid = ui->userID_regular->text().toStdString();
    if (uid.empty()) { return; }
    QSettings settings("settings.ini", QSettings::IniFormat);
    int borrow = settings.value("LibraryRules/MaxBorrowAmount").toInt();
    string bookNumber = cleanString(to_string(borrow));

    Logger::getInstance().log(INFO, "BorrowAction", "User '" + uid + "' initiated borrow attempt for book '" + bid + "'.");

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
    ui->fine_error->hide();
    ui->Borrow_Reserve_error->hide();
    ui->widget_168->hide();
    ui->label_277->hide();

    switch (result) {
    case SUCCESS: {
        ui->bookBorrowed->show();
        Logger::getInstance().log(INFO, "BorrowResult", "Borrow successful for user '" + uid + "', book '" + bid + "'.");
        break;
    }
    case UNAVAILABLE:
        ui->label_200->clear();
        ui->label_200->setText("You Can Reserve it Now");
        ui->BreserveBook->setEnabled(true);
        ui->bookUnavailable->show();
        Logger::getInstance().log(INFO, "BorrowResult", "Borrow failed: Book '" + bid + "' is unavailable.");
        break;
    case RESERVED_NOT_YOUR_TURN:
        ui->bookUnavailable_2->show();
        Logger::getInstance().log(INFO, "BorrowResult", "Borrow failed: Book '" + bid + "' is reserved and it is not user '" + uid + "'s turn.");
        break;
    case INBORROW:
        ui->BBookShelf_2->setEnabled(true);
        ui->label_210->setText("The Book is already in your inventory");
        ui->alreadyInInventory->show();
        Logger::getInstance().log(WARNING, "BorrowResult", "Borrow failed: User '" + uid + "' already has book '" + bid + "' in their inventory.");
        break;
    case IMPOSSIBLE:
        ui->BBookShelf_2->setDisabled(true);
        ui->label_210->setText("You Cannot Borrow a Reference Book");
        ui->alreadyInInventory->show();
        Logger::getInstance().log(WARNING, "BorrowResult", "Borrow failed: User '" + uid + "' attempted to borrow non-borrowable reference book '" + bid + "'.");
        break;
    case RESERVE_QUEUE_FULL:
        ui->label_200->clear();
        ui->label_200->setText("Reserve Queue is Full");
        ui->bookUnavailable->show();
        ui->BreserveBook->setDisabled(true);
        Logger::getInstance().log(WARNING, "BorrowResult", "Borrow failed: Book '" + bid + "' is unavailable and its reservation queue is full.");
        break;
    case BORROW_AMOUNT_EXCEEDED:
        ui->Borrow_Reserve_error->show();
        ui->label_276->clear();
        ui->label_276->setText((QString::fromStdString(bookNumber) + " Books at a Time"));
        ui->widget_168->show();
        Logger::getInstance().log(WARNING, "BorrowResult", "Borrow failed: User '" + uid + "' has reached their maximum borrow limit.");
        break;
    case FILE_ERROR:
    case GENERAL_ERROR:
        ui->error_fileSystem->show();
        Logger::getInstance().log(ERROR, "BorrowResult", "Borrow failed for book '" + bid + "' due to a file system or general error.");
        break;
    case FINE: {
        double fine;
        ui->fine_error->show();
        RegularUser::moneyManagement(uid,FINE, fine);
        string finestr = doubleFormat(to_string(fine));
        ui->fine_line_edit_2->clear();
        ui->fine_line_edit_2->setText(QString::fromStdString(finestr));
        Logger::getInstance().log(WARNING, "BorrowResult", "Borrow failed: User '" + uid + "' has an outstanding fine of " + finestr + ".");
        break;
    }
    default:
        Logger::getInstance().log(ERROR, "BorrowResult", "Borrow action for book '" + bid + "' resulted in an unknown status.");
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

void MainWindow::on_MainMenu_5_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->fine_error->hide();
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

void MainWindow::on_MainMenu_8_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->Borrow_Reserve_error->hide();
    ui->widget_168->hide();
    ui->label_277->hide();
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

void MainWindow::on_payFine_clicked() {
    if(ui->stackedWidget) {
        ui->stackedWidget->setCurrentIndex(7);
    }
    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
    ui->fine_error->hide();
    this->on_menu_clicked();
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
    string fine = "0";
    if (uid.empty()) { return; }

    Logger::getInstance().log(INFO, "ReturnAction", "User '" + uid + "' initiated return attempt for book '" + bid + "'.");

    RegularUser user;
    BookStatus result = user.returnBook(uid, bid, fine);
    fine+= "  $";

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
        ui->fine_line_edit->clear();
        ui->fine_line_edit->setText(QString::fromStdString(fine));
        Logger::getInstance().log(INFO, "ReturnResult", "Return successful for user '" + uid + "', book '" + bid + "'. Fine: " + fine);
        break;
    case NOT_BORROWED:
        ui->notBorrowed->show();
        Logger::getInstance().log(WARNING, "ReturnResult", "Return failed: User '" + uid + "' has not borrowed book '" + bid + "'.");
        break;
    case FILE_ERROR:
    case GENERAL_ERROR:
        ui->error_fileSystem->show();
        Logger::getInstance().log(ERROR, "ReturnResult", "Return failed for book '" + bid + "' due to a file system or general error.");
        break;
    default:
        Logger::getInstance().log(ERROR, "ReturnResult", "Return action for book '" + bid + "' resulted in an unknown status code.");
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
    ui->fine_line_edit->clear();
    updateStarIcons(5);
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
        Book::increment_decrement_function(bid, SUM, ADD, 5);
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

// ==========================================================================
// page 11 -> 6
void MainWindow::on_BackAsearch_2_clicked() {
    ui->titleAsearch_2->clear();
    ui->writerAsearch_2->clear();
    ui->errorTitleAsearch_2->hide();
    ui->errorWriterAsearch_2->hide();
    ui->errorCategoryAsearch_2->hide();
    ui->categoryAsearch_2->clear();
    ui->table_Asearch_2->setRowCount(0);

    if(ui->stackedWidget_3) {
        ui->stackedWidget_3->setCurrentIndex(0);
    }
}

void MainWindow::on_searchAsearch_2_clicked() {
    string title = ui->titleAsearch_2->text().toStdString();
    string writer = ui->writerAsearch_2->text().toStdString();
    string category = ui->categoryAsearch_2->text().toStdString();

    Logger::getInstance().log(INFO, "BookSearch", "Advanced search initiated. Criteria -> Title: '" + title + "', Writer: '" + writer + "', Category: '" + category + "'");

    bool allFieldsAreValid = true;
    if (!title.empty() && !Validation::isValidString(title)) {
        allFieldsAreValid = false;
        ui->errorTitleAsearch_2->show();
        Logger::getInstance().log(WARNING, "BookValidation", "Advanced search failed: Invalid title input.");
    } else {
        ui->errorTitleAsearch_2->hide();
    }

    if (!writer.empty() && !Validation::isValidString(writer)) {
        allFieldsAreValid = false;
        ui->errorWriterAsearch_2->show();
        Logger::getInstance().log(WARNING, "BookValidation", "Advanced search failed: Invalid writer input.");
    } else {
        ui->errorWriterAsearch_2->hide();
    }

    if (!category.empty() && !Validation::isValidString(category)) {
        allFieldsAreValid = false;
        ui->errorCategoryAsearch_2->show();
        Logger::getInstance().log(WARNING, "BookValidation", "Advanced search failed: Invalid category input.");
    } else {
        ui->errorCategoryAsearch_2->hide();
    }

    if (allFieldsAreValid) {
        Book::advancedSearch(ui->table_Asearch_2, title, writer, category);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
