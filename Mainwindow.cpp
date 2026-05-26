#include "MainWindow.h"
#include "FiltrareSortareWindow.h"
#include "ListaLucruWindow.h"
#include <QFont>

MainWindow::MainWindow(Service& srv, QWidget* parent)
    : QMainWindow(parent), srv{ srv }
{
    setWindowTitle("Gestiune Masini");
    setMinimumSize(800, 540);
    setupUI();
    refreshLista();
}

void MainWindow::setupUI() {
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(12, 12, 12, 12);

    // ===== STANGA: tabel masini =====
    QGroupBox* grpLista = new QGroupBox("Masini inregistrate");
    QVBoxLayout* listaLayout = new QVBoxLayout(grpLista);

    tabelMasini = new QTableWidget(0, 4);
    tabelMasini->setHorizontalHeaderLabels({"Nr. Inmatriculare", "Producator", "Model", "Tip"});
    tabelMasini->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelMasini->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelMasini->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabelMasini->setSelectionMode(QAbstractItemView::SingleSelection);
    tabelMasini->setAlternatingRowColors(true);
    tabelMasini->verticalHeader()->setVisible(false);
    tabelMasini->setMinimumWidth(380);
    tabelMasini->setStyleSheet(
        "QTableWidget { color: #2c3e50; background-color: white; gridline-color: #ecf0f1; }"
        "QTableWidget::item:selected { background-color: #3498db; color: white; }"
        "QTableWidget::item:alternate { background-color: #f5f6fa; }"
    );
    connect(tabelMasini, &QTableWidget::itemClicked, this, &MainWindow::onItemSelected);
    listaLayout->addWidget(tabelMasini);

    // Butoane sub tabel
    QHBoxLayout* btnListaLayout = new QHBoxLayout();
    btnSterge          = new QPushButton("Sterge");
    btnUndo            = new QPushButton("Undo");
    btnFiltrareSortare = new QPushButton("Filtrare / Sortare...");
    btnListaLucru      = new QPushButton("Lista de lucru...");
    btnSterge->setFixedHeight(30);
    btnUndo->setFixedHeight(30);
    btnFiltrareSortare->setFixedHeight(30);
    btnListaLucru->setFixedHeight(30);
    btnSterge->setStyleSheet("QPushButton { background-color: #c0392b; color: white; border-radius: 4px; }"
                             "QPushButton:hover { background-color: #e74c3c; }");
    btnUndo->setStyleSheet("QPushButton { background-color: #7f8c8d; color: white; border-radius: 4px; }"
                           "QPushButton:hover { background-color: #95a5a6; }");
    btnFiltrareSortare->setStyleSheet("QPushButton { background-color: #2980b9; color: white; border-radius: 4px; }"
                                      "QPushButton:hover { background-color: #3498db; }");
    btnListaLucru->setStyleSheet("QPushButton { background-color: #16a085; color: white; border-radius: 4px; }"
                                 "QPushButton:hover { background-color: #1abc9c; }");
    btnListaLayout->addWidget(btnSterge);
    btnListaLayout->addWidget(btnUndo);
    btnListaLayout->addWidget(btnFiltrareSortare);
    btnListaLayout->addWidget(btnListaLucru);
    listaLayout->addLayout(btnListaLayout);

    mainLayout->addWidget(grpLista, 3);

    // ===== DREAPTA: formular =====
    QGroupBox* grpForm = new QGroupBox("Detalii masina");
    QVBoxLayout* formOuter = new QVBoxLayout(grpForm);

    QGridLayout* grid = new QGridLayout();
    grid->setSpacing(8);

    auto makeLabel = [](const QString& text) {
        QLabel* l = new QLabel(text);
        l->setFixedWidth(110);
        l->setStyleSheet("color: #2c3e50;");
        return l;
    };

    QString lineEditStyle = "QLineEdit { color: #2c3e50; background-color: white; border: 1px solid #bdc3c7; border-radius: 4px; padding: 2px; }";

    editNr         = new QLineEdit(); editNr->setPlaceholderText("ex: CJ01ABC");
    editProducator = new QLineEdit(); editProducator->setPlaceholderText("ex: Toyota");
    editModel      = new QLineEdit(); editModel->setPlaceholderText("ex: Corolla");
    editTip        = new QLineEdit(); editTip->setPlaceholderText("ex: Sedan");

    editNr->setFixedHeight(28);
    editProducator->setFixedHeight(28);
    editModel->setFixedHeight(28);
    editTip->setFixedHeight(28);

    editNr->setStyleSheet(lineEditStyle);
    editProducator->setStyleSheet(lineEditStyle);
    editModel->setStyleSheet(lineEditStyle);
    editTip->setStyleSheet(lineEditStyle);

    grid->addWidget(makeLabel("Nr. inmatriculare:"), 0, 0);
    grid->addWidget(editNr, 0, 1);
    grid->addWidget(makeLabel("Producator:"),  1, 0);
    grid->addWidget(editProducator, 1, 1);
    grid->addWidget(makeLabel("Model:"),       2, 0);
    grid->addWidget(editModel, 2, 1);
    grid->addWidget(makeLabel("Tip:"),         3, 0);
    grid->addWidget(editTip, 3, 1);

    formOuter->addLayout(grid);
    formOuter->addSpacing(10);

    // Butoane CRUD
    QGridLayout* btnGrid = new QGridLayout();
    btnAdauga   = new QPushButton("Adauga");
    btnModifica = new QPushButton("Modifica");
    btnCauta    = new QPushButton("Cauta");
    btnClear    = new QPushButton("Goleste campuri");

    for (auto* btn : {btnAdauga, btnModifica, btnCauta, btnClear})
        btn->setFixedHeight(32);

    btnAdauga->setStyleSheet("QPushButton { background-color: #27ae60; color: white; border-radius: 4px; font-weight: bold; }"
                             "QPushButton:hover { background-color: #2ecc71; }");
    btnModifica->setStyleSheet("QPushButton { background-color: #e67e22; color: white; border-radius: 4px; font-weight: bold; }"
                               "QPushButton:hover { background-color: #f39c12; }");
    btnCauta->setStyleSheet("QPushButton { background-color: #8e44ad; color: white; border-radius: 4px; }"
                            "QPushButton:hover { background-color: #9b59b6; }");
    btnClear->setStyleSheet("QPushButton { background-color: #bdc3c7; color: #2c3e50; border-radius: 4px; }"
                            "QPushButton:hover { background-color: #ecf0f1; }");

    btnGrid->addWidget(btnAdauga,   0, 0);
    btnGrid->addWidget(btnModifica, 0, 1);
    btnGrid->addWidget(btnCauta,    1, 0);
    btnGrid->addWidget(btnClear,    1, 1);
    formOuter->addLayout(btnGrid);
    formOuter->addStretch();

    mainLayout->addWidget(grpForm, 2);

    // ===== SEMNALE =====
    connect(btnAdauga,          &QPushButton::clicked, this, &MainWindow::onAdauga);
    connect(btnSterge,          &QPushButton::clicked, this, &MainWindow::onSterge);
    connect(btnModifica,        &QPushButton::clicked, this, &MainWindow::onModifica);
    connect(btnUndo,            &QPushButton::clicked, this, &MainWindow::onUndo);
    connect(btnCauta,           &QPushButton::clicked, this, &MainWindow::onCauta);
    connect(btnClear,           &QPushButton::clicked, this, &MainWindow::onClear);
    connect(btnFiltrareSortare, &QPushButton::clicked, this, &MainWindow::onFiltrareSortare);
    connect(btnListaLucru,      &QPushButton::clicked, this, &MainWindow::onListaLucru);

    statusBar()->showMessage("Aplicatie pornita.");
}

