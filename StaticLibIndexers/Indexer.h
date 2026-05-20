#pragma once
#include <stdexcept>
template <class T>
class Indexer
{
private:
    T* arr;
    int start;
    int length;

public:
    Indexer(T* array, int size, int start, int len);
    T& operator[](int index);
    const T& operator[](int index) const;
    int getStart() const;
    int getLength() const;
};

template<class T>
Indexer<T>::Indexer(T* array, int size, int start, int len) : arr(array), start(start), length(len)
{
    if (start < 0 || len <= 0 || start + len > size) {
        throw std::out_of_range("Invalid constructor parameters");
    }
}


template<class T>
T& Indexer<T>::operator[](int index) {
    if (index < 0 || index >= length) {
        throw std::out_of_range("Index out of range");
    }
    return arr[start + index];
}

template<class T>
const T& Indexer<T>::operator[](int index) const {
    if (index < 0 || index >= length) {
        throw std::out_of_range("Index out of range");
    }
    return arr[start + index];
}

template<class T>
int Indexer<T>::getStart() const { return start; }

template<class T>
int Indexer<T>::getLength() const { return length; }

