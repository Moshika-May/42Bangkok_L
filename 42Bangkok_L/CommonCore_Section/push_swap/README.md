*This project has been created as part of the 42 curriculum by cninyawe, kmahanin.*

# push_swap

## Description

`push_swap` sorts a list of integers with two stacks and 11 operations, and displays the operations it used. The goal is to use as few operations as possible, and to see how the choice of an algorithm changes their number.

The bonus program, `checker`, reads operations and tells if they sort the list.

## Instructions

### Compilation

| Command       | Effect                                   |
| ------------- | ---------------------------------------- |
| `make`        | Builds `push_swap`                       |
| `make bonus`  | Builds `checker`                         |
| `make clean`  | Removes the object files                 |
| `make fclean` | Removes the object files and the programs |
| `make re`     | Rebuilds `push_swap`                     |

### Usage

```sh
./push_swap [--bench] [--simple | --medium | --complex | --adaptive] numbers...
```

The first number is the top of stack `a`. An argument can also hold several numbers separated by spaces. Options come before the numbers, and `--adaptive` is the default.

```sh
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker $ARG
./push_swap --bench --complex $ARG > /dev/null
```

`--bench` displays the disorder, the strategy, its complexity class and the operation counts on the standard error.

## Algorithms

The numbers are first replaced by their rank (0 for the smallest one). The stacks are circular buffers of `n` integers, so every strategy uses O(n) memory and an operation takes constant time.

Complexities are numbers of push_swap operations.

### Simple: selection sort, O(n²)

The smallest number of `a` is brought to the top in the shortest direction, then pushed to `b`. This stops as soon as a rotation is enough to sort `a`. Then everything is pushed back.

Each of the `n` numbers costs at most `n / 2` rotations and 2 pushes, so the total is O(n²). It was chosen because it stops early when the list is almost sorted.

### Medium: chunk sort, O(n√n)

A window of `1.5√n` ranks slides over the numbers: those in the window are pushed to `b`, the others are skipped with `ra`. The smallest ranks of the window go to the bottom of `b`. Then the biggest number of `b` is brought to the top and pushed back, `n` times.

- Each full turn of `a` pushes at least a whole window, so there are at most about `n / (1.5√n)` turns of `n` rotations: O(n√n).
- The biggest number of `b` stays within about one window of the top or the bottom: `n` times O(√n) rotations.

### Complex: quick sort with three parts, O(n log n)

A chunk of consecutive ranks is split in three parts of the same size. The places used are the top and the bottom of both stacks, so each part has its own place. The part with the biggest ranks is sorted first, then the middle one, then the smallest one. Chunks of 1 to 3 numbers are sorted directly.

Moving a number costs at most 3 operations. Each level of splitting moves every number once and divides the size by 3, so there are log₃(n) levels: O(n log n).

### Adaptive

The disorder is the share of pairs that are in the wrong order, measured before any operation.

| Disorder         | Method        | Upper bound |
| ---------------- | ------------- | ----------- |
| less than 0.2    | Selection sort | O(n²)       |
| from 0.2 to 0.5  | Chunk sort    | O(n√n)      |
| 0.5 and more     | Quick sort    | O(n log n)  |

The thresholds are those of the subject. With 5 numbers or less, selection sort is always used: the size is bounded, so its cost is constant, and it needs fewer operations.

## Contributions

- cninyawe: everything else. That covers argument parsing, the stack and operations, the medium (chunk sort) and complex (quick sort) algorithms, the adaptive selection in `sort.c`, `checker_bonus.c`, the Makefile and the README.
- kmahanin: `bench.c` (benchmark mode), `init.c` (stack initialisation), `sort_small.c` (sorting for 5 numbers or fewer) and `sort_simple.c` (selection sort, O(n²)).

## Resources

- [Push_swap subject](https://projects.intra.42.fr)
- [Quicksort](https://en.wikipedia.org/wiki/Quicksort)
- [Bucket sort](https://en.wikipedia.org/wiki/Bucket_sort)
- [Circular buffer](https://en.wikipedia.org/wiki/Circular_buffer)

### AI Usage

Claude Code was used to help write this README and the tester.
