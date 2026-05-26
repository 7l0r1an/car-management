#pragma once
#include <stdexcept>

template <typename T>
class DynamicVector {
private:
    T*  date;
    int size;
    int capacity;

    void grow() {
        int newCap = capacity * 2;
        T* nou = new T[newCap];
        for (int i = 0; i < size; i++)
            nou[i] = date[i];
        delete[] date;
        date     = nou;
        capacity = newCap;
    }

public:
    /* Constructor */
    DynamicVector() : size{ 0 }, capacity{ 4 } {
        date = new T[capacity];
    }

    /* Copy constructor - Rule of Three */
    DynamicVector(const DynamicVector& other) : size{ other.size }, capacity{ other.capacity } {
        date = new T[capacity];
        for (int i = 0; i < size; i++)
            date[i] = other.date[i];
    }

    /* Operator= - Rule of Three */
    DynamicVector& operator=(const DynamicVector& other) {
        if (this == &other) return *this;
        delete[] date;
        size     = other.size;
        capacity = other.capacity;
        date     = new T[capacity];
        for (int i = 0; i < size; i++)
            date[i] = other.date[i];
        return *this;
    }

    /* Destructor - Rule of Three */
    ~DynamicVector() {
        delete[] date;
    }

    void push_back(const T& elem) {
        if (size == capacity) grow();
        date[size++] = elem;
    }

    void erase(int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index invalid!");
        for (int i = index; i < size - 1; i++)
            date[i] = date[i + 1];
        size--;
    }

    T& operator[](int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index invalid!");
        return date[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index invalid!");
        return date[index];
    }

    int getSize() const { return size; }
    bool empty()  const { return size == 0; }

    /* Iteratori pentru range-for si algoritmi STL */
    T* begin() { return date; }
    T* end()   { return date + size; }
    const T* begin() const { return date; }
    const T* end()   const { return date + size; }
};
