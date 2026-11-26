#ifndef QUEUE_H
#define QUEUE_H

template <typename T>
class Queue
{
private:
    T *data;
    int capacity;
    int front;
    int rear;
    int count;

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

    bool enqueue(T value)
    {
        if (isFull())
            return false;

        rear = (rear + 1) % capacity;
        data[rear] = value;
        count++;
        return true;
    }

    bool dequeue(T &out)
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
