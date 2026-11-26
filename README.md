# AI Rescue Robots — Autonomous Disaster-Response Simulation
Data Structures Lab, Fall 2026 (DS/AI) — FAST NUCES Islamabad
Team: Faseeh ur Rehman (i25_2548), Saqib Ehsaan (i25_2630), Muhammad Maaz (i25_2610)

## Build
Requires g++ with C++11. No STL containers, no enums, no external libraries.

    g++ -std=c++11 -Isrc src/*.cpp -o rescue

Generator (separate program):

    g++ -std=c++11 tools/gen_scenario.cpp -o gen_scenario

## Run

    ./rescue data/scenario_provided.txt          # run all, write log.txt, print statistics
    ./rescue data/scenario_provided.txt debug    # also dump final robot/request/environment state
    ./rescue data/scenario_provided.txt step     # interactive, one time step at a time

Interactive commands: `<Enter>` = advance one step, `a` = run to completion,
`r` = robots, `q` = requests, `e` = environment, `x` = quit.

## Input format
Plain text. `#` lines and blank lines are ignored. Each section is
`KEYWORD count` followed by exactly `count` records. File ends with `END`.

    SCENARIO <name>
    PARAM max_steps|speed|battery_per_cost_unit|battery_per_work_step|recharge_per_step <value>
    LOCATIONS n        id name type          (JUNCTION BUILDING HOSPITAL DEPOT CHARGING COMMAND)
    CONNECTIONS n      id a b cost status    (OPEN|BLOCKED, undirected)
    ROBOTS n           id start_location capability max_battery initial_battery
    REQUESTS n         id report_time location category urgency duration_steps
    EVENTS n           time TYPE arg1 [arg2]
    END

Event types: `BLOCK`/`UNBLOCK` (connection id), `STATION_DOWN`/`STATION_UP`
(location id), `SET_URGENCY` (request id, new urgency), `ROBOT_OFFLINE`/`ROBOT_ONLINE` (robot id).
IDs must be contiguous `1..n` in each section. Records sharing a time step keep file order.
The provided `scenario_provided.txt` runs unchanged.

## Output format
`log.txt`, one structured line per change:

    [t=35] EVENT BLOCK conn=3
    [t=35] REQUEST 12 PENDING -> ASSIGNED robot=3
    [t=35] ROBOT 3 Available -> Travelling
    [t=36] ROBOT 3 MOVE 4 -> 7 battery=82
    [t=36] ROBOT 3 REROUTE new_cost=14
    [t=40] REQUEST 12 COMPLETED
    [t=41] REQUEST 20 FAILED reason=no_capable_robot

Documented extensions in the same style: `REQUEST n REPORTED loc= cat= urgency=`,
`REQUEST n ASSIGNED -> IN_PROGRESS`, `REQUEST n ASSIGNED -> PENDING released_by_robot=`,
`ROBOT n WAIT loc= no_route`, `ROBOT n RECHARGE battery=`.
Final statistics are printed to stdout.

## Documented rules
**Step order:** events → new requests → assignment → movement → work/recharge → counters.
Robots are always processed in ID order. No randomness. Same input ⇒ identical log.

**Pending priority:** urgency high→low, then report time early→late, then lower request id.
Implemented as a binary min-heap of `PendingKey` (total order ⇒ deterministic).
`SET_URGENCY` re-orders by rebuild, O(n log n) — documented fallback for position tracking.

**Robot choice:** one Dijkstra per examined request, rooted at the *request* location
(roads are undirected, so one search gives every robot's cost and route).
Eligible = online + Available + capable (GENERAL serves any category) + battery reserve.
Lowest route cost wins; ties go to the lower robot ID.

**Battery reserve:** assign only if
`battery >= (tripCost + chargerCost) * battery_per_cost_unit + duration * battery_per_work_step`.
`chargerCost` = cheapest working charger from the request location; **0 if none reachable**.

**FAILED — only three permanent cases:**
| Rule | Condition | Checked |
|---|---|---|
| F1 `no_capable_robot` | no robot in the fleet can serve the category | at report step |
| F2 `energy_infeasible` | impossible even with all roads open, full battery, best charger | at report step |
| F3 `unreachable` | unreachable now **and** `step > lastUnblockTime` | each examination |

Everything else waits in PENDING. Requests unresolved at the end are **remaining**, not failed.

**Movement:** `speed` = cost units per step. A robot finishes its current edge before
reacting to a new block, then reroutes at the next location. No route ⇒ wait and release
the request. Offline mid-edge ⇒ snap back to the last location left. Battery 0 ⇒ Unavailable
(unless it reaches a working charging station on that step, in which case it recharges).

**Charging:** after a job, battery < 20% of max ⇒ travel to the nearest working charger and
recharge `recharge_per_step` per step. Station goes down mid-charge ⇒ stop and look again.

**Termination:** `max_steps`, or earlier when no request is open and no future request/event remains.

## Documented deviations & limitations
- `Robot` exposes no `getState()`, so `Simulation` keeps an authoritative state mirror in
  `Motion.state` and an `offline[]` flag, syncing the `Robot` model best-effort. Capability
  matching uses `sim_rules::capabilityMatches`.
- **Idle top-up (extension):** a robot rejected purely by the battery reserve, or idle below
  20%, goes to a charger. Without this the reserve can strand a robot permanently.
  `Simulation::setState` does not enforce a strict transition table, allowing `Available -> Returning`
  for idle top-up trips.
- Loader uses `std::string`/`stringstream` for text tokenising; all core data structures
  (`DynArray`, `Queue`, `MinHeap`) are hand-written and all type/state codes are `const int`.
- The loader reports syntactic and referential errors with line numbers and aborts;
  `validate.cpp` then checks cross-record semantics before simulation begins.

## Layout
    src/      dynarray.h queue.h minheap.h type.* loader.* validate.* robot.*
              request.* environment.* sim_types.* sim_rules.* pending.*
              simlog.h simulation.* main.cpp
    tools/    gen_scenario.cpp
    data/     scenario_provided.txt, scenario_1..5_*.txt, scenario_stress*.txt, ...
    tests/    run_all.ps1, scratch_env.cpp, scratch_pending.cpp, scratch_rules.cpp
    output/   log_provided.txt, stats_provided.txt, log_stress.txt, stats_stress.txt