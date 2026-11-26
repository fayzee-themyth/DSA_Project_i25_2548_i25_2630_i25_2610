# Architectural Decisions Log

## D1 — Single search rooted at the request & travel-order `prev` (P1/P3)

DECISION: During assignment, run `Environment::distancesFrom(requestLoc, dist, prev)`
once per examined request rather than once per candidate robot. Root charger route
rebuilds at the target charger as well.

WHY:
  All connections are undirected, so `cost(robot -> target) == cost(target -> robot)`.
  One search gives every robot's shortest distance in `dist[robotLoc]` and removes a
  factor of R from candidate evaluation. Because the search is rooted at the destination,
  `prev[u]` already points one hop closer to the destination — `pathTo(robotLoc, prev, path)`
  yields the exact travel order `robotLoc -> ... -> target` without path reversal.

---

## D2 — Authoritative state mirror in `Motion.state` + `offline[]` (P3)

DECISION: `Simulation` tracks operational state in `Motion.state` (`RS_AVAILABLE`..`RS_UNAVAILABLE`)
plus `offline[]`, and syncs `robvec[ri].state(newState)` best-effort.

WHY:
  `Robot` stores six state booleans and supports `state(int)`, but exposes no `getState()`
  query. Keeping `Motion.state` authoritative lets `Simulation` log exact `old -> new`
  transitions (`SimLog::robotState`) and support `Available -> Returning` during idle
  top-up without mutating P2's `Robot` public interface.

---

## D3 — Route storage (P3, 16 Nov 2026)

DECISION: one `Queue<int>` per robot, allocated on the heap at init,
owned by `Simulation` in a `DynArray<Queue<int>*>` indexed by `(robotId - 1)`.
Capacity = `locvec.size() + 1`. `Motion` state holds only plain ints.

WHY NOT Queue-by-value in a DynArray:
  `queue.h` has no default constructor; `DynArray<T>` does `new T[capacity]`,
  which default-constructs -> compile error. It also has no copy ctor /
  `operator=`, so any copy would share the data pointer -> double free.

WHY NOT array + cursor (`DynArray<int>` + head index):
  It works and is safe now that `DynArray` deep-copies, but the design
  promised `Queue<T>` for routes. Kept as the documented alternative.

OWNERSHIP RULE: `Simulation` allocates each `Queue` once at init and deletes
each once at teardown. Nothing else ever deletes a route pointer.
`Motion` is plain ints, so copying/growing `DynArray<Motion>` is always safe.

NO-PEEK WORKAROUND: dequeue at edge START into `Motion.nextLoc`; the queue
then holds only hops beyond the edge being travelled. Reroute = drain the
queue, then refill from a fresh `pathTo`. No new `Queue` API needed.

CAPACITY JUSTIFICATION: all edge costs are positive, so a shortest path
never repeats a location -> at most V-1 hops. V+1 gives slack and scales
with the input file (56 -> 57, stress 100+ -> 101+).

ADJACENCY: `Environment::build()` fills `Location.edges` from `convec`. Owner: P1 (Saqib).

---

## D4 — `PendingKey` value copies + immediate rebuild + `REQ_PENDING` guard (P3)

DECISION: Store lightweight `PendingKey(urgency, reportTime, id)` copies in
`MinHeap<PendingKey>`. On `SET_URGENCY` or `remove`, drain and refill the heap
(`O(n log n)`). On pop, verify `reqvec[id - 1].getState() == REQ_PENDING`.

WHY:
  `MinHeap<T>` encapsulates its internal array swaps without maintaining an external
  `heapPos[]` index. Value keys avoid dangling pointers, immediate rebuild on
  `SET_URGENCY` keeps heap priority exact, and the `REQ_PENDING` check guards against
  any stale entry.

---

## D5 — Battery reserve, idle top-up, and battery-0 at charger (P3)

DECISION:
  1. Require `battery >= (tripCost + chargerCost) * bpc + duration * bpw` before assignment.
  2. Set `wantCharge[j] = true` whenever an idle capable robot can reach a request but fails
     the reserve check, sending it to the nearest working charger in phase 5 (`Available -> Returning`).
  3. If a robot reaches 0 battery at the exact step it arrives at a working `CHARGING`
     location, transition it to `Recharging` there instead of marking it `Unavailable`.

WHY:
  The reserve rule prevents mid-mission stranding; idle top-up prevents post-mission
  stranding where a robot sits above 20% battery yet below every mission's reserve;
  and recharging on arrival at 0 battery matches the tight equality case of the reserve
  formula where a robot reaches the charger with zero spare energy.
