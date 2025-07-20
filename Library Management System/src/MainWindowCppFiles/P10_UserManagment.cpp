#include "Mainwindow_Class.hpp"
#include <QMainWindow>
#include "ui_mainwindow.h"
#include "include/Log_And_Validation_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"
#include <filesystem>

string cleanString(const string &s);

string levelToString(UserLevel level);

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

    Logger::getInstance().log(INFO, "UserDelete", "Librarian initiated a search for user ID '" + id + "' to delete.");
    int found = user.deleteUserSearch(id, ui->UID_D_ID, ui->UID_D_name, ui->UID_D_lastName, ui->UID_D_userName, ui->UID_D_pass, ui->UID_D_balance, ui->UID_D_fine);

    count_3 = 1;
    ui->frame_51->hide();
    ui->UID_table_3->setRowCount(0);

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

    UserLevel level = Librarian::set_get_level(userID, GET, TECHNICIAN);
    UserLevel levelID = Librarian::set_get_level(id, GET, TECHNICIAN);

    Logger::getInstance().log(INFO, "UserEdit", "Librarian initiated a search for user ID '" + id + "' to edit.");

    Librarian user;
    bool found = user.search_edit_user(id, ui->edit, ui->edit_6, ui->edit_2, ui->edit_3, ui->edit_7, ui->edit_4, ui->edit_8, ui->edit_5);

    ui->frame_57->hide();
    count_4 = 1;
    ui->UID_table_4->setRowCount(0);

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

/* -------------------------------------------------------------------------------------------------------*/
