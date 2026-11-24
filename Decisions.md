## D3 — Route storage (P3, 16 Nov 2026)

DECISION: one Queue<int> per robot, allocated on the heap at init,
owned by Simulation in a DynArray<Queue<int>*> indexed by (robotId - 1).
Capacity = locvec.size() + 1. Motion state holds only plain ints.

WHY NOT Queue-by-value in a DynArray:
  queue.h has no default constructor; DynArray<T> does new T[capacity],
  which default-constructs -> compile error. It also has no copy ctor /
  operator=, so any copy would share the data pointer -> double free.

WHY NOT array + cursor (DynArray<int> + head index):
  It works and is safe now that DynArray deep-copies, but the design
  promised Queue<T> for routes. Kept as the documented fallback.

OWNERSHIP RULE: Simulation allocates each Queue once at init and deletes
each once at teardown. Nothing else ever deletes a route pointer.
Motion is plain ints, so copying/growing DynArray<Motion> is always safe.

NO-PEEK WORKAROUND: dequeue at edge START into Motion.nextLoc; the queue
then holds only hops beyond the edge being travelled. Reroute = drain the
queue, then refill from a fresh pathTo. No new Queue API needed.

CAPACITY JUSTIFICATION: all edge costs are positive, so a shortest path
never repeats a location -> at most V-1 hops. V+1 gives slack and scales
with the input file (56 -> 57, stress 100+ -> 101+).

ADJACENCY: Environment::build() fills Location.edges from convec. Owner: P1 (Saqib).## D3 — Route storage (P3, 16 Nov 2026)

DECISION: one Queue<int> per robot, allocated on the heap at init,
owned by Simulation in a DynArray<Queue<int>*> indexed by (robotId - 1).
Capacity = locvec.size() + 1. Motion state holds only plain ints.

WHY NOT Queue-by-value in a DynArray:
  queue.h has no default constructor; DynArray<T> does new T[capacity],
  which default-constructs -> compile error. It also has no copy ctor /
  operator=, so any copy would share the data pointer -> double free.

WHY NOT array + cursor (DynArray<int> + head index):
  It works and is safe now that DynArray deep-copies, but the design
  promised Queue<T> for routes. Kept as the documented fallback.

OWNERSHIP RULE: Simulation allocates each Queue once at init and deletes
each once at teardown. Nothing else ever deletes a route pointer.
Motion is plain ints, so copying/growing DynArray<Motion> is always safe.

NO-PEEK WORKAROUND: dequeue at edge START into Motion.nextLoc; the queue
then holds only hops beyond the edge being travelled. Reroute = drain the
queue, then refill from a fresh pathTo. No new Queue API needed.

CAPACITY JUSTIFICATION: all edge costs are positive, so a shortest path
never repeats a location -> at most V-1 hops. V+1 gives slack and scales
with the input file (56 -> 57, stress 100+ -> 101+).

ADJACENCY: Environment::build() fills Location.edges from convec. Owner: P1 (Saqib).