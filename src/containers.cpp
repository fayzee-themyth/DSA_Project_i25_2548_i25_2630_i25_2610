#include <iostream>
#include "dynarray.h"
#include "minheap.h"
#include "queue.h"
using namespace std;

int main()
{
    // DynArray: grows past its starting size of 4
    DynArray<int> a;
    for (int i = 0; i < 10; i++)
        a.push_back(i * 10);
    cout << "size = " << a.size() << ", a[9] = " << a[9] << endl;
    // expected: size = 10, a[9] = 90

    // MinHeap: pops come out smallest first
    MinHeap<int> h;
    h.push(42); h.push(7); h.push(19);
    h.push(3); h.push(88); h.push(1);
    cout << "pops:";
    while (!h.isEmpty())
        cout << " " << h.pop();
    cout << endl;
    // expected: pops: 1 3 7 19 42 88

    // MinHeap changeAt
    h.push(50); h.push(10); h.push(30);
    cout << "top before = " << h.top() << endl;   // 10
    h.changeAt(0, 100);                           // 10 becomes 100
    cout << "top after = " << h.top() << endl;    // 30
    // expected: top before = 10, top after = 30

    // Queue: wrap-around
    Queue<int> q(3);
    q.enqueue(1); q.enqueue(2); q.enqueue(3);
    int x;
    q.dequeue(x);        // removes 1, frees slot 0
    q.enqueue(4);        // rear wraps to slot 0
    cout << "queue:";
    while (q.dequeue(x))
        cout << " " << x;
    cout << endl;
    // expected: queue: 2 3 4

    return 0;
}