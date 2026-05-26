#include "Domain.h"
#include <iostream>
using std::cout;

Masina::Masina(const string& nrInmatriculare, const string& producator,
               const string& model, const string& tip)
    : nrInmatriculare{ nrInmatriculare }, producator{ producator },
      model{ model }, tip{ tip } {}

Masina::Masina(const Masina& other)
    : nrInmatriculare{ other.nrInmatriculare },
      producator{ other.producator },
      model{ other.model },
      tip{ other.tip }
{
    cout << "[COPY] Masina copiata: " << nrInmatriculare << "\n";
}

const string& Masina::getNrInmatriculare() const { return nrInmatriculare; }
const string& Masina::getProducator() const { return producator; }
const string& Masina::getModel() const { return model; }
const string& Masina::getTip() const { return tip; }

void Masina::setProducator(const string& p) { producator = p; }
void Masina::setModel(const string& m) { model = m; }
void Masina::setTip(const string& t) { tip = t; }

bool Masina::operator==(const Masina& other) const {
    return nrInmatriculare == other.nrInmatriculare;
}
Masina& Masina::operator=(const Masina& other) {
    if (this == &other) return *this;
    nrInmatriculare = other.nrInmatriculare;
    producator      = other.producator;
    model           = other.model;
    tip             = other.tip;
    return *this;
}
