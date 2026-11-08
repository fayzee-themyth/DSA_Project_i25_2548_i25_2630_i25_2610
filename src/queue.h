#ifndef QUEUE_H
#define QUEUE_H

// First-in, first-out queue stored in a fixed-size array.
// When the end of the array is reached, rear wraps around to the start,
// so freed spots are reused. This is called a circular queue.
template <typename T>
class Queue
{
private:
    T* data;
    int capacity;
    int front;   // index of the oldest item
    int rear;    // index of the newest item
    int count;   // how many items are stored

public:
    Queue(int size)
    {
        capacity = size;
        data = new T[capacity];
        front = 0;
        rear = -1;
        count = 0;
    }

    ~Queue()
    {
        delete[] data;
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isFull()
    {
        return count == capacity;
    }

    // Adds at the back. Returns false if the queue is full.
    bool enqueue(T value)
    {
        if (isFull())
            return false;

        rear = (rear + 1) % capacity;   // wrap to 0 at the end
        data[rear] = value;
        count++;
        return true;
    }

    // Removes from the front and stores it in out. Returns false if empty.
    bool dequeue(T& out)
    {
        if (isEmpty())
            return false;

        out = data[front];
        front = (front + 1) % capacity;
        count--;
        return true;
    }
};

#endif