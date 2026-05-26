#pragma once
#include <QDialog>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QTableWidget>
#include <QHeaderView>
#include "Service.h"

class FiltrareSortareWindow : public QDialog {
    Q_OBJECT

private:
    Service& srv;

    // Filtrare
    QComboBox* comboCriteriu;
    QLineEdit* editValoare;
    QPushButton* btnFiltrare;

    // Sortare
    QComboBox* comboSortare;
    QPushButton* btnSortare;

    // Raport
    QPushButton* btnRaport;

    // Tabel rezultate
    QTableWidget* tabelRezultate;
    QLabel* lblStatus;

    void setupUI();
    void afiseazaInTabel(const std::vector<Masina>& masini);
    void afiseazaInTabelDV(const DynamicVector<Masina>& masini);

private slots:
    void onFiltrare();
    void onSortare();
    void onRaport();

public:
    explicit FiltrareSortareWindow(Service& srv, QWidget* parent = nullptr);
};