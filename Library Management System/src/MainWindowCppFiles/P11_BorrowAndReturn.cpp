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

string doubleFormat(const string& number_string);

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
