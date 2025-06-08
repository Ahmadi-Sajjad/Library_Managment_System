#include "mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QFile>
#include <QTextStream>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // --- Load Stylesheet ---
    QFile styleFile(":/styles/theme.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&styleFile);
        QString styleSheetContent = stream.readAll();
        a.setStyleSheet(styleSheetContent);
        styleFile.close();
        qDebug() << "Stylesheet loaded successfully.";
    } else {
        qWarning() << "Could not load stylesheet from resources:" << styleFile.fileName() << "Error:" << styleFile.errorString();
    }

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "LibraryManagmentSystem_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;
    w.show();
    return a.exec();
}
