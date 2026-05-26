#pragma once
#include "Repository.h"

// Clasa abstracta - are o singura metoda pura virtuala
class ActiuneUndo {
public:
    virtual void doUndo() = 0;
    virtual ~ActiuneUndo() = default;
};

// ===== UNDO ADAUGA =====
class UndoAdauga : public ActiuneUndo {
private:
    Repository& repo;
    Masina masinaAdaugata;
public:
    UndoAdauga(Repository& repo, const Masina& m)
        : repo{ repo }, masinaAdaugata{ m } {}

    void doUndo() override {
        repo.sterge(masinaAdaugata.getNrInmatriculare());
    }
};

// ===== UNDO STERGE =====

class UndoSterge : public ActiuneUndo {
private:
    Repository& repo;
    Masina masinaStearsa;
public:
    UndoSterge(Repository& repo, const Masina& m)
        : repo{ repo }, masinaStearsa{ m } {}

    void doUndo() override {
        repo.adauga(masinaStearsa);
    }
};

// ===== UNDO MODIFICA =====

class UndoModifica : public ActiuneUndo {
private:
    Repository& repo;
    Masina masinaVeche;  // starea INAINTE de modificare
public:
    UndoModifica(Repository& repo, const Masina& m)
        : repo{ repo }, masinaVeche{ m } {}

    void doUndo() override {
        repo.modifica(masinaVeche.getNrInmatriculare(),
                      masinaVeche.getProducator(),
                      masinaVeche.getModel(),
                      masinaVeche.getTip());
    }
};
