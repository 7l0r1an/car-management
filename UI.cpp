#include "UI.h"

UI::UI(Service& srv) : srv{ srv } {}

void UI::afiseazaMasini(const DynamicVector<Masina>& masini) const {
    if (masini.empty()) { cout << "Nu exista masini.\n"; return; }
    cout << "---------------------------------------------\n";
    cout << "Nr.Inm.       | Producator | Model      | Tip\n";
    cout << "---------------------------------------------\n";
    for (const auto& m : masini)
        cout << m.getNrInmatriculare() << " | "
             << m.getProducator() << " | "
             << m.getModel() << " | "
             << m.getTip() << "\n";
    cout << "---------------------------------------------\n";
}

void UI::uiAdauga() const {
    string nr, prod, model, tip;
    cout << "Nr inmatriculare: "; cin >> nr;
    cout << "Producator: ";       cin >> prod;
    cout << "Model: ";            cin >> model;
    cout << "Tip: ";              cin >> tip;
    try {
        srv.adaugaMasina(nr, prod, model, tip);
        cout << "Masina adaugata cu succes!\n";
    } catch (const runtime_error& e) {
        cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::uiSterge() const {
    string nr;
    cout << "Nr inmatriculare de sters: "; cin >> nr;
    try {
        srv.stergeMasina(nr);
        cout << "Masina stearsa cu succes!\n";
    } catch (const runtime_error& e) {
        cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::uiModifica() const {
    string nr, prod, model, tip;
    cout << "Nr inmatriculare de modificat: "; cin >> nr;
    cout << "Producator nou: ";                cin >> prod;
    cout << "Model nou: ";                     cin >> model;
    cout << "Tip nou: ";                       cin >> tip;
    try {
        srv.modificaMasina(nr, prod, model, tip);
        cout << "Masina modificata cu succes!\n";
    } catch (const runtime_error& e) {
        cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::uiAfiseaza() const {
    afiseazaMasini(srv.getAll());
}

void UI::uiCauta() const {
    string nr;
    cout << "Nr inmatriculare de cautat: "; cin >> nr;
    try {
        Masina m = srv.cautaMasina(nr);
        DynamicVector<Masina> tmp;
        tmp.push_back(m);
        afiseazaMasini(tmp);
    } catch (const runtime_error& e) {
        cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::uiFiltrare() const {
    cout << "Filtreaza dupa:\n1. Producator\n2. Tip\nOptiune: ";
    int opt; cin >> opt;
    if (opt == 1) {
        string prod; cout << "Producator: "; cin >> prod;
        auto rez = srv.filtreazaDupaProducator(prod);
        DynamicVector<Masina> tmp;
        for (const auto& m : rez) tmp.push_back(m);
        afiseazaMasini(tmp);
    } else if (opt == 2) {
        string tip; cout << "Tip: "; cin >> tip;
        auto rez = srv.filtreazaDupaTip(tip);
        DynamicVector<Masina> tmp;
        for (const auto& m : rez) tmp.push_back(m);
        afiseazaMasini(tmp);
    } else {
        cout << "Optiune invalida!\n";
    }
}

void UI::uiSortare() const {
    cout << "Sorteaza dupa:\n1. Nr inmatriculare\n2. Tip\n3. Producator + Model\nOptiune: ";
    int opt; cin >> opt;
    auto toVD = [](const std::vector<Masina>& v) {
        DynamicVector<Masina> dv;
        for (const auto& m : v) dv.push_back(m);
        return dv;
    };
    if (opt == 1)      afiseazaMasini(toVD(srv.sorteazaDupaNr()));
    else if (opt == 2) afiseazaMasini(toVD(srv.sorteazaDupaTip()));
    else if (opt == 3) afiseazaMasini(toVD(srv.sorteazaDupaProducatorModel()));
    else               cout << "Optiune invalida!\n";
}

void UI::uiListaLucru() const {
    while (true) {
        cout << "\n--- Lista de lucru (" << srv.getListaLucru().getSize() << " masini) ---\n";
        cout << "1. Adauga masina in lista\n2. Goleste lista\n3. Afiseaza lista\n0. Inapoi\nOptiune: ";
        int opt; cin >> opt;
        if (opt == 1) {
            string nr; cout << "Nr inmatriculare: "; cin >> nr;
            try {
                srv.adaugaInListaLucru(nr);
                cout << "Masina adaugata in lista de lucru!\n";
            } catch (const runtime_error& e) {
                cout << "Eroare: " << e.what() << "\n";
            }
        } else if (opt == 2) {
            srv.golesteListaLucru();
            cout << "Lista de lucru golita!\n";
        } else if (opt == 3) {
            afiseazaMasini(srv.getListaLucru());
        } else if (opt == 0) {
            return;
        } else {
            cout << "Optiune invalida!\n";
        }
    }
}

void UI::uiUndo() const {
    try {
        srv.undo();
        cout << "Undo efectuat cu succes!\n";
        afiseazaMasini(srv.getAll());
    } catch (const runtime_error& e) {
        cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::uiRaport() const {
    auto raport = srv.raportDupaProducator();
    if (raport.empty()) { cout << "Nu exista masini.\n"; return; }
    cout << "\n--- Raport dupa producator ---\n";
    for (const auto& [producator, count] : raport)
        cout << producator << ": " << count << " masina(i)\n";
    cout << "-----------------------------\n";
}

void UI::run() const {
    while (true) {
        cout << "\n=== Gestiune Masini ===\n";
        cout << "1. Adauga masina\n2. Sterge masina\n3. Modifica masina\n";
        cout << "4. Afiseaza toate masinile\n5. Cauta masina\n";
        cout << "6. Filtrare\n7. Sortare\n8. Lista de lucru\n";
        cout << "9. Raport dupa producator\n10. Undo\n0. Iesire\nOptiune: ";
        int opt; cin >> opt;
        switch (opt) {
        case 1: uiAdauga();    break;
        case 2: uiSterge();    break;
        case 3: uiModifica();  break;
        case 4: uiAfiseaza();  break;
        case 5: uiCauta();     break;
        case 6: uiFiltrare();  break;
        case 7: uiSortare();   break;
        case 8: uiListaLucru(); break;
        case 9:  uiRaport(); break;
        case 10: uiUndo();   break;
        case 0: return;
        default: cout << "Optiune invalida!\n";
        }
    }
}
