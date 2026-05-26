#pragma once
#include <QDialog>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QFileDialog>
#include "Service.h"

class ListaLucruWindow : public QDialog {
    Q_OBJECT

private:
    Service& srv;

    QTableWidget* tabelLista;
    QLineEdit* editNr;
    QSpinBox* spinGenerare;
    QLabel* lblStatus;

    QPushButton* btnAdauga;
    QPushButton* btnGenereaza;
    QPushButton* btnGoleste;
    QPushButton* btnExportCSV;
    QPushButton* btnClose;

    void setupUI();
    void refreshTabel();

private slots:
    void onAdauga();
    void onGenereaza();
    void onGoleste();
    void onExportCSV();

public:
    explicit ListaLucruWindow(Service& srv, QWidget* parent = nullptr);
};