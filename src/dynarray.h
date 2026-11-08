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
