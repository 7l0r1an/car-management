#include "ListaLucruWindow.h"

ListaLucruWindow::ListaLucruWindow(Service& srv, QWidget* parent)
    : QDialog(parent), srv{ srv }
{
    setWindowTitle("Lista de lucru");
    setMinimumSize(650, 500);
    setupUI();
    refreshTabel();
}

void ListaLucruWindow::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(12, 12, 12, 12);

    QString lineEditStyle = "QLineEdit { color: #2c3e50; background-color: white; border: 1px solid #bdc3c7; border-radius: 4px; padding: 2px; }";
    QString labelStyle = "QLabel { color: #2c3e50; }";

    // ===== ADAUGA MANUAL =====
    QGroupBox* grpAdauga = new QGroupBox("Adauga manual");
    QHBoxLayout* adaugaLayout = new QHBoxLayout(grpAdauga);

    QLabel* lblNr = new QLabel("Nr. inmatriculare:");
    lblNr->setStyleSheet(labelStyle);
    adaugaLayout->addWidget(lblNr);

    editNr = new QLineEdit();
    editNr->setPlaceholderText("ex: CJ01ABC");
    editNr->setFixedWidth(150);
    editNr->setFixedHeight(28);
    editNr->setStyleSheet(lineEditStyle);
    adaugaLayout->addWidget(editNr);

    btnAdauga = new QPushButton("Adauga");
    btnAdauga->setFixedHeight(28);
    btnAdauga->setFixedWidth(90);
    btnAdauga->setStyleSheet("QPushButton { background-color: #27ae60; color: white; border-radius: 4px; font-weight: bold; }"
                             "QPushButton:hover { background-color: #2ecc71; }");
    adaugaLayout->addWidget(btnAdauga);
    adaugaLayout->addStretch();
    mainLayout->addWidget(grpAdauga);

    // ===== GENERARE RANDOM =====
    QGroupBox* grpGenereaza = new QGroupBox("Generare aleatoare din repo");
    QHBoxLayout* genLayout = new QHBoxLayout(grpGenereaza);

    QLabel* lblGen = new QLabel("Numar masini:");
    lblGen->setStyleSheet(labelStyle);
    genLayout->addWidget(lblGen);

    spinGenerare = new QSpinBox();
    spinGenerare->setMinimum(1);
    spinGenerare->setMaximum(20);
    spinGenerare->setValue(3);
    spinGenerare->setFixedWidth(70);
    spinGenerare->setFixedHeight(28);
    spinGenerare->setStyleSheet("QSpinBox { color: #2c3e50; background-color: white; border: 1px solid #bdc3c7; border-radius: 4px; padding: 2px; }");
    genLayout->addWidget(spinGenerare);

    btnGenereaza = new QPushButton("Genereaza");
    btnGenereaza->setFixedHeight(28);
    btnGenereaza->setFixedWidth(100);
    btnGenereaza->setStyleSheet("QPushButton { background-color: #8e44ad; color: white; border-radius: 4px; font-weight: bold; }"
                                "QPushButton:hover { background-color: #9b59b6; }");
    genLayout->addWidget(btnGenereaza);
    genLayout->addStretch();
    mainLayout->addWidget(grpGenereaza);

    // ===== TABEL =====
    QGroupBox* grpLista = new QGroupBox("Masini in lista de lucru");
    QVBoxLayout* listaLayout = new QVBoxLayout(grpLista);

    tabelLista = new QTableWidget(0, 4);
    tabelLista->setHorizontalHeaderLabels({"Nr. Inmatriculare", "Producator", "Model", "Tip"});
    tabelLista->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelLista->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelLista->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabelLista->setAlternatingRowColors(true);
    tabelLista->verticalHeader()->setVisible(false);
    tabelLista->setStyleSheet(
        "QTableWidget { color: #2c3e50; background-color: white; gridline-color: #ecf0f1; }"
        "QTableWidget::item { color: #2c3e50; }"
        "QTableWidget::item:alternate { background-color: #f5f6fa; color: #2c3e50; }"
    );
    QPalette p = tabelLista->palette();
    p.setColor(QPalette::Highlight, QColor("#27ae60"));
    p.setColor(QPalette::HighlightedText, Qt::white);
    tabelLista->setPalette(p);
    listaLayout->addWidget(tabelLista);

    lblStatus = new QLabel("Lista goala.");
    lblStatus->setStyleSheet("color: #2c3e50; font-style: italic;");
    listaLayout->addWidget(lblStatus);
    mainLayout->addWidget(grpLista, 1);

    // ===== BUTOANE JOS =====
    QHBoxLayout* btnLayout = new QHBoxLayout();

    btnGoleste = new QPushButton("Goleste lista");
    btnGoleste->setFixedHeight(32);
    btnGoleste->setStyleSheet("QPushButton { background-color: #c0392b; color: white; border-radius: 4px; }"
                              "QPushButton:hover { background-color: #e74c3c; }");

    btnExportCSV = new QPushButton("Export CSV");
    btnExportCSV->setFixedHeight(32);
    btnExportCSV->setStyleSheet("QPushButton { background-color: #e67e22; color: white; border-radius: 4px; }"
                                "QPushButton:hover { background-color: #f39c12; }");

    btnClose = new QPushButton("Inchide");
    btnClose->setFixedHeight(32);
    btnClose->setStyleSheet("QPushButton { background-color: #7f8c8d; color: white; border-radius: 4px; }"
                            "QPushButton:hover { background-color: #95a5a6; }");

    btnLayout->addWidget(btnGoleste);
    btnLayout->addWidget(btnExportCSV);
    btnLayout->addStretch();
    btnLayout->addWidget(btnClose);
    mainLayout->addLayout(btnLayout);

    // ===== SEMNALE =====
    connect(btnAdauga,    &QPushButton::clicked, this, &ListaLucruWindow::onAdauga);
    connect(btnGenereaza, &QPushButton::clicked, this, &ListaLucruWindow::onGenereaza);
    connect(btnGoleste,   &QPushButton::clicked, this, &ListaLucruWindow::onGoleste);
    connect(btnExportCSV, &QPushButton::clicked, this, &ListaLucruWindow::onExportCSV);
    connect(btnClose,     &QPushButton::clicked, this, &QDialog::accept);
}

