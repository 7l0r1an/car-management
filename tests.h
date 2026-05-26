#pragma once
#include "Service.h"
#include "Repository.h"
#include "Domain.h"
#include "Exceptions.h"
#include <map>
#include <cassert>
#include <iostream>

// ===== TESTE DOMAIN =====
void testDomain() {
    Masina m{ "CJ01ABC", "Toyota", "Corolla", "Sedan" };
    assert(m.getNrInmatriculare() == "CJ01ABC");
    assert(m.getProducator() == "Toyota");
    assert(m.getModel() == "Corolla");
    assert(m.getTip() == "Sedan");

    m.setProducator("Honda");
    m.setModel("Civic");
    m.setTip("Hatchback");
    assert(m.getProducator() == "Honda");
    assert(m.getModel() == "Civic");
    assert(m.getTip() == "Hatchback");

    Masina m2{ "CJ01ABC", "X", "Y", "Z" };
    assert(m == m2);

    Masina m3{ "BV01XYZ", "X", "Y", "Z" };
    assert(!(m == m3));

    Masina mDefault{};
    assert(mDefault.getNrInmatriculare().empty());

    std::cout << "[PASS] testDomain\n";
}

// ===== TESTE REPOSITORY =====
void testRepository() {
    Repository repo;
    assert(repo.size() == 0);
    assert(repo.getAll().empty());

    Masina m1{ "CJ01AAA", "Toyota", "Yaris", "Hatchback" };
    repo.adauga(m1);
    assert(repo.size() == 1);

    // Duplicat -> exceptie
    try { repo.adauga(m1); assert(false); }
    catch (const MasinaExistsException&) {}

    Masina m2{ "BV02BBB", "BMW", "X5", "SUV" };
    repo.adauga(m2);
    assert(repo.size() == 2);

    // Cauta existent
    assert(repo.cauta("CJ01AAA").getNrInmatriculare() == "CJ01AAA");

    // Cauta inexistent -> exceptie
    try { repo.cauta("XX99ZZZ"); assert(false); }
    catch (const MasinaNotFoundException&) {}

    // Modifica existent
    repo.modifica("CJ01AAA", "Toyota", "Corolla", "Sedan");
    assert(repo.cauta("CJ01AAA").getModel() == "Corolla");

    // Modifica inexistent -> exceptie
    try { repo.modifica("XX99ZZZ", "X", "Y", "Z"); assert(false); }
    catch (const MasinaNotFoundException&) {}

    // Sterge inexistent -> exceptie
    try { repo.sterge("XX99ZZZ"); assert(false); }
    catch (const MasinaNotFoundException&) {}
    assert(repo.size() == 2);

    // Sterge existent
    repo.sterge("CJ01AAA");
    assert(repo.size() == 1);

    std::cout << "[PASS] testRepository\n";
}

// ===== TESTE SERVICE =====
void testService() {
    Repository repo;
    Service srv{ repo };

    // Adauga valid
    srv.adaugaMasina("CJ01AAA", "Toyota", "Yaris",   "Hatchback");
    srv.adaugaMasina("BV02BBB",  "BMW",    "X5",      "SUV");
    srv.adaugaMasina("IS03DEF", "Toyota", "Corolla", "Sedan");
    srv.adaugaMasina("TM04GHI", "Dacia",  "Logan",   "Berlina");
    srv.adaugaMasina("CT05JKL", "BMW",    "M3",      "Sedan");

    // Adauga duplicat -> exceptie
    try { srv.adaugaMasina("CJ01AAA", "X", "Y", "Z"); assert(false); }
    catch (const MasinaExistsException&) {}

    // Validare campuri goale -> ValidationException
    try { srv.adaugaMasina("", "Toyota", "Yaris", "Hatchback"); assert(false); }
    catch (const ValidationException&) {}

    // Format nr invalid -> FormatNrException
    try { srv.adaugaMasina("B02XYZ", "BMW", "X5", "SUV"); assert(false); }
    catch (const FormatNrException&) {}  // 1 litera la inceput
    try { srv.adaugaMasina("123ABCD", "BMW", "X5", "SUV"); assert(false); }
    catch (const FormatNrException&) {}
    try { srv.adaugaMasina("CJ01AB", "BMW", "X5", "SUV"); assert(false); }
    catch (const FormatNrException&) {}

    // Format nr invalid la sterge si modifica
    try { srv.stergeMasina("B0XXXX"); assert(false); }
    catch (const FormatNrException&) {}
    try { srv.modificaMasina("B0XXXX", "X", "Y", "Z"); assert(false); }
    catch (const FormatNrException&) {}
    try { srv.adaugaMasina("CJ03CCC", "", "Yaris", "Hatchback"); assert(false); }
    catch (const ValidationException&) {}
    try { srv.adaugaMasina("CJ03CCC", "Toyota", "", "Hatchback"); assert(false); }
    catch (const ValidationException&) {}
    try { srv.adaugaMasina("CJ03CCC", "Toyota", "Yaris", ""); assert(false); }
    catch (const ValidationException&) {}

    assert(srv.getAll().getSize() == 5);

    // Cauta existent
    Masina m = srv.cautaMasina("CJ01AAA");
    assert(m.getProducator() == "Toyota");

    // Cauta inexistent -> exceptie
    try { srv.cautaMasina("XX99ZZZ"); assert(false); }
    catch (const MasinaNotFoundException&) {}

    // Modifica valid
    srv.modificaMasina("CJ01AAA", "Honda", "Civic", "Sedan");
    assert(srv.cautaMasina("CJ01AAA").getProducator() == "Honda");

    // Modifica inexistent -> exceptie
    try { srv.modificaMasina("XX99ZZZ", "X", "Y", "Z"); assert(false); }
    catch (const MasinaNotFoundException&) {}

    // Modifica campuri goale -> ValidationException
    try { srv.modificaMasina("", "X", "Y", "Z"); assert(false); }
    catch (const ValidationException&) {}
    try { srv.modificaMasina("CJ01AAA", "", "Y", "Z"); assert(false); }
    catch (const ValidationException&) {}
    try { srv.modificaMasina("CJ01AAA", "X", "", "Z"); assert(false); }
    catch (const ValidationException&) {}
    try { srv.modificaMasina("CJ01AAA", "X", "Y", ""); assert(false); }
    catch (const ValidationException&) {}

    // Sterge valid
    srv.stergeMasina("CJ01AAA");
    assert(srv.getAll().getSize() == 4);

    // Sterge inexistent -> exceptie
    try { srv.stergeMasina("CJ01AAA"); assert(false); }
    catch (const MasinaNotFoundException&) {}

    // Sterge camp gol -> ValidationException
    try { srv.stergeMasina(""); assert(false); }
    catch (const ValidationException&) {}

    std::cout << "[PASS] testService\n";
}