void MainWindow::refreshLista() {
    tabelMasini->setRowCount(0);
    auto all = srv.getAll();
    for (int i = 0; i < all.getSize(); i++) {
        const Masina& m = all[i];
        int row = tabelMasini->rowCount();
        tabelMasini->insertRow(row);
        tabelMasini->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(m.getNrInmatriculare())));
        tabelMasini->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(m.getProducator())));
        tabelMasini->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(m.getModel())));
        tabelMasini->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(m.getTip())));
        // Stocam nr inmatriculare in UserRole pe primul item
        tabelMasini->item(row, 0)->setData(Qt::UserRole, QString::fromStdString(m.getNrInmatriculare()));
    }
    statusBar()->showMessage(QString("Total: %1 masini.").arg(all.getSize()));
}

void MainWindow::populateFields(const QString& nr) {
    try {
        Masina m = srv.cautaMasina(nr.toStdString());
        editNr->setText(QString::fromStdString(m.getNrInmatriculare()));
        editProducator->setText(QString::fromStdString(m.getProducator()));
        editModel->setText(QString::fromStdString(m.getModel()));
        editTip->setText(QString::fromStdString(m.getTip()));
    } catch (...) {}
}

void MainWindow::onItemSelected() {
    int row = tabelMasini->currentRow();
    if (row < 0) return;
    QString nr = tabelMasini->item(row, 0)->data(Qt::UserRole).toString();
    populateFields(nr);
}

