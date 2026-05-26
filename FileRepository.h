#pragma once
#include "Repository.h"
#include <fstream>
#include <sstream>
#include <string>

using std::ifstream;
using std::ofstream;
using std::istringstream;

class FileRepository : public Repository {
private:
    string filename;

    void loadFromFile() {
        ifstream f(filename);
        if (!f.is_open()) return;  // fisier nou, ok
        string line;
        while (getline(f, line)) {
            if (line.empty()) continue;
            istringstream ss(line);
            string nr, prod, model, tip;
            getline(ss, nr,    ',');
            getline(ss, prod,  ',');
            getline(ss, model, ',');
            getline(ss, tip,   ',');
            try {
                Repository::adauga(Masina{ nr, prod, model, tip });
            } catch (...) {}  // sarim duplicatele
        }
    }

    void saveToFile() {
        ofstream f(filename);
        auto all = getAll();
        for (const auto& m : all)
            f << m.getNrInmatriculare() << ","
              << m.getProducator()      << ","
              << m.getModel()           << ","
              << m.getTip()             << "\n";
    }

public:
    explicit FileRepository(const string& filename) : filename{ filename } {
        loadFromFile();
    }

    void adauga(const Masina& m) override {
        Repository::adauga(m);
        saveToFile();
    }

    void sterge(const string& nr) override {
        Repository::sterge(nr);
        saveToFile();
    }

    void modifica(const string& nr, const string& prod,
                  const string& model, const string& tip) override {
        Repository::modifica(nr, prod, model, tip);
        saveToFile();
    }
};
