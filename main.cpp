#include "UI.h"
#include "FileRepository.h"
#include "tests.h"

int main() {
    runAllTests();

    FileRepository repo("masini.csv");
    Service srv{ repo };


    if (repo.size() == 0) {
        srv.adaugaMasina("CJ01ABC", "Toyota",     "Corolla", "Sedan");
        srv.adaugaMasina("BV02XYZ", "BMW",        "X5",      "SUV");
        srv.adaugaMasina("IS03DEF", "Dacia",      "Logan",   "Berlina");
        srv.adaugaMasina("TM04GHI", "Volkswagen", "Golf",    "Hatchback");
        srv.adaugaMasina("CT05JKL", "Ford",       "Mustang", "Coupe");
    }

    UI ui{ srv };
    ui.run();

    return 0;
}
