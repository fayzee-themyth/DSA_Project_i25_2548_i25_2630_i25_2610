#include "sim_types.h"
#include "minheap.h"
#include <iostream>
using namespace std;

int main()
{
    MinHeap<PendingKey> h;
    h.push(PendingKey(1, 0, 1));   // urg 1, t0, id 1
    h.push(PendingKey(5, 0, 2));   // urg 5, t0, id 2
    h.push(PendingKey(2, 0, 3));   // urg 2, t0, id 3
    h.push(PendingKey(5, 0, 9));   // urg 5, t0, id 9 -> after id 2
    h.push(PendingKey(5, 7, 4));   // urg 5, t7, id 4 -> after both t0 urg-5 keys

    while (!h.isEmpty())
    {
        PendingKey k = h.pop();
        cout << "id=" << k.id << " urg=" << k.urgency << " t=" << k.reportTime << "\n";
    }

    Motion m;
    Counters c;
    cout << "nextLoc=" << m.nextLoc
         << " assignedRequest=" << m.assignedRequest
         << " completed=" << c.completed << "\n";

    cout << stateName(RS_TRAVELLING) << " | "
         << failReasonName(FR_NO_CAPABLE_ROBOT) << "\n";

    return 0;
}