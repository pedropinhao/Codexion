*This project has been created as part of the 42 curriculum by psilva-p.*

# Codexion

Codexion is a C concurrency simulation in which software developers ("coders")
share USB dongles to access a quantum compiler. Each coder runs in its own
POSIX thread and must acquire the dongles on both sides before compiling. The
simulation models the competition for those resources, their cooldown period,
and the deadline by which each coder must compile again.

## Description

The program accepts a ring of coders and timing parameters. A coder repeatedly
compiles, debugs, and refactors. Compiling requires both adjacent dongles;
debugging and refactoring happen after the dongles have been released. The
simulation ends when every coder reaches the requested compile count or the
monitor detects a burnout.

Each dongle has a two-entry binary heap because it is shared by at most two
neighboring coders. The heap orders requests using the selected policy:

- **FIFO**: the lower arrival ticket is served first.
- **EDF**: the earlier burnout deadline (`last compile start + time to
  burnout`) is served first; coder ID breaks equal-deadline ties.

The two-entry heap is stored directly in each dongle; it is not dynamically
allocated. A single-coder run is handled separately because that coder has only
one dongle and cannot acquire a pair.

## Project structure

Source files and public headers are grouped by responsibility:

- `main.c`: application entry point and top-level simulation flow.
- `coder/`: coder setup and compile, debug, refactor, and routine behavior.
- `dongle/`: request queues, pair acquisition, ownership, cooldown, and waits.
- `heap/`: the FIFO/EDF priority queue implementation.
- `logging/`: synchronized state and burnout output.
- `monitor/`: deadline and completion checks.
- `parser/`: command-line parsing and configuration validation.
- `simulation/`: shared state, initialization, thread startup/join, and cleanup.
- `time/`: clock and stop-aware sleep helpers.

The matching interfaces live under `includes/`; `includes/types.h` defines
the data shared between modules. The execution flow starts in `main.c`, which
parses configuration, initializes the simulation, and starts the threads.
Coder and monitor threads wait at a startup gate until creation is complete.
Each coder then queues for both neighboring dongles, compiles only when its
request is first in both queues and both dongles are ready, and proceeds
through debug and refactor. The monitor stops the simulation on burnout or
completion, after which `main.c` joins threads and releases resources.

## Instructions

### Build

The project requires a C compiler and POSIX threads. Build the `codexion`
executable from the repository root:

```sh
make
```

The Makefile compiles with `cc`, `-Wall -Wextra -Werror`, and `-pthread`.

### Run

Provide all eight required arguments in this order:

```text
./codexion number_of_coders time_to_burnout time_to_compile \
time_to_debug time_to_refactor number_of_compiles_required \
dongle_cooldown fifo|edf
```

All numeric arguments must be unsigned decimal integers that fit in an `int`;
the number of coders must be greater than zero. The scheduler must be exactly
`fifo` or `edf`.

Example:

```sh
./codexion 5 800 100 100 100 3 10 edf
```

The program prints timestamped coder state changes to standard output. The
timestamps are milliseconds elapsed since the simulation start. The `make run`
and `make debug` targets are also available; pass arguments with `ARGS`, for
example:

```sh
make run ARGS="5 800 100 100 100 3 10 edf"
```

Use `make clean` to remove object files and `make fclean` to remove the object
files and executable.

## Blocking cases handled

- **Deadlock during pair acquisition:** when locking two distinct dongles, a
  coder locks them in a consistent address order. This prevents coders from
  acquiring the pair in opposing orders.
- **Competing requests:** each dongle's mutex protects its held state,
  cooldown timestamp, and request heap. A coder takes both dongles only when
  available and its request is at the head of both queues.
- **Fair ordering:** FIFO tickets preserve request arrival order. EDF orders
  by burnout deadline and then coder ID, making equal deadlines deterministic.
  The selected queue priority does not by itself make infeasible timing
  parameters feasible.
- **Cooldown:** releasing a dongle records the time when it becomes available
  again; acquisition checks both dongles' readiness times.
- **Burnout and completion:** a separate monitor checks coder deadlines and
  compile counts, then stops the simulation on burnout or completion. It polls
  at roughly 1 ms intervals; actual scheduling latency depends on the system.
- **Log interleaving:** a logging mutex serializes complete output lines.

## Thread synchronization mechanisms

- Each `t_dongle` has a `pthread_mutex_t` protecting the dongle's ownership,
  readiness time, and heap. Pair operations acquire the mutexes in the same
  order, so two coders cannot claim a shared dongle simultaneously.
- `t_sim.state_mutex` protects shared simulation state, including the stop
  flag, compile counters, last-compile times, and the FIFO ticket counter.
  Coders and the monitor use this mutex when reading or updating those values.
- `t_sim.log_mutex` protects timestamp calculation and output, preventing
  concurrent state messages from being mixed together.
- `t_sim.start_cond` holds coder and monitor threads until thread creation is
  complete; `state_mutex` protects the startup-gate predicate.
- The monitor is a separate thread. It reads coder state under `state_mutex`
  and sets the shared stop flag when a termination condition is reached.
- Each dongle's condition variable wakes waiters when its queue or ownership
  changes, and when the simulation stops. A waiting coder re-checks both queue
  heads and dongle states after every wake; notifications do not grant a
  dongle by themselves. If the head request is blocked only by cooldown, it
  waits until the dongle's absolute cooldown deadline.
- The monitor still polls coder deadlines at roughly 1 ms intervals. Coder
  threads use stop-aware sleeps for compile, debug, and refactor phases.

## Resources

- The project specification: [`docs/codexion_subject.pdf`](docs/codexion_subject.pdf).
- The POSIX threads reference: [The Open Group Base Specifications](https://pubs.opengroup.org/onlinepubs/9799919799/).
- Linux man-pages for [`pthread_create`](https://man7.org/linux/man-pages/man3/pthread_create.3.html),
  [`pthread_mutex_lock`](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html),
  and [`gettimeofday`](https://man7.org/linux/man-pages/man2/gettimeofday.2.html).
- [Binary heap](https://en.wikipedia.org/wiki/Binary_heap), for the priority
  queue structure used by FIFO and EDF arbitration.

AI was used sparingly as a peer-like discussion partner to talk through
approaches, project logic, and ideas, and for one advanced debugging session.
It was not used for other project tasks.