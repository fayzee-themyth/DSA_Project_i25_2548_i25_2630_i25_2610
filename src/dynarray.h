#ifndef DYNARRAY_H
#define DYNARRAY_H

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

    ~DynArray()
    {
        delete[] data;
    }

    // Deep copy constructor (rule of three) — INSIDE the class
    DynArray(const DynArray& o)
    {
        capacity = o.capacity;
        count = o.count;
        data = new T[capacity];
        for (int i = 0; i < count; i++)
            data[i] = o.data[i];
    }

    // Deep copy assignment 
    DynArray& operator=(const DynArray& o)
    {
        if (this == &o) return *this;   // 1. self-assignment guard: a = a must not delete its own data
        delete[] data;                  // 2. free OUR old buffer
        capacity = o.capacity;          // 3. copy the other's layout
        count = o.count;
        data = new T[capacity];         // 4. fresh memory — this is what kills the double-free
        for (int i = 0; i < count; i++)
            data[i] = o.data[i];
        return *this;                   // 5. enables chained a = b = c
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

    T& operator[](int i)
    {
        return data[i];
    }

    int size()
    {
        return count;
    }
};   

#endif