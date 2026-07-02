# Codexion

*Created as part of the 42 curriculum by **asylla**.*

## Description

**Codexion** is a real-time concurrent system simulation inspired by the classic *Dining Philosophers* problem.

The project models a system where multiple threads (**coders**) compete for a limited set of shared resources (**dongles**). To perform a compilation, a coder must acquire two dongles. The main challenge is coordinating access to these shared resources while preventing concurrency issues such as:

* **Deadlocks** – coders waiting indefinitely for resources
* **Starvation** (*burnout*) – coders being perpetually denied access to resources

The simulation also introduces additional constraints, including:

* Dongle cooldown periods
* Advanced scheduling strategies (**FIFO** and **EDF**)
* Real-time resource management
* Thread synchronization using mutexes

---

## Instructions

The project is written in **C** and uses the **POSIX Threads (`pthread`)** library.

| Command       | Description                            |
| ------------- | -------------------------------------- |
| `make`        | Build the `codexion` executable        |
| `make clean`  | Remove object files                    |
| `make fclean` | Remove object files and the executable |
| `make re`     | Rebuild the entire project             |

---

## Usage

Run the program with the following required arguments:

```bash
./codexion <num_coders> <burnout_ms> <compile_ms> <debug_ms> <refactor_ms> <num_compiles> <cooldown_ms> <scheduler>
```
### Examples

## The survival Test

All coders should complete their compilations and the program should exit
  * Command: ./codexion 5 800 200 200 200 7 0 fifo
  * Expected Result: Everyone finished 7 compiles. No one dies

## The "Loneliest Coder" (Edge Case)

In Codexion, you need 2 dongles. If there is only 1 coder, there is only 1 dongle

  * Command: ./codexion 1 800 200 200 200 5 0 fifo
  * Expected Result: The coder waits, cannot compile, and burns out at 800ms.

## Memory Leak check

Running with no compilation limit to check for long-term stability and memory leak

  * Command: valgrind --leak-check=full ./codexion 100 800 100 100 100 0 0 fifo
  * Expected Result: No memory leak upon manual termination

### Arguments

| Argument       | Description                                                      |
| -------------- | ---------------------------------------------------------------- |
| `num_coders`   | Number of coder threads                                          |
| `burnout_ms`   | Maximum time a coder can go without compiling before burning out |
| `compile_ms`   | Time spent compiling                                             |
| `debug_ms`     | Time spent debugging                                             |
| `refactor_ms`  | Time spent refactoring                                           |
| `num_compiles` | Number of compilations each coder must complete                  |
| `cooldown_ms`  | Cooldown period for dongles after use                            |
| `scheduler`    | Scheduling algorithm (`FIFO` or `EDF`)                           |

---

## Resources

* Dining Philosophers Problem
  https://www.youtube.com/watch?v=zOpzGHwJ3MU&t=740s

* Introduction to Threads
  https://www.youtube.com/watch?v=mvZKu0DfFLQ&t=810s

* Mutexes with Pthreads
  https://www.youtube.com/watch?v=raLCgPK-Igc

## Blocking Cases Handled

### Deadlock Prevention
  Resource Ordering: Coders are instructed to pick up low-indexed dongle first

### Starvation Prevention
  Starvation (Burnout) is get prevented by the chosen Scheduler:
  Fifo: ensures coders are served in the order they requested recourses
  Edf: The coder closest to their burnout get resource priority

### Precise Burnout Detection
  Monitor Thread tracks the time elapsed since each coder's last compilation

### Cooldown Handling
  After a dongle is released, it enters a "locked" state for cooldown_ms

### Log Serializatiom
  To prevent interleaved output, all console output is wrapped in a Logging Mutext


## Thread Synchronization Mechanisms

### Premitives Used
* pthread_metex_t: Used to protect:
  * Dongles: Each individual dongle is a mutex to prevent simultaneous usage.
  * Logging: Mute for printf serialization

## Coordination & Race condition Prevention
  * The Monitoring Pattern: A separated thread that acts as an observer, locking the state mutextes of each coder to check for their "health". By locking the mutex before reading the timestamp, we prevent a race condition where a coder might update their "last_compile" time exactly whem the monitor is reading it

  * Thread-Safe Communication: Communication between coders and monitor is achieved through a shared status
