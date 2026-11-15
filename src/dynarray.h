#ifndef DYNARRAY_H
#define DYNARRAY_H

// A growable array: a simple version of std::vector.
template <typename T>
class DynArray
{
private:
    T* data;
    int count;
    int capacity;

public:
    DynArray()
    {
        capacity = 4;
        count = 0;
        data = new T[capacity];
    }

    // Copy constructor: makes a separate copy of the memory
    DynArray(const DynArray& other)
    {
        count = other.count;
        capacity = other.capacity;
        data = new T[capacity];
        for (int i = 0; i < count; i++)
            data[i] = other.data[i];
    }

    // Assignment: a = b makes a separate copy too
    DynArray& operator=(const DynArray& other)
    {
        if (this != &other)
        {
            T* newData = new T[other.capacity];
            for (int i = 0; i < other.count; i++)
                newData[i] = other.data[i];
            delete[] data;
            data = newData;
            count = other.count;
            capacity = other.capacity;
        }
        return *this;
    }

    ~DynArray()
    {
        delete[] data;
    }

    void push_back(T value)
    {
        if (count == capacity)
        {
            int newCapacity = capacity * 2;
            T* newData = new T[newCapacity];
            for (int i = 0; i < count; i++)
                newData[i] = data[i];
            delete[] data;
            data = newData;
            capacity = newCapacity;
        }
        data[count] = value;
        count++;
    }

    void pop_back()
    {
        if (count > 0)
            count--;
    }

    void clear()
    {
        count = 0;
    }

    T& operator[](int i)
    {
        return data[i];
    }

    const T& operator[](int i) const
    {
        return data[i];
    }

    int size() const
    {
        return count;
    }
};

#endif