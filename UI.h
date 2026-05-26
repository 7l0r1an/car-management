#pragma once
#include "Service.h"
#include <iostream>
#include <stdexcept>

using std::cout;
using std::cin;
using std::runtime_error;

class UI {
private:
    Service& srv;

    void afiseazaMasini(const DynamicVector<Masina>& masini) const;
    void uiAdauga() const;
    void uiSterge() const;
    void uiModifica() const;
    void uiAfiseaza() const;
    void uiCauta() const;
    void uiFiltrare() const;
    void uiSortare() const;
    void uiListaLucru() const;
    void uiUndo() const;
    void uiRaport() const;

public:
    explicit UI(Service& srv);
    void run() const;
};