// ===== TESTE FILTRARE =====
void testFiltrare() {
    Repository repo;
    Service srv{ repo };

    srv.adaugaMasina("CJ01AAA", "Toyota", "Yaris",   "Hatchback");
    srv.adaugaMasina("BV02BBB",  "BMW",    "X5",      "SUV");
    srv.adaugaMasina("IS03DEF", "Toyota", "Corolla", "Sedan");
    srv.adaugaMasina("TM04GHI", "Dacia",  "Logan",   "Berlina");
    srv.adaugaMasina("CT05JKL", "BMW",    "M3",      "Sedan");

    auto toyota = srv.filtreazaDupaProducator("Toyota");
    assert(toyota.size() == 2);
    assert(toyota[0].getNrInmatriculare() == "CJ01AAA");
    assert(toyota[1].getNrInmatriculare() == "IS03DEF");

    assert(srv.filtreazaDupaProducator("Ferrari").empty());

    auto sedan = srv.filtreazaDupaTip("Sedan");
    assert(sedan.size() == 2);

    auto suv = srv.filtreazaDupaTip("SUV");
    assert(suv.size() == 1);
    assert(suv[0].getModel() == "X5");

    assert(srv.filtreazaDupaTip("Coupe").empty());

    std::cout << "[PASS] testFiltrare\n";
}

// ===== TESTE SORTARE =====
void testSortare() {
    Repository repo;
    Service srv{ repo };

    srv.adaugaMasina("TM04GHI", "Volkswagen", "Golf",    "Hatchback");
    srv.adaugaMasina("CJ01AAA", "Toyota",     "Yaris",   "Hatchback");
    srv.adaugaMasina("BV02BBB",  "BMW",        "X5",      "SUV");
    srv.adaugaMasina("IS03DEF", "Toyota",     "Corolla", "Sedan");
    srv.adaugaMasina("CT05JKL", "BMW",        "M3",      "Berlina");

    auto sortNr = srv.sorteazaDupaNr();
    assert(sortNr[0].getNrInmatriculare() == "BV02BBB");
    assert(sortNr[4].getNrInmatriculare() == "TM04GHI");

    auto sortTip = srv.sorteazaDupaTip();
    assert(sortTip[0].getTip() == "Berlina");
    assert(sortTip[1].getTip() == "Hatchback");
    assert(sortTip[4].getTip() == "Sedan");

    auto sortPM = srv.sorteazaDupaProducatorModel();
    assert(sortPM[0].getProducator() == "BMW"    && sortPM[0].getModel() == "M3");
    assert(sortPM[1].getProducator() == "BMW"    && sortPM[1].getModel() == "X5");
    assert(sortPM[2].getProducator() == "Toyota" && sortPM[2].getModel() == "Corolla");

    assert(srv.getAll()[0].getNrInmatriculare() == "TM04GHI");

    std::cout << "[PASS] testSortare\n";
}

