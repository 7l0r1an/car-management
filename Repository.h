#pragma once
#include "Domain.h"
#include "Exceptions.h"
#include "DynamicVector.h"
#include <algorithm>
#include <vector>
#include <string>

using std::find_if;
using std::vector;

class Repository {
private:
    DynamicVector<Masina> masini;

public:
    virtual ~Repository() = default;

    virtual void adauga(const Masina& m);
    virtual void sterge(const string& nrInmatriculare);
    virtual void modifica(const string& nrInmatriculare, const string& producator,
                          const string& model, const string& tip);

    const Masina& cauta(const string& nrInmatriculare) const;
    DynamicVector<Masina> getAll() const;
    int size() const;
};
