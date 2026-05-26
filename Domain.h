#pragma once
#include <string>
using std::string;

class Masina {
private:
    string nrInmatriculare;
    string producator;
    string model;
    string tip;

public:
    Masina() = default;
    Masina(const string& nrInmatriculare, const string& producator,
           const string& model, const string& tip);
    Masina(const Masina& other);
    Masina& operator=(const Masina& other);

    const string& getNrInmatriculare() const;
    const string& getProducator() const;
    const string& getModel() const;
    const string& getTip() const;

    void setProducator(const string& producator);
    void setModel(const string& model);
    void setTip(const string& tip);

    bool operator==(const Masina& other) const;
};
