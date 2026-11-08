#ifndef MINHEAP_H
#define MINHEAP_H

#include "dynarray.h"

// Min-heap: the smallest item is always at index 0 (the top).
// Items are compared with the < operator.
// The heap is stored in a DynArray, where item i has children 2i+1 and 2i+2.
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

    // Moves the item at index i down until it is smaller than its children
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
                break;              // already in place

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

    // Returns the smallest item. Check isEmpty() first.
    T top()
    {
        return items[0];
    }

    void push(T value)
    {
        items.push_back(value);

        // Move the new item up while it is smaller than its parent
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

    // Removes and returns the smallest item. Check isEmpty() first.
    T pop()
    {
        T result = items[0];
        int last = items.size() - 1;

        items[0] = items[last];     // move the last item to the top
        items.pop_back();

        if (!isEmpty())
            siftDown(0);

        return result;
    }

    // Replaces the item at index i, then restores the heap order.
    // Used when a pending request's urgency changes.
    void changeAt(int i, T value)
    {
        items[i] = value;

        // Simple approach: fix every parent from the bottom up
        int n = items.size();
        for (int k = n / 2 - 1; k >= 0; k--)
            siftDown(k);
    }
};

#endif