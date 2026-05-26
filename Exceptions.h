#pragma once
#include <stdexcept>
#include <string>
using std::string;
using std::runtime_error;

class ValidationException : public runtime_error {
public:
    explicit ValidationException(const string& msg) : runtime_error(msg) {}
};

class MasinaExistsException : public runtime_error {
public:
    explicit MasinaExistsException(const string& nr)
        : runtime_error("Masina cu numarul " + nr + " exista deja!") {}
};

class MasinaNotFoundException : public runtime_error {
public:
    explicit MasinaNotFoundException(const string& nr)
        : runtime_error("Masina cu numarul " + nr + " nu a fost gasita!") {}
};

class FormatNrException : public ValidationException {
public:
    explicit FormatNrException(const string& nr)
        : ValidationException("Numarul '" + nr + "' nu respecta formatul [LL][CC][LLL] (ex: CJ01ABC)!") {}
};
