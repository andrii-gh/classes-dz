#pragma once
#include <iostream>

template <typename T>
class Array {
private:
    T* data;
    int size;
    int grow;       
    int upperBound;   

public:

    Array(int size = 0, int grow = 1);
    Array(const Array<T>& other);
    ~Array();


    int GetSize() const;
    void SetSize(int newSize, int newGrow = 1);
    int GetUpperBound() const;
    bool IsEmpty() const;
    void FreeExtra();
    void RemoveAll();


    T GetAt(int index) const;
    void SetAt(int index, const T& value);
    T& operator[](int index);
    const T& operator[](int index) const;


    void Add(const T& value);
    void Append(const Array<T>& other);
    Array<T>& operator=(const Array<T>& other);


    T* GetData() const;


    void InsertAt(int index, const T& value);
    void RemoveAt(int index);
};

template <typename T>
Array<T>::Array(int size, int grow)
    : size(size), grow(grow), upperBound(-1)
{
    if (size > 0)
        data = new T[size];
    else
        data = nullptr;
}


template <typename T>
Array<T>::Array(const Array<T>& other)
    : size(other.size), grow(other.grow), upperBound(other.upperBound)
{
    if (size > 0) {
        data = new T[size];
        for (int i = 0; i <= upperBound; i++)
            data[i] = other.data[i];
    }
    else data = nullptr;
}


template <typename T>
Array<T>::~Array() {
    delete[] data;
}


template <typename T>
int Array<T>::GetSize() const {
    return size;
}

//new size
template <typename T>
void Array<T>::SetSize(int newSize, int newGrow) {
    if (newGrow > 0)
        grow = newGrow;

    T* newData = nullptr;
    if (newSize > 0)
        newData = new T[newSize];

    int copySize = (newSize < size) ? newSize : size;
    for (int i = 0; i < copySize; i++)
        newData[i] = data[i];

    delete[] data;
    data = newData;
    size = newSize;

    if (upperBound >= size)
        upperBound = size - 1;
}

//lindex
template <typename T>
int Array<T>::GetUpperBound() const {
    return upperBound;
}

//ifempty
template <typename T>
bool Array<T>::IsEmpty() const {
    return upperBound == -1;
}

//delete extra
template <typename T>
void Array<T>::FreeExtra() {
    if (upperBound + 1 < size)
        SetSize(upperBound + 1);
}

//delete all
template <typename T>
void Array<T>::RemoveAll() {
    delete[] data;
    data = nullptr;
    size = 0;
    upperBound = -1;
}

//get element
template <typename T>
T Array<T>::GetAt(int index) const {
    if (index < 0 || index > upperBound)
        throw std::out_of_range("Invalid index");
    return data[index];
}

//set
template <typename T>
void Array<T>::SetAt(int index, const T& value) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index");
    data[index] = value;
    if (index > upperBound)
        upperBound = index;
}


template <typename T>
T& Array<T>::operator[](int index) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index");
    return data[index];
}

template <typename T>
const T& Array<T>::operator[](int index) const {
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid index");
    return data[index];
}

//+element
template <typename T>
void Array<T>::Add(const T& value) {
    if (upperBound + 1 >= size) {
        SetSize(size + grow, grow);
    }
    upperBound++;
    data[upperBound] = value;
}

template <typename T>
void Array<T>::Append(const Array<T>& other) {
    int oldUpper = upperBound;
    SetSize(size + other.size, grow);
    for (int i = 0; i <= other.upperBound; i++) {
        Add(other.data[i]);
    }
}

template <typename T>
Array<T>& Array<T>::operator=(const Array<T>& other) {
    if (this == &other)
        return *this;

    delete[] data;
    size = other.size;
    grow = other.grow;
    upperBound = other.upperBound;

    if (size > 0) {
        data = new T[size];
        for (int i = 0; i <= upperBound; i++)
            data[i] = other.data[i];
    }
    else data = nullptr;

    return *this;
}


template <typename T>
T* Array<T>::GetData() const {
    return data;
}


template <typename T>
void Array<T>::InsertAt(int index, const T& value) {
    if (index < 0 || index > upperBound + 1)
        throw std::out_of_range("Invalid index");

    if (upperBound + 1 >= size)
        SetSize(size + grow, grow);

    for (int i = upperBound + 1; i > index; i--)
        data[i] = data[i - 1];

    data[index] = value;
    upperBound++;
}


template <typename T>
void Array<T>::RemoveAt(int index) {
    if (index < 0 || index > upperBound)
        throw std::out_of_range("Invalid index");

    for (int i = index; i < upperBound; i++)
        data[i] = data[i + 1];

    upperBound--;
}