// ===== TESTE LISTA DE LUCRU =====
void testListaLucru() {
    Repository repo;
    Service srv{ repo };

    srv.adaugaMasina("CJ01AAA", "Toyota", "Yaris",  "Hatchback");
    srv.adaugaMasina("BV02BBB",  "BMW",    "X5",     "SUV");
    srv.adaugaMasina("IS03DEF", "Dacia",  "Logan",  "Berlina");

    assert(srv.getListaLucru().empty());

    // Nr gol -> ValidationException
    try { srv.adaugaInListaLucru(""); assert(false); }
    catch (const ValidationException&) {}

    // Inexistent -> MasinaNotFoundException
    try { srv.adaugaInListaLucru("XX99ZZZ"); assert(false); }
    catch (const MasinaNotFoundException&) {}

    assert(srv.getListaLucru().empty());

    srv.adaugaInListaLucru("CJ01AAA");
    assert(srv.getListaLucru().getSize() == 1);
    assert(srv.getListaLucru()[0].getNrInmatriculare() == "CJ01AAA");

    srv.adaugaInListaLucru("BV02BBB");
    assert(srv.getListaLucru().getSize() == 2);

    srv.adaugaInListaLucru("CJ01AAA");
    assert(srv.getListaLucru().getSize() == 3);

    srv.golesteListaLucru();
    assert(srv.getListaLucru().empty());

    srv.golesteListaLucru();
    assert(srv.getListaLucru().empty());

    std::cout << "[PASS] testListaLucru\n";
}


// ===== TESTE RAPORT =====
void testRaport() {
    Repository repo;
    Service srv{ repo };

    // Raport pe repo gol
    assert(srv.raportDupaProducator().empty());

    srv.adaugaMasina("CJ01AAA", "Toyota",     "Yaris",   "Hatchback");
    srv.adaugaMasina("BV02BBB", "BMW",        "X5",      "SUV");
    srv.adaugaMasina("IS03DEF", "Toyota",     "Corolla", "Sedan");
    srv.adaugaMasina("TM04GHI", "Dacia",      "Logan",   "Berlina");
    srv.adaugaMasina("CT05JKL", "BMW",        "M3",      "Sedan");
    srv.adaugaMasina("AB06CDE", "Toyota",     "Yaris",   "Hatchback");

    auto raport = srv.raportDupaProducator();
    assert(raport.size() == 3);         // Toyota, BMW, Dacia
    assert(raport.at("Toyota") == 3);
    assert(raport.at("BMW")    == 2);
    assert(raport.at("Dacia")  == 1);

    // map e ordonat alfabetic
    auto it = raport.begin();
    assert(it->first == "BMW");   ++it;
    assert(it->first == "Dacia"); ++it;
    assert(it->first == "Toyota");

    std::cout << "[PASS] testRaport\n";
}

// ===== TESTE UNDO =====
void testUndo() {
    Repository repo;
    Service srv{ repo };

    // Undo pe stiva goala -> exceptie
    try { srv.undo(); assert(false); }
    catch (const UndoException&) {}

    // Undo dupa adauga -> sterge masina adaugata
    srv.adaugaMasina("CJ01AAA", "Toyota", "Yaris", "Hatchback");
    assert(srv.getAll().getSize() == 1);
    srv.undo();
    assert(srv.getAll().getSize() == 0);

    // Undo dupa sterge -> readauga masina stearsa
    srv.adaugaMasina("CJ01AAA", "Toyota", "Yaris", "Hatchback");
    srv.stergeMasina("CJ01AAA");
    assert(srv.getAll().getSize() == 0);
    srv.undo();
    assert(srv.getAll().getSize() == 1);
    assert(srv.cautaMasina("CJ01AAA").getProducator() == "Toyota");

    // Undo dupa modifica -> restaureaza datele vechi
    srv.modificaMasina("CJ01AAA", "Honda", "Civic", "Sedan");
    assert(srv.cautaMasina("CJ01AAA").getProducator() == "Honda");
    srv.undo();
    assert(srv.cautaMasina("CJ01AAA").getProducator() == "Toyota");

    // Undo multiplu
    srv.adaugaMasina("BV02BBB", "BMW", "X5", "SUV");
    srv.adaugaMasina("IS03CCC", "Dacia", "Logan", "Berlina");
    assert(srv.getAll().getSize() == 3);
    srv.undo(); assert(srv.getAll().getSize() == 2);
    srv.undo(); assert(srv.getAll().getSize() == 1);

    std::cout << "[PASS] testUndo\n";
}
void runAllTests() {
    testDomain();
    testRepository();
    testService();
    testFiltrare();
    testSortare();
    testListaLucru();
    testRaport();
    testUndo();
    std::cout << "\nToate testele au trecut!\n";
}
