#ifndef DYNARRAY_H
#define DYNARRAY_H

// A growable array: a simple version of std::vector (which we are not allowed to use).
template <typename T>
class DynArray
{
private:
    T* data;        // pointer to the memory block
    int count;      // how many items are stored
    int capacity;   // how many items fit right now

public:
    DynArray()
    {
        capacity = 4;
        count = 0;
        data = new T[capacity];
    }

    ~DynArray()
    {
        delete[] data;          // give the memory back
    }

    void push_back(T value)
    {
        if (count == capacity)
        {
            // Full: make an array twice as big and copy everything over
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

    // Lets us write a[i] just like a normal array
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