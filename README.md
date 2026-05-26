# 🚗 Car Management System

A C++ desktop application for managing a car registry, built with Qt 6 and a clean layered architecture. Features a full GUI, console UI, undo/redo, filtering, sorting, and CSV export.

> Personal project by **Florian** — [github.com/7l0r1an](https://github.com/7l0r1an)

---

## Features

- **Full CRUD** — add, edit, delete, and search cars by registration number
- **Undo** — unlimited undo for add / delete / modify operations (polymorphic command pattern)
- **Filtering** — filter by manufacturer or car type
- **Sorting** — sort by registration number, type, or manufacturer + model
- **Work list** — build a custom work list manually or by random generation, with CSV export
- **Report** — count cars per manufacturer
- **File persistence** — data saved automatically to CSV via `FileRepository`
- **Dual interface** — both a Qt GUI (`main_gui.cpp`) and a console UI (`main.cpp`)
- **Full test suite** — `tests.h` covers Domain, Repository, Service, filtering, sorting, work list, report, and undo

---

## Tech Stack

| Layer | Technology |
|---|---|
| GUI | Qt 6 (Widgets) |
| Language | C++17 |
| Build | CMake + Ninja |
| IDE | CLion |

---

## Architecture

Strict **layered architecture** — each layer only depends on the one below it:

```
UI / MainWindow (Qt)   →   Service   →   Repository   →   Domain
     (presentation)         (logic)        (data access)    (model)
```

- **`Domain`** — `Masina` class with registration number, manufacturer, model, type
- **`DynamicVector<T>`** — custom generic container implementing Rule of Three, with STL-compatible iterators
- **`Repository`** — in-memory storage; `FileRepository` extends it with CSV persistence
- **`Service`** — business logic, validation (regex format check on registration numbers), undo stack
- **`ActiuneUndo`** — abstract base class; `UndoAdauga`, `UndoSterge`, `UndoModifica` implement polymorphic undo
- **`Exceptions`** — custom exception hierarchy (`ValidationException`, `MasinaExistsException`, `MasinaNotFoundException`, `FormatNrException`)
- **`UI`** — console interface
- **`MainWindow` / `FiltrareSortareWindow` / `ListaLucruWindow`** — Qt GUI windows

---

## Getting Started

**Requirements:** Qt 6.x (MinGW 64-bit), CMake 3.16+, CLion or any CMake-compatible IDE

```bash
# Clone the repo
git clone https://github.com/7l0r1an/car-management-cpp-qt.git
cd car-management-cpp-qt
```

**In CLion:**

1. Open the folder as a CMake project
2. Go to `File → Settings → Build, Execution, Deployment → CMake`
3. Add to CMake options (adjust version to match your Qt install):
   ```
   -DCMAKE_PREFIX_PATH=C:/Qt/6.x.x/mingw_64 -DQt6_DIR=C:/Qt/6.x.x/mingw_64/lib/cmake/Qt6
   ```
4. Click **Reload CMake Project** and then **Run**

> On first run, 5 demo cars are loaded automatically if the CSV file is empty.

---

## Project Structure

```
car-management-cpp-qt/
├── Domain.h / Domain.cpp          # Masina model
├── DynamicVector.h                # Custom generic container (Rule of Three)
├── Exceptions.h                   # Custom exception hierarchy
├── Repository.h / Repository.cpp  # In-memory data access
├── FileRepository.h               # CSV persistence (extends Repository)
├── Service.h / Service.cpp        # Business logic + undo stack
├── ActiuneUndo.h                  # Polymorphic undo commands
├── MainWindow.h / .cpp            # Main Qt window (CRUD)
├── FiltrareSortareWindow.h / .cpp # Filter, sort & report dialog
├── ListaLucruWindow.h / .cpp      # Work list dialog
├── UI.h / UI.cpp                  # Console interface
├── tests.h                        # Full test suite (assert-based)
├── main_gui.cpp                   # Qt entry point
├── main.cpp                       # Console entry point
└── CMakeLists.txt
```

---

## Author

**Florian** — [github.com/7l0r1an](https://github.com/7l0r1an)
