*This project has been created as part of the 42 curriculum by austimen.*

# Codexion

## Description

Codexion is a multithreaded C project.

The simulation consists of multiple coders sitting around a table. Each coder needs two shared dongles to perform their work. A coder goes through three phases:

1. Compiling
2. Debugging
3. Refactoring

Each coder is represented by a separate thread, and each dongle is protected by a mutex.

The goal is to manage access to shared resources safely while handling concurrency issues such as deadlocks, starvation, and race conditions.

The project implements two scheduling algorithms:

- **FIFO (First In, First Out):** The oldest request that can acquire both dongles is handled first. An older request blocked by an occupied dongle does not prevent independent coders from running.
- **EDF (Earliest Deadline First):** Requests with the closest burnout deadline receive priority.

## Instructions

### Requirements

- GCC or another C compiler
- Make
- POSIX threads (pthreads)

### Compilation

Clone the repository and enter the project directory:

```bash
git clone <repository-url>
cd codexion
make
```

### Execution

Run the program using:

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

Arguments:

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coder threads |
| `time_to_burnout` | Maximum time without starting a compilation |
| `time_to_compile` | Compilation duration |
| `time_to_debug` | Debugging duration |
| `time_to_refactor` | Refactoring duration |
| `number_of_compiles_required` | Required successful compilations per coder |
| `dongle_cooldown` | Time a dongle remains unavailable after release |
| `scheduler` | `fifo` or `edf` |

All time values are specified in milliseconds.

Example:

```bash
./codexion 5 800 200 200 200 3 50 edf
```

This starts a simulation with five coders, an 800 ms burnout limit, three required compilations per coder, a 50 ms dongle cooldown, and EDF scheduling.

## Blocking cases handled

### Deadlock prevention

A deadlock can occur when multiple coders hold one dongle while waiting for another.

To prevent this, dongles are always locked in ascending order of their IDs. This removes circular waiting and prevents the circular-wait condition of the Coffman conditions.

For a single coder, the only available dongle is locked once.

### Starvation prevention

FIFO scheduling gives priority to the oldest request whose two dongles are available. A blocked request may be bypassed so free dongles can be used by independent coders; once it becomes eligible, its original queue position is preserved.

EDF scheduling prioritizes the coder with the earliest burnout deadline. Requests with equal deadlines are ordered by their queue arrival order.

### Cooldown handling

After a coder releases their dongles, they remain unavailable until their cooldown period expires.

Each dongle stores an `available_at` timestamp. The scheduler periodically checks these timestamps and makes dongles available again when their cooldown ends.

### Precise burnout detection

Each coder has a burnout deadline based on the start of their most recent compilation.

The monitor thread periodically checks whether any unfinished coder has exceeded their burnout limit. Time measurements use `CLOCK_MONOTONIC` to avoid problems caused by system clock changes.

### Log serialization

All status messages are protected by a logging mutex. This prevents multiple threads from writing messages simultaneously and keeps the output readable.

## Thread synchronization mechanisms

### `pthread_mutex_t`

Mutexes protect shared resources and prevent simultaneous modifications.

They are used for:

- **Dongles:** Preventing multiple coders from acquiring the same dongle.
- **Logging:** Ensuring that only one thread writes a status message at a time.
- **Simulation state:** Protecting shared values such as burnout timestamps, completion counts, and the stopped state.
- **Request queue:** Protecting the pending-request array and request-granting process.

### `pthread_cond_t`

Condition variables allow coder threads to wait until the scheduler grants their requests.

Instead of continuously checking whether dongles are available, a coder waits using `pthread_cond_wait()`. When the scheduler grants a request or the simulation stops, it broadcasts a notification using `pthread_cond_broadcast()`.

The waiting thread checks its request state again after waking up.

### Custom event implementation

The request-granting mechanism uses a shared `request_granted` flag for each coder, combined with the queue condition variable.

The scheduler sets the flag when both required dongles have been reserved. The coder thread wakes up and checks the flag before proceeding.

This provides thread-safe communication between coder threads and the scheduler.

### Race condition prevention

Shared variables are accessed under their corresponding mutexes.

For example, when a coder starts compiling, its `last_compile_start` timestamp is updated while holding the simulation state mutex. The monitor uses the same mutex when reading that timestamp.

This prevents the monitor from reading the value while another thread is modifying it.

Similarly, request states and array operations are protected by the queue mutex, ensuring that concurrent requests cannot corrupt the scheduler's data structures.

## Resources

### Documentation and references

- [POSIX Threads (pthreads)](https://man7.org/linux/man-pages/man7/pthreads.7.html)
- [pthread_mutex_lock](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html)
- [pthread_cond_wait](https://man7.org/linux/man-pages/man3/pthread_cond_wait.3p.html)

### AI usage

AI tools were used as a learning and development aid during this project.

They helped with:
- Understanding pthreads, mutexes, condition variables, and thread synchronization.
- Understanding deadlocks, race conditions, and starvation.
- Reviewing code snippets and identifying potential concurrency issues.
- Understanding request queues and their use in FIFO and EDF scheduling.
- Improving project documentation.
