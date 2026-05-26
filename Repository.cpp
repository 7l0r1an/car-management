#include "Repository.h"

void Repository::adauga(const Masina& m) {
    auto it = find_if(masini.begin(), masini.end(),
        [&](const Masina& x) { return x.getNrInmatriculare() == m.getNrInmatriculare(); });
    if (it != masini.end())
        throw MasinaExistsException(m.getNrInmatriculare());
    masini.push_back(m);
}

void Repository::sterge(const string& nrInmatriculare) {
    for (int i = 0; i < masini.getSize(); i++) {
        if (masini[i].getNrInmatriculare() == nrInmatriculare) {
            masini.erase(i);
            return;
        }
    }
    throw MasinaNotFoundException(nrInmatriculare);
}

void Repository::modifica(const string& nrInmatriculare, const string& producator,
                           const string& model, const string& tip) {
    auto it = find_if(masini.begin(), masini.end(),
        [&](const Masina& x) { return x.getNrInmatriculare() == nrInmatriculare; });
    if (it == masini.end())
        throw MasinaNotFoundException(nrInmatriculare);
    it->setProducator(producator);
    it->setModel(model);
    it->setTip(tip);
}

const Masina& Repository::cauta(const string& nrInmatriculare) const {
    auto it = find_if(masini.begin(), masini.end(),
        [&](const Masina& x) { return x.getNrInmatriculare() == nrInmatriculare; });
    if (it == masini.end())
        throw MasinaNotFoundException(nrInmatriculare);
    return *it;
}

DynamicVector<Masina> Repository::getAll() const {
    return masini;
}

int Repository::size() const {
    return masini.getSize();
}
