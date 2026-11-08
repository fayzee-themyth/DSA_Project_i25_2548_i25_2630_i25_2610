#ifndef MINHEAP_H
#define MINHEAP_H

#include "dynarray.h"

template <typename T>
class MinHeap
{
private:
    DynArray<T> items;

    void swapItems(int i, int j)
    {
        T temp = items[i];
        items[i] = items[j];
        items[j] = temp;
    }

    void siftDown(int i)
    {
        int n = items.size();
        while (true)
        {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < n && items[left] < items[smallest])
                smallest = left;
            if (right < n && items[right] < items[smallest])
                smallest = right;

            if (smallest == i)
                break;

            swapItems(i, smallest);
            i = smallest;
        }
    }

public:
    bool isEmpty()
    {
        return items.size() == 0;
    }

    int size()
    {
        return items.size();
    }

    T top()
    {
        return items[0];
    }

    void push(T value)
    {
        items.push_back(value);

        int i = items.size() - 1;
        while (i > 0)
        {
            int parent = (i - 1) / 2;
            if (!(items[i] < items[parent]))
                break;
            swapItems(i, parent);
            i = parent;
        }
    }

    T pop()
    {
        T result = items[0];
        int last = items.size() - 1;

        items[0] = items[last];
        items.pop_back();

        if (!isEmpty())
            siftDown(0);

        return result;
    }

    void changeAt(int i, T value)
    {
        items[i] = value;

        int n = items.size();
        for (int k = n / 2 - 1; k >= 0; k--)
            siftDown(k);
    }
};

#endif
