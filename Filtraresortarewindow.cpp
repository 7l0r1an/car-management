#include "FiltrareSortareWindow.h"
#include <QHeaderView>
#include <QFont>
#include <sstream>

FiltrareSortareWindow::FiltrareSortareWindow(Service& srv, QWidget* parent)
    : QDialog(parent), srv{ srv }
{
    setWindowTitle("Filtrare, Sortare si Raport");
    setMinimumSize(680, 500);
    setupUI();
}

void FiltrareSortareWindow::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(12, 12, 12, 12);

    // ===== FILTRARE =====
    QGroupBox* grpFiltrare = new QGroupBox("Filtrare");
    QHBoxLayout* filtLayout = new QHBoxLayout(grpFiltrare);

    QString labelStyle = "QLabel { color: #2c3e50; }";
    QString comboStyle = "QComboBox { color: #2c3e50; background-color: white; border: 1px solid #bdc3c7; border-radius: 4px; padding: 4px; }"
                         "QComboBox::drop-down { border: none; }"
                         "QComboBox QAbstractItemView { color: #2c3e50; background-color: white; selection-background-color: #3498db; selection-color: white; }";
    QString lineEditStyle = "QLineEdit { color: #2c3e50; background-color: white; border: 1px solid #bdc3c7; border-radius: 4px; padding: 4px; }";

    QLabel* lblCriteriu = new QLabel("Criteriu:");
    lblCriteriu->setStyleSheet(labelStyle);
    filtLayout->addWidget(lblCriteriu);

    comboCriteriu = new QComboBox();
    comboCriteriu->addItem("Producator");
    comboCriteriu->addItem("Tip");
    comboCriteriu->setFixedWidth(120);
    comboCriteriu->setStyleSheet(comboStyle);
    filtLayout->addWidget(comboCriteriu);

    QLabel* lblValoare = new QLabel("Valoare:");
    lblValoare->setStyleSheet(labelStyle);
    filtLayout->addWidget(lblValoare);

    editValoare = new QLineEdit();
    editValoare->setPlaceholderText("ex: Toyota / Sedan");
    editValoare->setFixedWidth(150);
    editValoare->setStyleSheet(lineEditStyle);
    filtLayout->addWidget(editValoare);

    btnFiltrare = new QPushButton("Filtreaza");
    btnFiltrare->setFixedWidth(100);
    btnFiltrare->setFixedHeight(28);
    btnFiltrare->setStyleSheet("QPushButton { background-color: #2980b9; color: white; border-radius: 4px; }"
                               "QPushButton:hover { background-color: #3498db; }");
    filtLayout->addWidget(btnFiltrare);
    filtLayout->addStretch();

    mainLayout->addWidget(grpFiltrare);

    // ===== SORTARE =====
    QGroupBox* grpSortare = new QGroupBox("Sortare");
    QHBoxLayout* sortLayout = new QHBoxLayout(grpSortare);

    QLabel* lblSortare = new QLabel("Sorteaza dupa:");
    lblSortare->setStyleSheet(labelStyle);
    sortLayout->addWidget(lblSortare);
    comboSortare = new QComboBox();
    comboSortare->addItem("Nr. inmatriculare");
    comboSortare->addItem("Tip");
    comboSortare->addItem("Producator + Model");
    comboSortare->setFixedWidth(180);
    comboSortare->setStyleSheet(comboStyle);
    sortLayout->addWidget(comboSortare);

    btnSortare = new QPushButton("Sorteaza");
    btnSortare->setFixedWidth(100);
    btnSortare->setFixedHeight(28);
    btnSortare->setStyleSheet("QPushButton { background-color: #27ae60; color: white; border-radius: 4px; }"
                              "QPushButton:hover { background-color: #2ecc71; }");
    sortLayout->addWidget(btnSortare);
    sortLayout->addStretch();

    mainLayout->addWidget(grpSortare);

    // ===== RAPORT =====
    QGroupBox* grpRaport = new QGroupBox("Raport");
    QHBoxLayout* raportLayout = new QHBoxLayout(grpRaport);

    btnRaport = new QPushButton("Genereaza raport dupa producator");
    btnRaport->setFixedHeight(28);
    btnRaport->setStyleSheet("QPushButton { background-color: #8e44ad; color: white; border-radius: 4px; }"
                             "QPushButton:hover { background-color: #9b59b6; }");
    raportLayout->addWidget(btnRaport);
    raportLayout->addStretch();

    mainLayout->addWidget(grpRaport);

    // ===== TABEL REZULTATE =====
    QGroupBox* grpRezultate = new QGroupBox("Rezultate");
    QVBoxLayout* rezLayout = new QVBoxLayout(grpRezultate);

    tabelRezultate = new QTableWidget(0, 4);
    tabelRezultate->setHorizontalHeaderLabels({"Nr. Inmatriculare", "Producator", "Model", "Tip"});
    tabelRezultate->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelRezultate->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelRezultate->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabelRezultate->setAlternatingRowColors(true);
    tabelRezultate->verticalHeader()->setVisible(false);
    tabelRezultate->setStyleSheet(
        "QTableWidget { color: #2c3e50; background-color: white; gridline-color: #ecf0f1; }"
        "QTableWidget::item:selected { background-color: #3498db; color: white; }"
        "QTableWidget::item:alternate { background-color: #f5f6fa; }"
    );
    rezLayout->addWidget(tabelRezultate);

    lblStatus = new QLabel("Selecteaza o operatie.");
    lblStatus->setStyleSheet("color: #2c3e50; font-style: italic;");
    rezLayout->addWidget(lblStatus);

    mainLayout->addWidget(grpRezultate, 1);

    // Buton inchidere
    QPushButton* btnClose = new QPushButton("Inchide");
    btnClose->setFixedHeight(32);
    btnClose->setStyleSheet("QPushButton { background-color: #7f8c8d; color: white; border-radius: 4px; }"
                            "QPushButton:hover { background-color: #95a5a6; }");
    connect(btnClose, &QPushButton::clicked, this, &QDialog::accept);
    mainLayout->addWidget(btnClose);

    // Conectare semnale
    connect(btnFiltrare, &QPushButton::clicked, this, &FiltrareSortareWindow::onFiltrare);
    connect(btnSortare,  &QPushButton::clicked, this, &FiltrareSortareWindow::onSortare);
    connect(btnRaport,   &QPushButton::clicked, this, &FiltrareSortareWindow::onRaport);

    // Afiseaza toate la start
    afiseazaInTabelDV(srv.getAll());
    lblStatus->setText(QString("Afisare initiala: %1 masini.").arg(srv.getAll().getSize()));
}

