#ifndef MINHEAP_H
#define MINHEAP_H

#include <iostream>
#include "dynarray.h"
using namespace std;

// Min-heap of items T. Every T must have:
//   - an int field 'id' (unique, non-negative)
//   - operator<, where a < b means a comes out first
//
// pos[id] is the index of that item in items, or -1 if it is not in the heap.
// Because of pos[], updateKey(id) and removeId(id) can find the item directly.
template <typename T>
class MinHeap
{
private:
    DynArray<T> items;
    DynArray<int> pos;

    void setPos(int id, int index)
    {
        while (pos.size() <= id)
            pos.push_back(-1);
        pos[id] = index;
    }

    // Returns the index of id in the heap, or -1.
    int getPos(int id)
    {
        if (id < 0 || id >= pos.size())
            return -1;
        return pos[id];
    }

    void swapItems(int i, int j)
    {
        T temp = items[i];
        items[i] = items[j];
        items[j] = temp;
        setPos(items[i].id, i);
        setPos(items[j].id, j);
    }

    // Moves the item at i up while it is smaller than its parent.
    // Returns its final index.
    int siftUp(int i)
    {
        while (i > 0)
        {
            int parent = (i - 1) / 2;
            if (!(items[i] < items[parent]))
                break;
            swapItems(i, parent);
            i = parent;
        }
        return i;
    }

    // Moves the item at i down while a child is smaller than it.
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

    // True if an item with this id is in the heap.
    bool contains(int id)
    {
        return getPos(id) != -1;
    }

    // Returns the smallest item. Returns T() and prints a message if empty.
    T top()
    {
        if (isEmpty())
        {
            cout << "MinHeap error: top() on empty heap" << endl;
            return T();
        }
        return items[0];
    }

    // O(log n)
    void push(T value)
    {
        items.push_back(value);
        int last = items.size() - 1;
        setPos(value.id, last);
        siftUp(last);
    }

    // Removes and returns the smallest item. Returns T() and prints a message if empty.
    // O(log n)
    T pop()
    {
        if (isEmpty())
        {
            cout << "MinHeap error: pop() on empty heap" << endl;
            return T();
        }

        T result = items[0];
        int last = items.size() - 1;

        swapItems(0, last);         // the top goes to the end
        setPos(result.id, -1);      // it is no longer in the heap
        items.pop_back();

        if (!isEmpty())
            siftDown(0);

        return result;
    }

    // Replaces the item whose id is 'id' with 'value' and restores heap order.
    // Does nothing if the id is not in the heap. O(log n).
    // value.id must equal id.
    void updateKey(int id, T value)
    {
        int i = getPos(id);
        if (i == -1)
            return;

        items[i] = value;
        int finalIndex = siftUp(i);
        siftDown(finalIndex);
    }

    // Removes the item with this id from anywhere in the heap.
    // Returns false if it was not there. O(log n).
    bool removeId(int id)
    {
        int i = getPos(id);
        if (i == -1)
            return false;

        int last = items.size() - 1;
        swapItems(i, last);         // move it to the end
        setPos(id, -1);
        items.pop_back();

        if (i < items.size())       // the moved item may need to go up or down
        {
            int finalIndex = siftUp(i);
            siftDown(finalIndex);
        }
        return true;
    }
};

#endif