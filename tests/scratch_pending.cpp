#include "pending.h"
#include <iostream>
using namespace std;

void checkInt(const char* name, int got, int expected)
{
    cout << name << " = " << got << (got == expected ? "  ok" : "  FAIL") << "\n";
}
void checkBool(const char* name, bool got, bool expected)
{
    cout << name << " = " << (got ? 1 : 0) << (got == expected ? "  ok" : "  FAIL") << "\n";
}
int popId(Pending& p)
{
    PendingKey k;
    if (!p.pop(k)) return -1;
    return k.id;
}

int main()
{
    // 1. the provided scenario's three t=0 requests
    Pending a;
    a.push(1, 1, 0);
    a.push(2, 5, 0);
    a.push(3, 2, 0);
    checkInt("t0 first",  popId(a), 2);
    checkInt("t0 second", popId(a), 3);
    checkInt("t0 third",  popId(a), 1);
    checkBool("t0 empty", a.isEmpty(), true);

    // 2. tie-breaks: same urgency -> report time, then id
    Pending b;
    b.push(9, 5, 0);
    b.push(4, 5, 7);
    b.push(2, 5, 0);
    checkInt("tie id 2 first",  popId(b), 2);
    checkInt("tie id 9 second", popId(b), 9);
    checkInt("later report last", popId(b), 4);

    // 3. SET_URGENCY raises a request above another
    Pending c;
    c.push(21, 1, 49);
    c.push(30, 3, 88);
    c.onUrgencyChanged(21, 5);
    checkInt("raised 21 first", popId(c), 21);
    checkInt("then 30",         popId(c), 30);

    // 4. SET_URGENCY lowers a request below another
    Pending d;
    d.push(7, 5, 0);
    d.push(8, 3, 10);
    d.onUrgencyChanged(7, 1);
    checkInt("lowered 8 first", popId(d), 8);
    checkInt("then 7",          popId(d), 7);

    // 5. urgency change on a request NOT in the pool is harmless
    Pending e;
    e.push(1, 5, 0);
    e.onUrgencyChanged(99, 5);
    checkInt("size unchanged", e.size(), 1);
    checkInt("still id 1",     popId(e), 1);

    // 6. defer + requeue: a blocked request must not starve the others
    Pending f;
    f.push(1, 5, 0);
    f.push(2, 4, 0);
    f.push(3, 3, 0);
    checkInt("assign 1", popId(f), 1);
    PendingKey k;
    f.pop(k); f.defer(k);      // id 2 - no eligible robot
    f.pop(k); f.defer(k);      // id 3 - no eligible robot
    checkBool("pool empty mid-pass", f.isEmpty(), true);
    f.requeueDeferred();
    checkInt("requeued 2", popId(f), 2);
    checkInt("requeued 3", popId(f), 3);
    checkBool("empty after",  f.isEmpty(), true);
    f.requeueDeferred();       // second call must be a no-op
    checkBool("no duplicates", f.isEmpty(), true);

    // 7. remove
    Pending g;
    g.push(1, 5, 0);
    g.push(2, 4, 0);
    g.push(3, 3, 0);
    g.remove(2);
    checkInt("size after remove", g.size(), 2);
    checkInt("remove kept 1", popId(g), 1);
    checkInt("remove kept 3", popId(g), 3);

    // 8. pop on empty is safe
    Pending h;
    PendingKey unused;
    checkBool("pop empty returns false", h.pop(unused), false);
    checkInt("pop empty id sentinel", popId(h), -1);
    return 0;
}