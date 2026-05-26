#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QStatusBar>
#include "Service.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    Service& srv;

    QTableWidget* tabelMasini;

    QLineEdit* editNr;
    QLineEdit* editProducator;
    QLineEdit* editModel;
    QLineEdit* editTip;

    QPushButton* btnAdauga;
    QPushButton* btnSterge;
    QPushButton* btnModifica;
    QPushButton* btnUndo;
    QPushButton* btnCauta;
    QPushButton* btnClear;
    QPushButton* btnFiltrareSortare;
    QPushButton* btnListaLucru;

    void setupUI();
    void refreshLista();
    void populateFields(const QString& nr);

private slots:
    void onAdauga();
    void onSterge();
    void onModifica();
    void onUndo();
    void onCauta();
    void onClear();
    void onItemSelected();
    void onFiltrareSortare();
    void onListaLucru();

public:
    explicit MainWindow(Service& srv, QWidget* parent = nullptr);
};