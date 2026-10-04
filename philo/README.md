*This project has been created as part of the 42 curriculum by miflury.*

# Philosophers

## Description

`philo` is an implementation of the classic Dining Philosophers problem, completed as part of the 42 curriculum. The program models philosophers sitting around a table with one fork between each pair of philosophers. Each philosopher repeatedly takes the required forks, eats, sleeps, and thinks.

The main goal of the project is to learn how to create and coordinate POSIX threads while avoiding data races and keeping shared output consistent. Forks and shared state are protected with mutexes, and a monitoring routine detects when a philosopher has not eaten within the allowed time. The simulation can also stop after every philosopher has eaten a required number of meals.

The project is written in C and uses:

- POSIX threads (`pthread`);
- mutexes for fork ownership, output, and meal-time updates;
- millisecond timestamps based on `gettimeofday`;
- a dedicated death monitor;
- synchronized, colorized status messages.

## Instructions

### Requirements

The project requires a C compiler, `make`, and POSIX thread support. It is intended for a Unix-like environment such as Linux or macOS.

### Compilation

From the repository root:

```sh
cd philo
make
```

This creates the `philo` executable. Available Makefile targets are:

```sh
make        # Compile the project
make clean  # Remove object files
make fclean # Remove object files and the executable
make re     # Rebuild from scratch
```

### Execution

Run the program from the `philo` directory with four or five arguments:

```text
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

All time values are expressed in milliseconds.

| Argument | Meaning |
| --- | --- |
| `number_of_philosophers` | Number of philosophers and forks. The value must be between 1 and 200. |
| `time_to_die` | Maximum time a philosopher can go without starting a meal. |
| `time_to_eat` | Time spent eating while holding both forks. |
| `time_to_sleep` | Time spent sleeping after eating. |
| `number_of_times_each_philosopher_must_eat` | Optional meal target. The simulation stops when every philosopher reaches it. |

For example:

```sh
./philo 5 800 200 200
./philo 5 800 200 200 3
```

The program prints timestamps, philosopher identifiers, and actions such as taking a fork, eating, sleeping, thinking, and dying. Invalid or non-numeric arguments are rejected.

## Project structure

```text
philo/
├── includes/
│   └── philosophers.h   # Shared structures, constants, and declarations
├── src/
│   ├── main.c           # Argument handling and program entry point
│   ├── init_utils.c     # Time, mutex, and philosopher initialization
│   ├── thread.c         # Thread routines and simulation lifecycle
│   ├── utils1.c         # Input parsing and rule initialization
│   ├── utils2.c         # Sleeping, output, and validation helpers
│   └── utils3.c         # Death monitoring and error handling
└── Makefile
```

## Resources

- [The 42 Philosophers subject](https://cdn.intra.42.fr/pdf/pdf/41388/en.subject.pdf) — project requirements and constraints.
- [POSIX Threads (pthreads)](https://man7.org/linux/man-pages/man7/pthreads.7.html) — overview of the thread API.
- [`pthread_mutex_lock(3)`](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html) — mutex locking semantics.
- [`gettimeofday(2)`](https://man7.org/linux/man-pages/man2/gettimeofday.2.html) — timestamp source used by the simulation.
- [Dining philosophers problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem) — background on the concurrency problem.

### AI usage

AI was used to help on the readme.md.
