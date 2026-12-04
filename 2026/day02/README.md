# Day 2: Fulminating Farmland

[Advent of Code 2026 — Day 2](https://adventofcode.com/2026/day/2)

## Part One

You ride the train to its first stop: a large farm surrounded by fields.
The Elves explain that you're not actually here for anything the farm grows;
apparently, this farm also collects *thunder* from passing storms.
This explains the surprisingly rumbly crates being loaded onto the train.

In an attempt to distance yourself from the noise, you take a walk and explore
some of the farm. After a few minutes, you come across some Elves tinkering
with an interesting-looking *robot*.

From a brief conversation, you learn that the robot's job is to follow a long
series of colorful *waypoints*, automatically watering, fertilizing, and
weeding as it travels. The Elves are trying to figure out *how far* the robot's
current program will take it.

The waypoints appear in a repeating pattern of six colors:

- **Red** (`r`)
- **Orange** (`o`)
- **Yellow** (`y`)
- **Green** (`g`)
- **Blue** (`b`)
- **Violet** (`v`)

The robot starts at a *red* waypoint.

The first few waypoints look like this:

```text
roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv...
```

The robot has a *program* (your puzzle input) which tells it which color
of waypoint to go to next.

The robot always goes to the very next waypoint of the indicated color.

For example, if the robot were at a *red* waypoint:

- An instruction of `o` would cause it to travel a distance of `1`.
- An instruction of `r` would cause it to travel a distance of `6`
  before it found the next red waypoint.

### Example

Suppose the robot had a program of `obbvb`.

Using `^` to mark the robot's current position:

```text
roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
^ initial robot position

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
 ^ robot travels distance 1 to next orange waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
    ^ robot travels distance 3 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
          ^ robot travels distance 6 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
           ^ robot travels distance 1 to next violet waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
                ^ robot travels distance 5 to next blue waypoint
```

After these instructions, the robot has traveled a total distance of **16**.

### Test Cases

| Program | Expected Distance |
| --- | ---: |
| `obbvb` | 16 |
| `roygbv` | 11 |
| `vbgyor` | 30 |
| `vvvvvv` | 35 |

### Objective

Starting at a red waypoint, **what distance would the program cause the
robot to travel?**

### Answer

**3527**

Status: Completed ⭐

---

## Part Two

Unfortunately, you've confirmed the Elves' suspicions: this program simply
*won't take the robot far enough*.

The Elves would just give the robot a longer program, but some of the keys
on their keyboard are broken, so they can't type the letters they need.
The only thing they can do is *rearrange the colors in the existing program*.

However, they do know a trick for making the robot travel long distances.

Whenever the robot is about to move, it should always get the instruction
that would **cause it to move the furthest**.

For example, if the robot is at an orange waypoint:

- The best instruction is `o` (distance 6).
- If there are no `o` instructions left, the next-best instruction is
  `r` (distance 5).
- Continue choosing the instruction that produces the greatest distance.

The goal is to rearrange the colors in the robot's program so that each
instruction causes the robot to move as far as possible.

### Example

Suppose the robot had an initial program of `rybryb`.

1. The robot starts at a red waypoint.
2. The available instructions are `r` (distance 6), `y` (distance 2),
   and `b` (distance 4). Choose `r`.
3. Another `r` is available. Choose `r` again (distance 6).
4. There are no more `r` instructions. Choose `b` (distance 4)
   instead of `y` (distance 2).
5. Another `b` is available. Choose `b` again (distance 6).
6. Only `y` instructions remain. Choose `y` (distance 4).
7. Choose the final `y` (distance 6).

The original program:

```text
rybryb
```

Can be rearranged into:

```text
rrbbyy
```

| Current | Available Colors | Selected | Distance | Total |
| --- | --- | --- | ---: | ---: |
| `r` | `r`, `y`, `b` | `r` | 6 | 6 |
| `r` | `r`, `y`, `b` | `r` | 6 | 12 |
| `r` | `y`, `b` | `b` | 4 | 16 |
| `b` | `y`, `b` | `b` | 6 | 22 |
| `b` | `y` | `y` | 4 | 26 |
| `y` | `y` | `y` | 6 | 32 |

The total distance is **32**.

### Test Cases

| Original Program | Rearranged Program | Expected Distance |
| --- | --- | ---: |
| `rybryb` | `rrbbyy` | 32 |
| `vrvbvg` | `rvvvbg` | 33 |
| `groovyyoyo` | — | 55 |
| `roygbvroygbvroygbv` | — | 103 |

### Objective

Use the Elves' trick to rearrange the instructions in the program.

Starting at a red waypoint, **what distance would the rearranged program
cause the robot to travel?**

### Answer

TODO

Status: In Progress

---

## Solution

### Part One

#### Approach

1. Read the input file using `std::ifstream`.
2. Represent the repeating waypoint pattern using a fixed string,
   `roygbv`.
3. Initialize the robot's current position to index `0` (red).
4. Traverse each instruction in the input.
5. Find the corresponding target index in the waypoint pattern.
6. Calculate the forward distance using modular arithmetic.
7. If the distance is zero, travel one complete cycle.
8. Accumulate the distance and update the current position.

#### Modular Arithmetic

The forward distance is calculated using:

```cpp
size_t distance = (target + waypoints.size() - current)
                  % waypoints.size();

if (distance == 0)
    distance = waypoints.size();
```

This handles three possible cases:

| Current | Target | Distance | Description |
| ---: | ---: | ---: | --- |
| 1 | 4 | 3 | Normal forward movement |
| 5 | 4 | 5 | Wrap around the pattern |
| 4 | 4 | 6 | Complete cycle |

#### Complexity

Let `N` be the number of instructions and `K` be the number of
waypoint colors.

| Operation | Time Complexity | Space Complexity |
| --- | --- | --- |
| Reading input | O(N) | O(N) |
| Finding target indices | O(N × K) | O(1) |
| Calculating distances | O(N) | O(1) |
| Overall | O(N) | O(N) |

Since `K = 6` is constant, `O(N × K)` simplifies to `O(N)`.

The algorithm uses O(1) auxiliary space, excluding input storage.

#### Concepts Learned

- Modular arithmetic
- Circular traversal
- State tracking
- Index mapping
- Unsigned integer underflow
- Accumulation

### Part Two

#### Initial Thoughts

TODO

#### Approach

TODO

#### Complexity

TODO

#### Concepts Learned

TODO

---

## Compile and Run

Run the following commands from the repository root.

### Compile

```bash
make YEAR=2026 DAY=02 APPROACH=1
```

### Compile and Execute

```bash
make run YEAR=2026 DAY=02 APPROACH=1
```

### Clean

```bash
make clean YEAR=2026 DAY=02
```

### Rebuild

```bash
make re YEAR=2026 DAY=02 APPROACH=1
```