void FiltrareSortareWindow::afiseazaInTabel(const std::vector<Masina>& masini) {
    tabelRezultate->setRowCount(0);
    for (const auto& m : masini) {
        int row = tabelRezultate->rowCount();
        tabelRezultate->insertRow(row);
        tabelRezultate->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(m.getNrInmatriculare())));
        tabelRezultate->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(m.getProducator())));
        tabelRezultate->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(m.getModel())));
        tabelRezultate->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(m.getTip())));
    }
}

void FiltrareSortareWindow::afiseazaInTabelDV(const DynamicVector<Masina>& masini) {
    tabelRezultate->setRowCount(0);
    for (int i = 0; i < masini.getSize(); i++) {
        const Masina& m = masini[i];
        int row = tabelRezultate->rowCount();
        tabelRezultate->insertRow(row);
        tabelRezultate->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(m.getNrInmatriculare())));
        tabelRezultate->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(m.getProducator())));
        tabelRezultate->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(m.getModel())));
        tabelRezultate->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(m.getTip())));
    }
}

void FiltrareSortareWindow::onFiltrare() {
    QString valoare = editValoare->text().trimmed();
    if (valoare.isEmpty()) {
        lblStatus->setText("Introdu o valoare pentru filtrare!");
        return;
    }
    std::vector<Masina> rez;
    if (comboCriteriu->currentIndex() == 0)
        rez = srv.filtreazaDupaProducator(valoare.toStdString());
    else
        rez = srv.filtreazaDupaTip(valoare.toStdString());

    afiseazaInTabel(rez);
    lblStatus->setText(QString("Filtrare dupa %1 = \"%2\": %3 rezultate.")
        .arg(comboCriteriu->currentText())
        .arg(valoare)
        .arg(rez.size()));
}

void FiltrareSortareWindow::onSortare() {
    std::vector<Masina> rez;
    int idx = comboSortare->currentIndex();
    if (idx == 0)      rez = srv.sorteazaDupaNr();
    else if (idx == 1) rez = srv.sorteazaDupaTip();
    else               rez = srv.sorteazaDupaProducatorModel();

    afiseazaInTabel(rez);
    lblStatus->setText(QString("Sortare dupa: %1. %2 masini.")
        .arg(comboSortare->currentText())
        .arg(rez.size()));
}

void FiltrareSortareWindow::onRaport() {
    auto raport = srv.raportDupaProducator();

    // Schimba tabelul la 2 coloane pentru raport
    tabelRezultate->setColumnCount(2);
    tabelRezultate->setHorizontalHeaderLabels({"Producator", "Numar masini"});
    tabelRezultate->setRowCount(0);

    for (const auto& [prod, cnt] : raport) {
        int row = tabelRezultate->rowCount();
        tabelRezultate->insertRow(row);
        tabelRezultate->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(prod)));
        tabelRezultate->setItem(row, 1, new QTableWidgetItem(QString::number(cnt)));
    }

    lblStatus->setText(QString("Raport dupa producator: %1 producatori.").arg(raport.size()));

    // Resetam la 4 coloane dupa raport daca se apasa altceva
    connect(btnFiltrare, &QPushButton::clicked, this, [this](){
        tabelRezultate->setColumnCount(4);
        tabelRezultate->setHorizontalHeaderLabels({"Nr. Inmatriculare", "Producator", "Model", "Tip"});
    });
    connect(btnSortare, &QPushButton::clicked, this, [this](){
        tabelRezultate->setColumnCount(4);
        tabelRezultate->setHorizontalHeaderLabels({"Nr. Inmatriculare", "Producator", "Model", "Tip"});
    });
}