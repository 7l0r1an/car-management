#pragma once
#include "Repository.h"
#include "ActiuneUndo.h"
#include "Exceptions.h"
#include "DynamicVector.h"
#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include <string>

using std::vector;
using std::map;
using std::sort;
using std::copy_if;
using std::back_inserter;
using std::string;
using std::unique_ptr;
using std::make_unique;

class UndoException : public std::runtime_error {
public:
    UndoException() : std::runtime_error("Nu mai exista operatii de anulat!") {}
};

class Service {
private:
    Repository& repo;
    DynamicVector<Masina> listaLucru;

    // Stack de undo - vector de pointeri unici la ActiuneUndo
    // unique_ptr evita slicing si gestioneaza memoria automat
    vector<unique_ptr<ActiuneUndo>> undoStack;

    static void valideaza(const string& nrInmatriculare, const string& producator,
                          const string& model, const string& tip);

public:
    explicit Service(Repository& repo);

    void adaugaMasina(const string& nrInmatriculare, const string& producator,
                      const string& model, const string& tip);
    void stergeMasina(const string& nrInmatriculare);
    void modificaMasina(const string& nrInmatriculare, const string& producator,
                        const string& model, const string& tip);
    Masina cautaMasina(const string& nrInmatriculare) const;
    DynamicVector<Masina> getAll() const;

    void undo();


    /* Filtrare */
    vector<Masina> filtreazaDupaProducator(const string& producator) const;
    vector<Masina> filtreazaDupaTip(const string& tip) const;

    /* Sortare */
    vector<Masina> sorteazaDupaNr() const;
    vector<Masina> sorteazaDupaTip() const;
    vector<Masina> sorteazaDupaProducatorModel() const;

    /* Lista de lucru */
    void genereazaListaLucru(int n);
    void exportListaLucruCSV(const string& filename);
    void adaugaInListaLucru(const string& nrInmatriculare);
    void golesteListaLucru();
    const DynamicVector<Masina>& getListaLucru() const;

    /* Raport */
    map<string, int> raportDupaProducator() const;
};