void MainWindow::onAdauga() {
    try {
        srv.adaugaMasina(
            editNr->text().trimmed().toStdString(),
            editProducator->text().trimmed().toStdString(),
            editModel->text().trimmed().toStdString(),
            editTip->text().trimmed().toStdString()
        );
        refreshLista();
        statusBar()->showMessage("Masina adaugata cu succes!");
        onClear();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Eroare", QString::fromStdString(e.what()));
    }
}

void MainWindow::onSterge() {
    int row = tabelMasini->currentRow();
    QString nr;
    if (row >= 0)
        nr = tabelMasini->item(row, 0)->data(Qt::UserRole).toString();
    else
        nr = editNr->text().trimmed();

    if (nr.isEmpty()) {
        QMessageBox::information(this, "Info", "Selecteaza o masina din tabel sau introdu numarul in camp.");
        return;
    }
    auto reply = QMessageBox::question(this, "Confirmare",
        "Stergi masina " + nr + "?",
        QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) return;
    try {
        srv.stergeMasina(nr.toStdString());
        refreshLista();
        onClear();
        statusBar()->showMessage("Masina stearsa.");
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Eroare", QString::fromStdString(e.what()));
    }
}

void MainWindow::onModifica() {
    try {
        srv.modificaMasina(
            editNr->text().trimmed().toStdString(),
            editProducator->text().trimmed().toStdString(),
            editModel->text().trimmed().toStdString(),
            editTip->text().trimmed().toStdString()
        );
        refreshLista();
        statusBar()->showMessage("Masina modificata cu succes!");
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Eroare", QString::fromStdString(e.what()));
    }
}

void MainWindow::onUndo() {
    try {
        srv.undo();
        refreshLista();
        onClear();
        statusBar()->showMessage("Undo efectuat.");
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Eroare", QString::fromStdString(e.what()));
    }
}

void MainWindow::onCauta() {
    QString nr = editNr->text().trimmed();
    if (nr.isEmpty()) {
        QMessageBox::information(this, "Info", "Introdu numarul de inmatriculare pentru cautare.");
        return;
    }
    try {
        populateFields(nr);
        for (int i = 0; i < tabelMasini->rowCount(); i++) {
            if (tabelMasini->item(i, 0)->data(Qt::UserRole).toString() == nr) {
                tabelMasini->selectRow(i);
                break;
            }
        }
        statusBar()->showMessage("Masina gasita: " + nr);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Eroare", QString::fromStdString(e.what()));
    }
}

void MainWindow::onClear() {
    editNr->clear();
    editProducator->clear();
    editModel->clear();
    editTip->clear();
    tabelMasini->clearSelection();
    editNr->setFocus();
}

void MainWindow::onFiltrareSortare() {
    FiltrareSortareWindow* w = new FiltrareSortareWindow(srv, this);
    w->setModal(true);
    w->exec();
}

void MainWindow::onListaLucru() {
    ListaLucruWindow* w = new ListaLucruWindow(srv, this);
    w->setModal(true);
    w->exec();
}