#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "include/Book_Management_Class.hpp"
#include "include/User_Managment_Class.hpp"
#include "include/Enums_Class.hpp"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    static int count;
    static int count_1;
    static int count_2;
    static int count_3;
    static int count_4;
    static int count_5;
    static int count_6;
    static int count_7;
    static int count_8;
    static bool isFromRegularUser;
    static bool isLightTheme;
    BookStatus rate;

private slots:

    void on_regularusersButton_clicked();

    void on_librariansButton_clicked();

    void on_loginRegular_clicked();

    void on_backRegular_clicked();

    void on_loginLibrarian_clicked();

    void on_backLibrarian_clicked();

    void on_back_regular_login_clicked();

    void on_back_librarian_login_clicked();

    void on_login_librarian_login_clicked();

    void on_login_regular_login_clicked();

    void on_Sback_regular_clicked();

    void on_signUpRegular_clicked();

    void on_Sback_librarian_clicked();

    void on_signUpLibrarian_clicked();

    void on_signUp_regular_clicked();

    void on_MainMenu_regular_clicked();

    void on_MainMenu_librarian_clicked();

    void on_signUp_librarian_clicked();

    void on_L_logout_clicked();

    void on_R_logout_clicked();

    void on_Add_New_Book_clicked();

    void on_L_add_book_clicked();

    void on_TB_cancel_clicked();

    void on_TB_back_clicked();

    void on_TB_addBook_clicked();

    void on_MainMenu_textBook_clicked();

    void on_search_bookID_clicked();

    void on_MainMenu_textBook_2_clicked();

    void on_search_button_clicked();

    void on_search_title_clicked();

    void on_MainMenu_textBook_3_clicked();

    void on_M_back_clicked();

    void on_M_cancel_clicked();

    void on_M_addBook_clicked();

    void on_MainMenu_textBook_4_clicked();

    void on_R_cancel_clicked();

    void on_R_back_clicked();

    void on_R_addBook_clicked();

    void on_MainMenu_textBook_5_clicked();

    void on_search_delete_clicked();

    void on_MainMenu_Delete_clicked();

    void on_cancelDelete_clicked();

    void on_remove_existing_book_clicked();

    void on_confirm_delete_clicked();

    void on_Back_Delete_clicked();

    void on_OK_1_clicked();

    void on_OK_2_clicked();

    void on_Back_Search_ID_clicked();

    void on_Back_Search_Title_clicked();

    void on_Back_P9_clicked();

    void on_search_title_2_clicked();

    void on_search_Title_Delete_clicked();

    void on_search_edit_clicked();

    void on_Back_Edit_clicked();

    void on_cancelEdit_clicked();

    void on_OK_edit_clicked();

    void on_Edit_book_clicked();

    void on_confirm_edit_clicked();

    void on_OK_edit_1_clicked();

    void on_MainMenu_Edit_clicked();

    void on_search_Title_Edit_clicked();

    void on_search_title_3_clicked();

    void on_tabWidget_3_currentChanged(int index);

    void on_Back_Edit_3_clicked();

    void on_search_Title_Edit_3_clicked();

    void on_MainMenu_Edit_3_clicked();

    void on_search_edit_5_clicked();

    void on_search_title_4_clicked();

    void on_cancelEdit_5_clicked();

    void on_confirm_edit_5_clicked();

    void on_OK_edit_9_clicked();

    void on_OK_edit_8_clicked();

    void on_MainMenu_Edit_4_clicked();

    void on_Back_Edit_4_clicked();

    void on_search_title_5_clicked();

    void on_OK_edit_10_clicked();

    void on_OK_edit_11_clicked();

    void on_cancelEdit_6_clicked();

    void on_confirm_edit_6_clicked();

    void on_search_Title_Edit_4_clicked();

    void on_search_edit_6_clicked();

    void clean();

    void saveIDs();

    void loadIDs();

    void on_L_User_managment_clicked();

    void on_Back_P10_clicked();

    void on_search_user_clicked();

    void on_Back_Search_UID_1_clicked();

    void on_Back_Search_UID_clicked();

    void on_MainMenu_UID_clicked();

    void on_MainMenu_UID_1_clicked();

    void on_search_userID_clicked();

    void on_search_title_UID_clicked();

    void on_tabWidget_4_currentChanged(int index);

    void on_search_delete_user_clicked();

    void on_UID_OK_2_clicked();

    void on_UID_cancelDelete_clicked();

    void on_UID_Back_Delete_clicked();

    void on_UID_MainMenu_Delete_clicked();

    void on_remove_user_clicked();

    void on_search_Name_Delete_clicked();

    void on_search_name_clicked();

    void on_UID_confirm_delete_clicked();

    void on_UID_OK_clicked();

    void on_alluser_list_back_clicked();

    void on_UID_Back_edit_clicked();

    void on_UID_MainMenu_edit_clicked();

    void on_search_Name_edit_clicked();

    void on_UID_cancelEdit_clicked();

    void on_UID_OK_4_clicked();

    void on_UID_OK_3_clicked();

    void on_search_name_2_clicked();

    void on_search_edit_user_clicked();

    void on_UID_confirm_edit_clicked();

    void on_Edit_user_clicked();

    void on_tabWidget_2_currentChanged(int index);

    void on_Bsearch_clicked();

    void on_Bback_clicked();

    void on_R_borrow_clicked();

    void on_Bsubmit_clicked();

    void on_Back_button_clicked();

    void on_Borrow_button_clicked();

    void on_Bnext_clicked();

    void on_Bcancel_clicked();

    void on_MainMenu_1_clicked();

    void on_MainMenu_3_clicked();

    void on_MainMenu_2_clicked();

    void on_MainMenu_4_clicked();

    void on_BreserveBook_clicked();

    void on_MainMenu_6_clicked();

    void on_themeToggle_clicked();

    void loadStyleSheet(const QString &sheetName);

    void on_MainMenu_7_clicked();

    void on_bookShelf_clicked();

    void on_BackBookShelf_clicked();

    void on_BBookShelf_clicked();

    void on_BBookShelf_2_clicked();

    void on_Reserve_button_clicked();

    void on_Return_button_clicked();

    void on_Rback_clicked();

    void on_Rcancel_clicked();

    void on_Rsubmit_clicked();

    void on_MainMenu_R1_clicked();

    void on_MainMenu_R3_clicked();

    void on_MainMenu_R2_clicked();

    void on_rate_submit_clicked();

    void on_star1_clicked();

    void on_star2_clicked();

    void on_star3_clicked();

    void on_star4_clicked();

    void on_star5_clicked();

    void on_Rnext_clicked();

    void updateStarIcons(int rating);

    void on_BBookShelf_5_clicked();

    void on_BackPBook_clicked();

    void on_R_popular_books_clicked();

    void on_filter_clicked();

    void on_R_loan_history_clicked();

    void on_menu_clicked();

    void on_MainMenu_5_clicked();

    void on_search_fine_clicked();

    void on_back_fine_clicked();

    void on_L_fines_managment_clicked();

    void on_select_fine_clicked();

    void on_search_fine_1_clicked();

    void on_ok_fine_clicked();

    void on_cancel_fine_clicked();

    void on_Edit_fine_clicked();

    void on_listAll_fine_clicked();

    void on_ADD_clicked();

    void on_mainMenu_balance_clicked();

    void on_cancel_balance_clicked();

    void on_add_balance_clicked();

    void on_ok_balance_clicked();

    void on_returnpage_clicked();

    void on_PAY_clicked();

    void on_P8_ok_clicked();

    void on_P8_cancel_clicked();

    void on_P8_addBalance_clicked();

    void on_payFine_clicked();

    void on_L_log_clicked();

    void on_BackLogs_clicked();

    void on_comboBox_currentIndexChanged(int index);

    void updateLogFilterComboBox(UserLevel currentUserLevel);

    void on_L_reports_clicked();

    void on_reportsBack_clicked();

    void on_BackPopularBook_clicked();

    void on_filterPopularBook_clicked();

    void on_popular_Books_clicked();

    void on_userFInes_clicked();

    void on_analysis_clicked();

    void on_statistical_reportsBack_clicked();

    void on_Back_allBook_clicked();

    void on_listAllBooks_clicked();

    void on_filterAllBook_clicked();

    void on_BackAsearch_clicked();

    void on_searchAsearch_clicked();

    void on_OK_3_clicked();

    void on_deleteAccount_clicked();

    void on_DCancel_clicked();

    void on_DConfirm_clicked();

    void on_DOK_clicked();

    void on_cancelReservation_clicked();

    void on_closeReserve_clicked();

    void on_CancelReserve_clicked();

    void on_AsearchButton_clicked();

    void on_BackAsearch_2_clicked();

    void on_searchAsearch_2_clicked();

    void on_LBookShelf_clicked();

    void on_MainMenu_8_clicked();

    void on_menu_2_clicked();

    void on_deleteAccount_2_clicked();

    void on_DCancel_2_clicked();

    void on_DConfirm_2_clicked();

    void on_DOK_2_clicked();

    void on_generalSettings_clicked();

    void on_settings_clicked();

    void on_cancelGeneral_clicked();

    void on_applySettings_clicked();

    void on_saveChanges_clicked();

    void on_mainMenuSettings_clicked();

    void on_LuserSettings_clicked();

    void on_cancelGeneral_2_clicked();

    void on_applySettings_2_clicked();

    void on_saveChanges_2_clicked();

    void on_OK_clicked();

    void on_OK_5_clicked();

    void setButtonCursors();

    void on_themeToggle_2_clicked();

    void on_themeToggle_3_clicked();

    void on_tabWidget_currentChanged(int index);

    void on_UID_OK_5_clicked();

    void on_UID_OK_6_clicked();

    void resetAllViews();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void initializeSettings();

    Ui::MainWindow *ui;
    QPoint m_dragPosition;
    bool m_isDragging = false;

    int m_librarianLoginAttempts;
    int m_regularLoginAttempts;
    int original_frame_height = 91;

    string saveName;
    string saveLastName;
    string saveUserName;
    string savePassword;
    UserLevel saveRole = ACCOUNTANT;

    int m_originalLoanDays;
    double m_originalFineTextBook;
    double m_originalFineMagazine;
    int m_originalExpiryHours;
    int m_originalMaxBorrows;
    int m_originalMaxQueue;
    QString m_originalSignUpKey;
    QString m_originalBalanceKey;

    QIcon gold_star;
    QIcon black_star;
    QIcon white_star;
};
#endif // MAINWINDOW_H
