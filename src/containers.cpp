#include <iostream>
#include "dynarray.h"
#include "minheap.h"
#include "queue.h"
using namespace std;

int main()
{
    DynArray<int> a;
    for (int i = 0; i < 10; i++)
        a.push_back(i * 10);
    cout << "size = " << a.size() << ", a[9] = " << a[9] << endl;

    MinHeap<int> h;
    h.push(42); h.push(7); h.push(19);
    h.push(3); h.push(88); h.push(1);
    cout << "pops:";
    while (!h.isEmpty())
        cout << " " << h.pop();
    cout << endl;

    h.push(50); h.push(10); h.push(30);
    cout << "top before = " << h.top() << endl;
    h.changeAt(0, 100);
    cout << "top after = " << h.top() << endl;

    Queue<int> q(3);
    q.enqueue(1); q.enqueue(2); q.enqueue(3);
    int x;
    q.dequeue(x);
    q.enqueue(4);
    cout << "queue:";
    while (q.dequeue(x))
        cout << " " << x;
    cout << endl;

    return 0;
}
