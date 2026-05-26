#include "Service.h"
#include <regex>
#include <fstream>
#include <cstdlib>
#include <ctime>

Service::Service(Repository& repo) : repo{ repo } {}

static bool nrFormatValid(const string& nr) {
    static const std::regex pattern("^[A-Za-z]{2}[0-9]{2}[A-Za-z]{3}$");
    return std::regex_match(nr, pattern);
}

void Service::valideaza(const string& nrInmatriculare, const string& producator,
                         const string& model, const string& tip) {
    if (nrInmatriculare.empty()) throw ValidationException("Numarul de inmatriculare nu poate fi gol!");
    if (!nrFormatValid(nrInmatriculare)) throw FormatNrException(nrInmatriculare);
    if (producator.empty()) throw ValidationException("Producatorul nu poate fi gol!");
    if (model.empty())      throw ValidationException("Modelul nu poate fi gol!");
    if (tip.empty())        throw ValidationException("Tipul nu poate fi gol!");
}

void Service::adaugaMasina(const string& nrInmatriculare, const string& producator,
                            const string& model, const string& tip) {
    valideaza(nrInmatriculare, producator, model, tip);
    Masina m{ nrInmatriculare, producator, model, tip };
    repo.adauga(m);
    // Salvam actiunea pentru undo - UndoAdauga stie sa stearga masina adaugata
    undoStack.push_back(make_unique<UndoAdauga>(repo, m));
}

void Service::stergeMasina(const string& nrInmatriculare) {
    if (nrInmatriculare.empty()) throw ValidationException("Numarul de inmatriculare nu poate fi gol!");
    if (!nrFormatValid(nrInmatriculare)) throw FormatNrException(nrInmatriculare);
    // Salvam masina INAINTE de stergere pentru undo
    Masina masinaVeche = repo.cauta(nrInmatriculare);
    repo.sterge(nrInmatriculare);
    undoStack.push_back(make_unique<UndoSterge>(repo, masinaVeche));
}

void Service::modificaMasina(const string& nrInmatriculare, const string& producator,
                              const string& model, const string& tip) {
    valideaza(nrInmatriculare, producator, model, tip);
    // Salvam starea VECHE inainte de modificare
    Masina masinaVeche = repo.cauta(nrInmatriculare);
    repo.modifica(nrInmatriculare, producator, model, tip);
    undoStack.push_back(make_unique<UndoModifica>(repo, masinaVeche));
}

void Service::undo() {
    if (undoStack.empty()) throw UndoException();
    undoStack.back()->doUndo();  // apel polimorfic
    undoStack.pop_back();        // sterge ultima actiune
}

Masina Service::cautaMasina(const string& nrInmatriculare) const {
    return repo.cauta(nrInmatriculare);
}

DynamicVector<Masina> Service::getAll() const {
    return repo.getAll();
}

/* ===== FILTRARE ===== */

vector<Masina> Service::filtreazaDupaProducator(const string& producator) const {
    vector<Masina> rezultat;
    auto all = repo.getAll();
    copy_if(all.begin(), all.end(), back_inserter(rezultat),
        [&](const Masina& m) { return m.getProducator() == producator; });
    return rezultat; }

vector<Masina> Service::filtreazaDupaTip(const string& tip) const {
    vector<Masina> rezultat;
    auto all = repo.getAll();
    copy_if(all.begin(), all.end(), back_inserter(rezultat),
        [&](const Masina& m) { return m.getTip() == tip; });
    return rezultat; }

/* ===== SORTARE ===== */

vector<Masina> Service::sorteazaDupaNr() const {
    auto all = repo.getAll();
    vector<Masina> rezultat(all.begin(), all.end());
    sort(rezultat.begin(), rezultat.end(),
        [](const Masina& a, const Masina& b) {
            return a.getNrInmatriculare() < b.getNrInmatriculare();
        });
    return rezultat; }

vector<Masina> Service::sorteazaDupaTip() const {
    auto all = repo.getAll();
    vector<Masina> rezultat(all.begin(), all.end());
    sort(rezultat.begin(), rezultat.end(),
        [](const Masina& a, const Masina& b) {
            return a.getTip() < b.getTip();
        });
    return rezultat; }

vector<Masina> Service::sorteazaDupaProducatorModel() const {
    auto all = repo.getAll();
    vector<Masina> rezultat(all.begin(), all.end());
    sort(rezultat.begin(), rezultat.end(),
        [](const Masina& a, const Masina& b) {
            if (a.getProducator() != b.getProducator())
                return a.getProducator() < b.getProducator();
            return a.getModel() < b.getModel();
        });
    return rezultat; }

/* ===== LISTA DE LUCRU ===== */

void Service::adaugaInListaLucru(const string& nrInmatriculare) {
    if (nrInmatriculare.empty()) throw ValidationException("Numarul de inmatriculare nu poate fi gol!");
    if (!nrFormatValid(nrInmatriculare)) throw FormatNrException(nrInmatriculare);
    listaLucru.push_back(repo.cauta(nrInmatriculare));
}

void Service::golesteListaLucru() {
    listaLucru = DynamicVector<Masina>{};
}

const DynamicVector<Masina>& Service::getListaLucru() const {
    return listaLucru;
}

/* ===== RAPORT ===== */

map<string, int> Service::raportDupaProducator() const {
    map<string, int> raport;
    for (const auto& m : repo.getAll())
        raport[m.getProducator()]++;
    return raport;
}

/* ===== GENERARE & EXPORT ===== */

void Service::genereazaListaLucru(int n) {
    auto all = repo.getAll();
    int total = all.getSize();
    if (total == 0) return;
    srand(static_cast<unsigned>(time(nullptr)));
    for (int i = 0; i < n; i++)
        listaLucru.push_back(all[rand() % total]);
}

void Service::exportListaLucruCSV(const string& filename) {
    std::ofstream f(filename);
    f << "Nr.Inmatriculare,Producator,Model,Tip\n";
    for (int i = 0; i < listaLucru.getSize(); i++)
        f << listaLucru[i].getNrInmatriculare() << ","
          << listaLucru[i].getProducator() << ","
          << listaLucru[i].getModel() << ","
          << listaLucru[i].getTip() << "\n";
}