# Philosophers 🍝

A simulation of the classic [Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem) — a concurrency exercise where philosophers sit at a round table, alternate between eating, sleeping, and thinking, and share forks with their neighbours. The challenge: nobody starves, and nobody deadlocks. To make it a bit more playful for myself, I wrapped it into a hotel theme.

Made as part of the 42 curriculum.


## Build

```bash
make        # builds the project
make clean  # removes object files
make fclean # removes object files and binary
make re     # rebuilds from scratch
```

## Run

```bash
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [times_to_eat]
```

All times are in milliseconds. The last argument is optional — if provided, the simulation stops once every philosopher has eaten that many times.

```bash
./philo 5 800 200 200        # 5 philosophers, no meal limit
./philo 5 800 200 200 7      # stops after each philosopher eats 7 times
```


## How it works

Each philosopher runs in its own thread. A mutex acts as a fork — philosophers must hold both their left and right fork to eat.

**The concierge** (`concierge_room`) runs on the main thread and monitors the simulation: it checks whether any philosopher has gone too long without eating, and whether everyone has eaten enough if a meal limit was set. When either condition is met, it sets a `stop_flag` that all threads check before continuing.

**Fork ordering** (`eating`) assigns fork pickup order based on philosopher ID — even and odd philosophers pick up forks in opposite order. This prevents circular waiting and deadlock.

**Staggered start** — odd-indexed philosophers wait for half of `time_to_eat` before their first move, giving even philosophers a head start and reducing contention at launch.

**Thinking delay** (`thinking`) — for an odd number of philosophers (which can't pair up evenly), a calculated delay is inserted after sleeping to keep philosophers from racing each other to the forks.

**Precision sleeping** (`tardis`) — instead of a single `usleep`, sleep is implemented as a loop that checks elapsed time in small increments, keeping timing accurate and allowing early exit when `stop_flag` is set.

---

*Note: Commit history has been removed for privacy reasons. The project was originally built in 28 days, November 2025 to January 2026*