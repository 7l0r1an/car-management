#include <QApplication>
#include "MainWindow.h"
#include "FileRepository.h"
#include "tests.h"

int main(int argc, char* argv[]) {

    runAllTests();

    QApplication app(argc, argv);


    app.setStyle("Fusion");
    app.setStyleSheet(R"(
        QMainWindow, QDialog {
            background-color: #f5f6fa;
        }
        QGroupBox {
            font-weight: bold;
            border: 1px solid #bdc3c7;
            border-radius: 6px;
            margin-top: 8px;
            padding-top: 6px;
            background-color: white;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 8px;
            padding: 0 4px;
            color: #2c3e50;
        }
        QLineEdit {
            border: 1px solid #bdc3c7;
            border-radius: 4px;
            padding: 4px;
            background-color: white;
        }
        QLineEdit:focus {
            border: 1px solid #3498db;
        }
        QListWidget {
            border: 1px solid #bdc3c7;
            border-radius: 4px;
            background-color: white;
        }
        QListWidget::item:selected {
            background-color: #3498db;
            color: white;
        }
        QTableWidget {
            border: 1px solid #bdc3c7;
            border-radius: 4px;
            background-color: white;
            gridline-color: #ecf0f1;
        }
        QTableWidget::item:selected {
            background-color: #3498db;
            color: white;
        }
        QHeaderView::section {
            background-color: #2c3e50;
            color: white;
            padding: 6px;
            border: none;
        }
        QComboBox {
            border: 1px solid #bdc3c7;
            border-radius: 4px;
            padding: 4px;
            background-color: white;
        }
        QStatusBar {
            color: #7f8c8d;
            background-color: #ecf0f1;
        }
    QMessageBox { background-color: white; }
    QMessageBox QLabel { color: #2c3e50; }
    QMessageBox QPushButton { color: #2c3e50; background-color: #ecf0f1; border: 1px solid #bdc3c7; border-radius: 4px; padding: 4px 12px; min-width: 60px; }
    QMessageBox QPushButton:hover { background-color: #bdc3c7; }
    )");

    FileRepository repo("masini.csv");
    Service srv{ repo };

    if (repo.size() == 0) {
        srv.adaugaMasina("CJ01ABC", "Toyota",     "Corolla", "Sedan");
        srv.adaugaMasina("BV02XYZ", "BMW",        "X5",      "SUV");
        srv.adaugaMasina("IS03DEF", "Dacia",      "Logan",   "Berlina");
        srv.adaugaMasina("TM04GHI", "Volkswagen", "Golf",    "Hatchback");
        srv.adaugaMasina("CT05JKL", "Ford",       "Mustang", "Coupe");
    }

    MainWindow w{ srv };
    w.show();

    return app.exec();
}