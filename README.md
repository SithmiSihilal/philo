This project has been created as part of the 42 curriculum by siellage

Philosophers (philo)

The Philosophers project is an implementation of the classic Dining Philosophers Problem,
 a well-known exercise in concurrent programming. 
 The program simulates philosophers sitting around a round table who continuously alternate between thinking,
 eating, and sleeping. To eat, a philosopher must take two forks, one from the left and one from the right.
 Since forks are shared resources, 
 they must be protected to avoid conflicts.

The goal of this project is to correctly manage concurrency using threads and mutexes, 
while avoiding data races, deadlocks, and starvation, and while respecting strict timing constraints.
 The simulation stops when a philosopher dies or when all philosophers have eaten a required number of times, 
 if this option is provided.

The program is written in C and compiled using cc with the flags -Wall -Wextra -Werror. 
It is compiled by running `make`, and cleaned using `make clean`, `make fclean`, or `make re`.

The program is executed as follows:
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]

The number_of_philosophers argument represents both the number of philosophers and the number of forks. 
The time_to_die argument (in milliseconds) is the maximum time a philosopher can go without starting to eat before dying. 
The time_to_eat argument (in milliseconds) is the time a philosopher spends eating.
 The time_to_sleep argument (in milliseconds) is the time a philosopher spends sleeping. 
 The optional number_of_times_each_philosopher_must_eat argument stops the simulation once all philosophers have eaten at least that many times.

Each philosopher is represented by a separate thread, and each fork is protected by a mutex.
 Philosophers do not communicate with each other, no global variables are used, and the program contains no data races.

Every state change is printed using the following format:
timestamp_in_ms X has taken a fork
timestamp_in_ms X is eating
timestamp_in_ms X is sleeping
timestamp_in_ms X is thinking
timestamp_in_ms X died

In this format, timestamp_in_ms is the current time in milliseconds and X is the philosopher number. 
Output messages are synchronized so they do not overlap, and a philosopher’s death is displayed within 10 milliseconds of its occurrence.

Resources used for this project include documentation on the Dining Philosophers Problem, POSIX threads,
 mutexes, and operating system concepts related to synchronization.
 Manual pages such as pthread_create, pthread_mutex_lock, usleep, and gettimeofday were also referenced.

AI tools were used responsibly to help understand concurrency concepts, analyze edge cases, and review synchronization logic.