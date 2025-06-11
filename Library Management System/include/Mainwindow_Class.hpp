#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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

private:
    Ui::MainWindow *ui;
    int m_librarianLoginAttempts;
    int m_regularLoginAttempts;
};
#endif // MAINWINDOW_H