void ListaLucruWindow::refreshTabel() {
    tabelLista->setRowCount(0);
    const auto& lista = srv.getListaLucru();
    for (int i = 0; i < lista.getSize(); i++) {
        const Masina& m = lista[i];
        int row = tabelLista->rowCount();
        tabelLista->insertRow(row);
        tabelLista->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(m.getNrInmatriculare())));
        tabelLista->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(m.getProducator())));
        tabelLista->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(m.getModel())));
        tabelLista->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(m.getTip())));
    }
    int n = lista.getSize();
    lblStatus->setText(QString("%1 masina/masini in lista de lucru.").arg(n));
    btnGoleste->setEnabled(n > 0);
    btnExportCSV->setEnabled(n > 0);
}

void ListaLucruWindow::onAdauga() {
    QString nr = editNr->text().trimmed();
    if (nr.isEmpty()) {
        QMessageBox::warning(this, "Eroare", "Introdu un numar de inmatriculare!");
        return;
    }
    try {
        srv.adaugaInListaLucru(nr.toStdString());
        editNr->clear();
        refreshTabel();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Eroare", QString::fromStdString(e.what()));
    }
}

void ListaLucruWindow::onGenereaza() {
    int n = spinGenerare->value();
    if (srv.getAll().getSize() == 0) {
        QMessageBox::warning(this, "Eroare", "Nu exista masini in repo!");
        return;
    }
    srv.genereazaListaLucru(n);
    refreshTabel();
}

void ListaLucruWindow::onGoleste() {
    auto reply = QMessageBox::question(this, "Confirmare",
        "Golesti toata lista de lucru?",
        QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) return;
    srv.golesteListaLucru();
    refreshTabel();
}

void ListaLucruWindow::onExportCSV() {
    QString path = QFileDialog::getSaveFileName(this, "Salveaza CSV",
        "lista_lucru.csv", "CSV Files (*.csv)");
    if (path.isEmpty()) return;
    try {
        srv.exportListaLucruCSV(path.toStdString());
        QMessageBox::information(this, "Succes", "Lista exportata in:\n" + path);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Eroare", QString::fromStdString(e.what()));
    }
}