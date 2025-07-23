#include "Mainwindow_Class.hpp"
#include <QMainWindow>
#include "ui_mainwindow.h"
#include "include/Log_And_Validation_Class.hpp"
#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"
#include <filesystem>

string cleanString(const string &s);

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

void MainWindow::on_listAllBooks_clicked() {
    isFromRegularUser = false;
    Book::listAllBooks(ui->allBook, NONE);
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(5);
    }
    ui->AcheckBox_1->setChecked(false);
    ui->AcheckBox_2->setChecked(false);
    ui->AcheckBox_3->setChecked(false);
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
    Logger::getInstance().log(INFO, "BookManagement", "Attempting to add a new TextBook.");
    bool success;
    string id;

    string t_title = ui->TB_title->text().toStdString();
    string w_writer = ui->TB_writer_2->text().toStdString();
    string c_category = ui->TB_category->text().toStdString();
    string p_PDate = ui->TB_pDate->date().toString("yyyy-MM-dd").toStdString();
    bool ok = false;
    int pa_pages = ui->TB_pages->text().trimmed().toInt(&ok);

    QString qmajor = ui->TB_major->text();
    string m_major = qmajor.toStdString();

    bool s_situation = ui->TB_situation->isChecked();
    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isMajorValid = Validation::isValidString(m_major);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid = ok && (pa_pages > 0);

    if(!isTitleValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add TextBook failed: Invalid title input.");
        ui->title_error->setText("It must be (a-z)/(A-Z).");
        ui->title_error->show();
    } else {
        ui->title_error->hide();
    }

    if(!isWriterValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add TextBook failed: Invalid writer input.");
        ui->writer_error->setText("It must be (a-z)/(A-Z).");
        ui->writer_error->show();
    } else {
        ui->writer_error->hide();
    }

    if(!isMajorValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add TextBook failed: Invalid major input.");
        ui->major_error->setText("It must be (a-z)/(A-Z).");
        ui->major_error->show();
    } else {
        ui->major_error->hide();
    }

    if(!isCategoryValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add TextBook failed: Invalid category input.");
        ui->category_error->setText("It must be (a-z)/(A-Z).");
        ui->category_error->show();
    } else {
        ui->category_error->hide();
    }

    if(!isPDateValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add TextBook failed: Invalid date input.");
        ui->pDate_error->setText("Enter a past Date.");
        ui->pDate_error->show();
    } else {
        ui->pDate_error->hide();
    }

    if(!isPagesValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add TextBook failed: Invalid pages input.");
        ui->pages_error->setText("It must be an integer and > 0.");
        ui->pages_error->show();
    } else {
        ui->pages_error->hide();
    }

    if(isTitleValid && isWriterValid && isMajorValid && isCategoryValid && isPDateValid && isPagesValid) {
        TextBook book;
        success = book.addBook(t_title, w_writer, c_category, p_PDate, to_string(pa_pages), s_situation, m_major);
        id = book.getBookID();

        if(success) {
            Logger::getInstance().log(INFO, "BookManagement", "Successfully added new TextBook. ID: " + id + ", Title: " + t_title);

            ui->frame_5->hide();
            ui->Addsuccess_text->show();

            ui->S_ID->setText(QString::fromStdString(id));
            ui->S_title->setText(QString::fromStdString(t_title));
            ui->S_writer->setText(QString::fromStdString(w_writer));
            ui->S_major->setText(QString::fromStdString(m_major));
            ui->S_category->setText(QString::fromStdString(c_category));
            ui->S_pDate->setText(QString::fromStdString(p_PDate));
            ui->S_pages->setText(QString::fromStdString(to_string(pa_pages)));
            s_situation ? ui->S_exist->setText("YES") : ui->S_exist->setText("NO");
            MainWindow::clean();
        } else {
            Logger::getInstance().log(ERROR, "BookManagement", "Failed to add new TextBook to file. Check file permissions or data format.");
        }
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
    Logger::getInstance().log(INFO, "BookManagement", "Attempting to add a new Magazine.");

    string t_title = ui->M_title->text().toStdString();
    string w_writer = ui->M_writer->text().toStdString();
    string c_category = ui->M_category->text().toStdString();
    string p_PDate = ui->M_pDate->date().toString("yyyy-MM-dd").toStdString();

    bool ok = false;
    int pa_pages = ui->M_pages->text().trimmed().toInt(&ok);

    int q_issue = ui->M_issue->value();
    string i_issue = to_string(q_issue);

    bool s_situation = ui->M_situation->isChecked();

    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid = ok && (pa_pages > 0);
    bool isIssueValid = Validation::isValidIssue(i_issue);

    if (!isTitleValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Magazine failed: Invalid title input.");
        ui->M_title_error->setText("It must be (a-z)/(A-Z).");
        ui->M_title_error->show();
    } else {
        ui->M_title_error->hide();
    }

    if (!isWriterValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Magazine failed: Invalid writer input.");
        ui->M_writer_error->setText("It must be (a-z)/(A-Z).");
        ui->M_writer_error->show();
    } else {
        ui->M_writer_error->hide();
    }

    if (!isCategoryValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Magazine failed: Invalid category input.");
        ui->M_category_error->setText("It must be (a-z)/(A-Z).");
        ui->M_category_error->show();
    } else {
        ui->M_category_error->hide();
    }

    if (!isPDateValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Magazine failed: Invalid date input.");
        ui->M_pDate_error->setText("Enter a past Date.");
        ui->M_pDate_error->show();
    } else {
        ui->M_pDate_error->hide();
    }

    if (!isPagesValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Magazine failed: Invalid pages input.");
        ui->M_pages_error->setText("It must be an integer and > 0.");
        ui->M_pages_error->show();
    } else {
        ui->M_pages_error->hide();
    }

    if (isTitleValid && isWriterValid && isCategoryValid && isPDateValid && isPagesValid && isIssueValid) {
        Magazine newbook;
        bool success = newbook.addBook(t_title, w_writer, c_category, p_PDate, to_string(pa_pages), s_situation, i_issue);
        string id = newbook.getBookID();

        if (success) {
            Logger::getInstance().log(INFO, "BookManagement", "Successfully added new Magazine. ID: " + id + ", Title: " + t_title);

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
        } else {
            Logger::getInstance().log(ERROR, "BookManagement", "Failed to add new Magazine to file. Check file permissions or data format.");
        }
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
    Logger::getInstance().log(INFO, "BookManagement", "Attempting to add a new Reference Book.");

    string t_title = ui->R_title->text().toStdString();
    string w_writer = ui->R_writer->text().toStdString();
    string c_category = ui->R_category->text().toStdString();
    string p_PDate = ui->R_pDate->date().toString("yyyy-MM-dd").toStdString();
    bool ok = false;
    int pa_pages = ui->R_pages->text().trimmed().toInt(&ok);
    bool s_situation = ui->R_situation->isChecked();

    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid = ok && (pa_pages > 0);

    if (!isTitleValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Reference Book failed: Invalid title input.");
        ui->R_title_error->setText("It must be (a-z)/(A-Z).");
        ui->R_title_error->show();
    } else {
        ui->R_title_error->hide();
    }

    if (!isWriterValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Reference Book failed: Invalid writer input.");
        ui->R_writer_error->setText("It must be (a-z)/(A-Z).");
        ui->R_writer_error->show();
    } else {
        ui->R_writer_error->hide();
    }

    if (!isCategoryValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Reference Book failed: Invalid category input.");
        ui->R_category_error->setText("It must be (a-z)/(A-Z).");
        ui->R_category_error->show();
    } else {
        ui->R_category_error->hide();
    }

    if (!isPDateValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Reference Book failed: Invalid date input.");
        ui->R_pDate_error->setText("Enter a past Date.");
        ui->R_pDate_error->show();
    } else {
        ui->R_pDate_error->hide();
    }

    if (!isPagesValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Add Reference Book failed: Invalid pages input.");
        ui->R_pages_error->setText("It must be an integer and > 0.");
        ui->R_pages_error->show();
    } else {
        ui->R_pages_error->hide();
    }

    if (isTitleValid && isWriterValid && isCategoryValid && isPDateValid && isPagesValid) {
        ReferenceBook newbook;
        bool success = newbook.addBook(t_title, w_writer, c_category, p_PDate, to_string(pa_pages), s_situation);
        string id = newbook.getBookID();

        if (success) {
            Logger::getInstance().log(INFO, "BookManagement", "Successfully added new Reference Book. ID: " + id + ", Title: " + t_title);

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
        } else {
            Logger::getInstance().log(ERROR, "BookManagement", "Failed to add new Reference Book to file. Check file permissions or data format.");
        }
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
    ui->title_error->hide();
    ui->writer_error->hide();
    ui->category_error->hide();
    ui->pDate_error->hide();
    ui->major_error->hide();
    ui->pages_error->hide();

    ui->M_title->clear();
    ui->M_writer->clear();
    ui->M_category->clear();
    ui->M_pages->clear();
    ui->M_issue->setValue(1);
    ui->M_title_error->hide();
    ui->M_writer_error->hide();
    ui->M_category_error->hide();
    ui->M_pDate_error->hide();
    ui->M_pages_error->hide();

    ui->R_title->clear();
    ui->R_writer->clear();
    ui->R_category->clear();
    ui->R_pages->clear();
    ui->R_title_error->hide();
    ui->R_writer_error->hide();
    ui->R_category_error->hide();
    ui->R_pDate_error->hide();
    ui->R_pages_error->hide();
}

void MainWindow::on_tabWidget_currentChanged(int index) {
    if(index == 0 || index == 1 || index == 2) {
        this->clean();
    }
}

// ==========================================================================
// page 9 -> 3
void MainWindow::on_search_bookID_clicked() {
    string I_ID = ui->bookID_search->text().toStdString();
    Logger::getInstance().log(INFO, "BookSearch", "User initiated a search for Book ID: '" + I_ID + "'");

    ui->S_table->setRowCount(0);
    ui->S_table_3->setRowCount(0);
    ui->S_table_4->setRowCount(0);

    Book myBook;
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
    string title_t = ui->title_search->text().toStdString();
    Logger::getInstance().log(INFO, "BookSearch", "User initiated a search for Book Title: '" + title_t + "'");

    ui->S_table_2->setRowCount(0);
    ui->S_table_5->setRowCount(0);
    ui->S_table_6->setRowCount(0);

    Book myBook;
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

void MainWindow::on_tabWidget_2_currentChanged(int index) {
    if(index == 0) {
        ui->S_table_2->setRowCount(0);
        ui->S_table_5->setRowCount(0);
        ui->S_table_6->setRowCount(0);
        ui->titleAsearch->clear();
        ui->writerAsearch->clear();
        ui->errorTitleAsearch->hide();
        ui->errorWriterAsearch->hide();
        ui->errorCategoryAsearch->hide();
        ui->categoryAsearch->clear();
        ui->title_search->clear();
        ui->table_Asearch->setRowCount(0);
    } else if(index == 1) {
        ui->S_table->setRowCount(0);
        ui->S_table_3->setRowCount(0);
        ui->S_table_4->setRowCount(0);
        ui->titleAsearch->clear();
        ui->writerAsearch->clear();
        ui->errorTitleAsearch->hide();
        ui->errorWriterAsearch->hide();
        ui->errorCategoryAsearch->hide();
        ui->categoryAsearch->clear();
        ui->bookID_search->clear();
        ui->table_Asearch->setRowCount(0);
    } else if(index == 2) {
        ui->S_table_2->setRowCount(0);
        ui->S_table_5->setRowCount(0);
        ui->S_table_6->setRowCount(0);
        ui->title_search->clear();
        ui->S_table->setRowCount(0);
        ui->S_table_3->setRowCount(0);
        ui->S_table_4->setRowCount(0);
        ui->bookID_search->clear();
    }
}

void MainWindow::on_BackAsearch_clicked() {
    ui->titleAsearch->clear();
    ui->writerAsearch->clear();
    ui->errorTitleAsearch->hide();
    ui->errorWriterAsearch->hide();
    ui->errorCategoryAsearch->hide();
    ui->categoryAsearch->clear();
    ui->table_Asearch->setRowCount(0);
    if(ui->tabWidget_2) {
        ui->tabWidget_2->setCurrentIndex(0);
    }
    if(ui->stackedWidgetnew) {
        ui->stackedWidgetnew->setCurrentIndex(0);
    }
}

void MainWindow::on_searchAsearch_clicked() {
    string title = ui->titleAsearch->text().toStdString();
    string writer = ui->writerAsearch->text().toStdString();
    string category = ui->categoryAsearch->text().toStdString();

    Logger::getInstance().log(INFO, "BookSearch", "Advanced search initiated. Criteria -> Title: '" + title + "', Writer: '" + writer + "', Category: '" + category + "'");

    bool allFieldsAreValid = true;
    if (!title.empty() && !Validation::isValidString(title)) {
        allFieldsAreValid = false;
        ui->errorTitleAsearch->show();
        Logger::getInstance().log(WARNING, "BookValidation", "Advanced search failed: Invalid title input.");
    } else {
        ui->errorTitleAsearch->hide();
    }

    if (!writer.empty() && !Validation::isValidString(writer)) {
        allFieldsAreValid = false;
        ui->errorWriterAsearch->show();
        Logger::getInstance().log(WARNING, "BookValidation", "Advanced search failed: Invalid writer input.");
    } else {
        ui->errorWriterAsearch->hide();
    }

    if (!category.empty() && !Validation::isValidString(category)) {
        allFieldsAreValid = false;
        ui->errorCategoryAsearch->show();
        Logger::getInstance().log(WARNING, "BookValidation", "Advanced search failed: Invalid category input.");
    } else {
        ui->errorCategoryAsearch->hide();
    }

    if (allFieldsAreValid) {
        Book::advancedSearch(ui->table_Asearch, title, writer, category);
    }
}

// ==========================================================================
// page 9 -> 4
void MainWindow::on_search_delete_clicked() {
    Book temp;
    int flag;
    ui->search_delete->setDisabled(true);
    ui->bookID_search_delete->setDisabled(true);
    string id = ui->bookID_search_delete->text().toStdString();

    Logger::getInstance().log(INFO, "BookDelete", "Librarian initiated a search for book ID '" + id + "' to delete.");

    flag = temp.deleteBookSearch(id, ui->C_BID, ui->C_title, ui->C_writer, ui->C_category, ui->C_pDate, ui->C_pages, ui->C_exist);

    ui->frame_17->hide();
    ui->S_table_7->setRowCount(0);
    ui->S_table_8->setRowCount(0);
    ui->S_table_9->setRowCount(0);
    ui->title_search_2->clear();
    count = 1;

    bool available = (cleanString(ui->C_exist->text().toStdString()) == "YES");

    ui->frame_66->hide();
    if (!available && !(ui->C_exist->text().toStdString().empty())) {
        Logger::getInstance().log(WARNING, "BookDelete", "Attempted to delete book '" + id + "', but it is currently unavailable.");
        ui->frame_66->show();
        ui->frame_15->setDisabled(true);
    }

    if (flag != 4) {
        Logger::getInstance().log(DEBUG, "BookDelete", "Book '" + id + "' found. Displaying delete confirmation frame.");
        ui->frame_15->show();
    } else {
        Logger::getInstance().log(WARNING, "BookDelete", "Search for book ID '" + id + "' found no results.");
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
    ui->frame_66->hide();
    count = 1;
}

void MainWindow::on_cancelDelete_clicked() {
    ui->frame_15->hide();
    ui->frame_13->hide();
    ui->frame_66->hide();
    ui->search_delete->setEnabled(true);
    ui->bookID_search_delete->setEnabled(true);
}

void MainWindow::on_confirm_delete_clicked() {
    Book temp;
    bool flag;
    string id = ui->bookID_search_delete->text().toStdString();
    string choice = ui->save_num->text().toStdString();

    Logger::getInstance().log(INFO, "BookDelete", "Librarian confirmed deletion for Book ID: '" + id + "'");

    flag = temp.deleteBook(id, choice, true);
    if(flag) {
        Logger::getInstance().log(INFO, "BookDelete", "Successfully deleted Book ID: '" + id + "'");
        ui->frame_15->hide();
        ui->frame_13->hide();
        ui->frame_16->show();
    } else {
        Logger::getInstance().log(ERROR, "BookDelete", "The deleteBook method returned false for Book ID: '" + id + "'");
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

void MainWindow::on_OK_3_clicked() {
    ui->frame_66->hide();
    ui->search_delete->setEnabled(true);
    ui->bookID_search_delete->setEnabled(true);
    ui->bookID_search_delete->clear();
    ui->frame_15->setEnabled(true);
    this->on_cancelDelete_clicked();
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
    string title_t = ui->title_search_2->text().toStdString();

    Logger::getInstance().log(INFO, "BookSearch", "User initiated a search for Book Title: '" + title_t + "'");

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
    string id = ui->bookID_search_Edit->text().toStdString();

    Logger::getInstance().log(INFO, "BookEdit", "Librarian initiated search for TextBook ID '" + id + "' to edit.");

    flag = temp.search_edit(id, ui->save_BID, ui->title_lineEdit, ui->writer_lineEdit,ui->category_lineEdit,
                            ui->major_lineEdit, ui->pDate_lineEdit, ui->pages_lineEdit,
                            ui->exist_lineEdit, ui->save_view, ui->save_borrow, ui->save_sum_1, ui->save_count_1);

    ui->frame_20->hide();
    ui->S_table_10->setRowCount(0);
    ui->title_search_3->clear();
    count_1 = 1;
    if(flag) {
        Logger::getInstance().log(DEBUG, "BookEdit", "TextBook " + id + " found. Displaying edit frame.");
        ui->frame_28->show();
        ui->frame_30->hide();
        ui->t_error->hide();
        ui->w_error->hide();
        ui->m_error->hide();
        ui->c_error->hide();
        ui->pD_error->hide();
        ui->p_error->hide();
    } else {
        Logger::getInstance().log(WARNING, "BookEdit", "TextBook " + id + " not found for editing.");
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
}

void MainWindow::on_OK_edit_clicked() {
    ui->frame_30->hide();
    ui->edit_faild->hide();
    ui->search_edit->setEnabled(true);
    ui->bookID_search_Edit->setEnabled(true);
}

void MainWindow::on_confirm_edit_clicked() {
    bool success = false;
    string i_id = ui->save_BID->text().toStdString();
    string t_title = ui->title_lineEdit->text().toStdString();
    string w_writer = ui->writer_lineEdit->text().toStdString();
    string c_category = ui->category_lineEdit->text().toStdString();
    string p_PDate = ui->pDate_lineEdit->text().toStdString();
    QString pa_pages_qs = ui->pages_lineEdit->text();
    string m_major = ui->major_lineEdit->text().toStdString();
    string v_view = ui->save_view->text().toStdString();
    bool s_situation = cleanString(ui->exist_lineEdit->text().toStdString()) == "YES" ? true : false;
    string b_borrow = ui->save_borrow->text().toStdString();
    string s_sum = ui->save_sum_1->text().toStdString();
    string c_count = ui->save_count_1->text().toStdString();
    string pa_pages = pa_pages_qs.toStdString();

    bool ok_pages = false;
    int pages_int = pa_pages_qs.trimmed().toInt(&ok_pages);


    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isMajorValid = Validation::isValidString(m_major);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid = ok_pages && (pages_int > 0);

    if(!isTitleValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid title.");
        ui->t_error->setText("It must be (a-z)/(A-Z).");
        ui->t_error->show();
    } else {
        ui->t_error->hide();
    }

    if(!isWriterValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid writer.");
        ui->w_error->setText("It must be (a-z)/(A-Z).");
        ui->w_error->show();
    } else {
        ui->w_error->hide();
    }

    if(!isMajorValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid major.");
        ui->m_error->setText("It must be (a-z)/(A-Z).");
        ui->m_error->show();
    } else {
        ui->m_error->hide();
    }

    if(!isCategoryValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid category.");
        ui->c_error->setText("It must be (a-z)/(A-Z).");
        ui->c_error->show();
    } else {
        ui->c_error->hide();
    }

    if(!isPDateValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid date.");
        ui->pD_error->setText("Enter a past Date.");
        ui->pD_error->show();
    } else {
        ui->pD_error->hide();
    }

    if(!isPagesValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid page count.");
        ui->p_error->setText("It must be an integer and > 0.");
        ui->p_error->show();
    } else {
        ui->p_error->hide();
    }

    if(isTitleValid && isWriterValid && isCategoryValid && isPDateValid && isPagesValid && isMajorValid) {
        TextBook book;
        success = book.editBook(i_id,t_title, w_writer, c_category, p_PDate, pa_pages, s_situation, m_major, v_view, b_borrow, s_sum, c_count);
    }

    if(success) {
        Logger::getInstance().log(INFO, "BookEdit", "Successfully saved changes for TextBook ID: " + i_id);
        ui->frame_19->show();
        ui->frame_28->hide();
        ui->title_lineEdit->clear();
        ui->writer_lineEdit->clear();
        ui->category_lineEdit->clear();
        ui->exist_lineEdit->clear();
        ui->pages_lineEdit->clear();
        ui->pDate_lineEdit->clear();
        ui->major_lineEdit->clear();
        ui->search_edit->setEnabled(true);
        ui->bookID_search_Edit->setEnabled(true);
    } else {
        Logger::getInstance().log(ERROR, "BookEdit", "editBook method returned false for ID: " + i_id + ". File write may have failed.");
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
    string title_t = ui->title_search_3->text().toStdString();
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
    string id = ui->bookID_search_Edit_5->text().toStdString();

     Logger::getInstance().log(INFO, "BookEdit", "Librarian initiated search for Magazine ID '" + id + "' to edit.");

    flag = temp.search_edit(id, ui->save_BID_5, ui->title_lineEdit_5, ui->writer_lineEdit_5, ui->category_lineEdit_5, ui->pDate_lineEdit_5,
                            ui->pages_lineEdit_5, ui->issue_lineEdit, ui->exist_lineEdit_5, ui->save_view_5, ui->save_borrow_5, ui->save_sum_2, ui->save_count_2);

    ui->frame_24->hide();
    ui->S_table_14->setRowCount(0);
    ui->title_search_4->clear();
    count_1 = 1;
    if(flag) {
        Logger::getInstance().log(DEBUG, "BookEdit", "Magazine " + id + " found. Displaying edit frame.");
        ui->frame_37->show();
        ui->frame_38->hide();
        ui->t_error_5->hide();
        ui->w_error_5->hide();
        ui->c_error_5->hide();
        ui->pD_error_5->hide();
        ui->p_error_5->hide();
        ui->i_error->hide();
    } else {
        Logger::getInstance().log(WARNING, "BookEdit", "Magazine " + id + " not found for editing.");
        ui->edit_notFound_5->show();
        ui->edit_notFound_5->setText("Book Not Found!, Try Searching it First.");
        ui->frame_38->show();
    }
}

void MainWindow::on_search_title_4_clicked() {
    ui->S_table_14->setRowCount(0);
    Magazine myBook;
    string title_t = ui->title_search_4->text().toStdString();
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
    bool success = false;
    string i_id = ui->save_BID_5->text().toStdString();
    string t_title = ui->title_lineEdit_5->text().toStdString();
    string w_writer = ui->writer_lineEdit_5->text().toStdString();
    string c_category = ui->category_lineEdit_5->text().toStdString();
    string p_PDate = ui->pDate_lineEdit_5->text().toStdString();
    QString pa_pages_qs = ui->pages_lineEdit_5->text();
    string i_issue = ui->issue_lineEdit->text().toStdString();
    bool s_situation = cleanString(ui->exist_lineEdit_5->text().toStdString()) == "YES" ? true : false;
    string v_view = ui->save_view_5->text().toStdString();
    string b_borrow = ui->save_borrow_5->text().toStdString();
    string s_sum = ui->save_sum_2->text().toStdString();
    string c_count = ui->save_count_2->text().toStdString();
    string pa_pages = pa_pages_qs.toStdString();

    bool ok_pages = false;
    int pages_int = pa_pages_qs.trimmed().toInt(&ok_pages);

    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid = ok_pages && (pages_int > 0);
    bool isIssueValid = Validation::isValidIssue(i_issue);

    if(!isTitleValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid title.");
        ui->t_error_5->setText("It must be (a-z)/(A-Z).");
        ui->t_error_5->show();
    } else {
        ui->t_error_5->hide();
    }

    if(!isWriterValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid writer.");
        ui->w_error_5->setText("It must be (a-z)/(A-Z).");
        ui->w_error_5->show();
    } else {
        ui->w_error_5->hide();
    }

    if(!isCategoryValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid category.");
        ui->c_error_5->setText("It must be (a-z)/(A-Z).");
        ui->c_error_5->show();
    } else {
        ui->c_error_5->hide();
    }

    if(!isPDateValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid publication date.");
        ui->pD_error_5->setText("Enter a past Date.");
        ui->pD_error_5->show();
    } else {
        ui->pD_error_5->hide();
    }

    if(!isPagesValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid pages.");
        ui->p_error_5->setText("It must be an integer and > 0.");
        ui->p_error_5->show();
    } else {
        ui->p_error_5->hide();
    }

    if(!isIssueValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid issue.");
        ui->i_error->setText("It must be Between 1-10.");
        ui->i_error->show();
    } else {
        ui->i_error->hide();
    }

    if(isTitleValid && isWriterValid && isCategoryValid && isPDateValid && isPagesValid && isIssueValid) {
        Magazine book;
        success = book.editBook(i_id,t_title, w_writer, c_category, p_PDate, pa_pages, s_situation, i_issue, v_view, b_borrow, s_sum, c_count);
    }

    if(success) {
        Logger::getInstance().log(INFO, "BookEdit", "Successfully saved changes for Magazine ID: " + i_id);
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
        Logger::getInstance().log(ERROR, "BookEdit", "editBook method returned false for ID: " + i_id + ". File write may have failed.");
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
    string id = ui->bookID_search_Edit_6->text().toStdString();

    Logger::getInstance().log(INFO, "BookEdit", "Librarian initiated search for Reference Book ID '" + id + "' to edit.");

    flag = temp.search_edit(id, ui->save_BID_6, ui->title_lineEdit_6, ui->writer_lineEdit_6, ui->category_lineEdit_6, ui->pDate_lineEdit_6,
                            ui->pages_lineEdit_6, ui->exist_lineEdit_6, ui->save_view_6, ui->save_borrow_6, ui->save_sum, ui->save_count);

    ui->frame_26->hide();
    ui->S_table_15->setRowCount(0);
    ui->title_search_5->clear();
    count_2 = 1;
    if(flag) {
        Logger::getInstance().log(DEBUG, "BookEdit", "Reference Book " + id + " found. Displaying edit frame.");
        ui->frame_42->show();
        ui->frame_44->hide();
        ui->t_error_6->hide();
        ui->w_error_6->hide();
        ui->c_error_6->hide();
        ui->pD_error_6->hide();
        ui->p_error_6->hide();
    } else {
        Logger::getInstance().log(WARNING, "BookEdit", "Reference Book " + id + " not found for editing.");
        ui->edit_notFound_6->show();
        ui->edit_notFound_6->setText("Book Not Found!, Try Searching it First.");
        ui->frame_44->show();
    }
}

void MainWindow::on_search_title_5_clicked() {
    ui->S_table_15->setRowCount(0);
    ReferenceBook myBook;
    string title_t = ui->title_search_5->text().toStdString();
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
    bool success = false;
    string i_id = ui->save_BID_6->text().toStdString();
    string t_title = ui->title_lineEdit_6->text().toStdString();
    string w_writer = ui->writer_lineEdit_6->text().toStdString();
    string c_category = ui->category_lineEdit_6->text().toStdString();
    string p_PDate = ui->pDate_lineEdit_6->text().toStdString();
    QString pa_pages_qs = ui->pages_lineEdit_6->text();
    bool s_situation = (ui->exist_lineEdit_6->text().toStdString()) == "YES" ? true : false;
    string v_view = ui->save_view_6->text().toStdString();
    string b_borrow = ui->save_borrow_6->text().toStdString();
    string s_sum = ui->save_sum->text().toStdString();
    string c_count = ui->save_count->text().toStdString();
    string pa_pages = pa_pages_qs.toStdString();

    bool ok_pages = false;
    int pages_int = pa_pages_qs.trimmed().toInt(&ok_pages);

    bool isTitleValid = Validation::isValidString(t_title);
    bool isWriterValid = Validation::isValidString(w_writer);
    bool isCategoryValid = Validation::isValidString(c_category);
    bool isPDateValid = Validation::isValidDate(p_PDate);
    bool isPagesValid = ok_pages && (pages_int > 0);

    if(!isTitleValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid title.");
        ui->t_error_6->setText("It must be (a-z)/(A-Z).");
        ui->t_error_6->show();
    } else {
        ui->t_error_6->hide();
    }

    if(!isWriterValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid writer.");
        ui->w_error_6->setText("It must be (a-z)/(A-Z).");
        ui->w_error_6->show();
    } else {
        ui->w_error_6->hide();
    }

    if(!isCategoryValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid category.");
        ui->c_error_6->setText("It must be (a-z)/(A-Z).");
        ui->c_error_6->show();
    } else {
        ui->c_error_6->hide();
    }

    if(!isPDateValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid date.");
        ui->pD_error_6->setText("Enter a past Date.");
        ui->pD_error_6->show();
    } else {
        ui->pD_error_6->hide();
    }

    if(!isPagesValid) {
        Logger::getInstance().log(WARNING, "BookValidation", "Edit failed for " + i_id + ": Invalid pages.");
        ui->p_error_6->setText("It must be an integer and > 0.");
        ui->p_error_6->show();
    } else {
        ui->p_error_6->hide();
    }

    if(isTitleValid && isWriterValid && isCategoryValid && isPDateValid && isPagesValid) {
        ReferenceBook book;
        success = book.editBook(i_id,t_title, w_writer, c_category, p_PDate, pa_pages, s_situation, v_view, b_borrow, s_sum, c_count);
    }

    if(success) {
        Logger::getInstance().log(INFO, "BookEdit", "Successfully saved changes for ReferenceBook ID: " + i_id);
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
         Logger::getInstance().log(ERROR, "BookEdit", "editBook method returned false for ID: " + i_id + ". File write may have failed.");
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

// ==========================================================================
// page 9 -> 6
void MainWindow::on_Back_allBook_clicked() {
    ui->allBook->setRowCount(0);
    if(isFromRegularUser) {
        if(ui->stackedWidgetnew) {
            ui->stackedWidgetnew->setCurrentIndex(0);
        }
        if(ui->stackedWidget) {
            ui->stackedWidget->setCurrentIndex(7);
        }
    } else {
        if(ui->stackedWidgetnew) {
            ui->stackedWidgetnew->setCurrentIndex(0);
        }
    }
}

void MainWindow::on_filterAllBook_clicked() {
    Logger::getInstance().log(INFO, "BookFilter", "All Books filter applied.");

    bool pDate = ui->AcheckBox_3->isChecked();
    bool title = ui->AcheckBox_1->isChecked();
    bool writer = ui->AcheckBox_2->isChecked();

    if (writer) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Sorting all books by: Writer");
        Book::listAllBooks(ui->allBook, BY_WRITER);
    } else if (title) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Sorting all books by: Title");
        Book::listAllBooks(ui->allBook, BY_TITLE);
    } else if (pDate) {
        Logger::getInstance().log(DEBUG, "BookFilter", "Sorting all books by: Publication Date");
        Book::listAllBooks(ui->allBook, BY_PDATE);
    } else {
        Logger::getInstance().log(DEBUG, "BookFilter", "No specific sort selected. Displaying default list.");
        Book::listAllBooks(ui->allBook, NONE);
    }
}

/* -------------------------------------------------------------------------------------------------------*/
