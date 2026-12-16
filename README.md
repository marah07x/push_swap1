*This project has been created as part of the 42 curriculum by balsaray, marsaleh.*

# push_swap

## Description

**push_swap** sorts a list of integers using two stacks (`a` and `b`) and a fixed set of 11 operations. The program does not sort an array directly: it prints the sequence of operations that, when applied to the stacks, leaves stack `a` sorted in ascending order (smallest on top) and stack `b` empty.

The goal is to produce as few operations as possible. The project is an exercise in algorithmic complexity: the cost of every strategy is measured in **number of push_swap operations**, not in CPU time.

The program contains four strategies:

| Flag | Strategy | Algorithm | Complexity (operations) |
|---|---|---|---|
| `--simple` | Simple | Insertion sort (cheapest-move insertion) | O(n²) |
| `--medium` | Medium | Chunk-based sort with √n chunks | O(n√n) |
| `--complex` | Complex | Quick sort with stack partitioning | O(n log n) |
| `--adaptive` (default) | Adaptive | Picks one of the three above from the measured disorder | per regime |

A **bonus** program, `checker`, reads a list of operations from standard input, applies them to the given stack and prints `OK` if the result is sorted with `b` empty, or `KO` otherwise.

### The operations

| Op | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the top two elements of `a` / `b` / both |
| `pa` / `pb` | move the top of `b` to `a` / the top of `a` to `b` |
| `ra` / `rb` / `rr` | rotate up (top goes to bottom) `a` / `b` / both |
| `rra` / `rrb` / `rrr` | rotate down (bottom goes to top) `a` / `b` / both |

## Instructions

### Compilation

```sh
make          # builds push_swap
make bonus    # builds checker
make clean    # removes object files
make fclean   # removes object files and binaries
make re       # rebuilds push_swap from scratch
```

The Makefile compiles with `cc -Wall -Wextra -Werror`, builds `libft` and `ft_printf` through their own Makefiles, and does not relink.

### Running push_swap

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <numbers...>
```

- The first number is the top of stack `a`.
- Numbers can be given as separate arguments or inside one quoted string: `./push_swap "3 2 1"`.
- With no arguments, the program prints nothing.
- On invalid input (non-integer, out of `int` range, duplicates), it prints `Error` on stderr.

```sh
$ ./push_swap 2 1 3
sa
$ ARG="4 67 3 87 23"; ./push_swap $ARG | wc -l
9
$ ./push_swap 1 one 3
Error
```

### Benchmark mode

`--bench` prints statistics to **stderr** after sorting; the operations still go to stdout.

```sh
$ ./push_swap --bench 4 67 3 87 23 > /dev/null
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 9
[bench] sa: 1 sb: 0 ss: 0 pa: 2 pb: 2
[bench] ra: 0 rb: 0 rr: 0 rra: 3 rrb: 0 rrr: 1
```

### Running checker (bonus)

```sh
./checker <numbers...>
```

Type the operations one per line and finish with `Ctrl+D`, or pipe them in:

```sh
$ ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
OK
$ printf "sa\nrra\npb\n" | ./checker 3 2 1 0
KO
$ printf "xx\n" | ./checker 2 1
Error
```

## Algorithms

### Preparation shared by all strategies

1. **Parsing:** each argument is split on spaces, validated (sign + digits only, within `INT_MIN`..`INT_MAX`, no duplicates) and appended to stack `a` (a doubly linked list).
2. **Disorder:** computed on the original stack, before any move, by counting inverted pairs: `mistakes / total_pairs`. 0 means sorted, 1 means fully reversed.
3. **Ranking:** every value is replaced by its rank (0 to n-1) in the node's `index` field. All algorithms work on ranks, so the actual values (negative, large, spread out) do not matter.
4. **Small inputs:** if the stack is already sorted, nothing is printed. 2 and 3 elements are sorted with dedicated case-by-case functions; 4 and 5 elements always use the insertion sort, whatever the flag, because it gives the fewest operations at that size.

### 1. Simple: insertion sort, O(n²)

**Idea:** build the sorted result in `a` by inserting elements one at a time at their correct place.

1. Push everything except 3 elements to `b`, then sort the 3 left in `a`.
2. While `b` is not empty:
   - for every element of `b`, compute the cost of bringing it to the top of `b` **and** bringing its target position (the place where it fits in `a`) to the top of `a`. Rotations in the same direction are combined into `rr` / `rrr`.
   - pick the cheapest element, perform the rotations, then `pa`.
3. Rotate `a` (in the shorter direction) until the smallest element is on top.

**Complexity:** each of the n insertions costs at most O(n) rotations, so the total is **O(n²) operations** in the worst case. In practice choosing the cheapest element keeps the count low (≈ 600 operations for 100 numbers). Extra space: O(1) besides the two stacks.

### 2. Medium: chunk-based sort, O(n√n)

**Idea:** move elements to `b` in chunks of ranks, so that `b` is roughly ordered, then pull them back in order.

1. Chunk size = ⌊√n⌋. A counter `index` starts at 0 and grows each time an element is pushed.
2. Scan the top of `a`:
   - rank `< index` (an element from an earlier chunk) → `pb` then `rb`, so small ranks go to the bottom of `b`;
   - rank `≤ index + chunk_size` (inside the current window) → `pb`, stays on top;
   - otherwise → `ra` and look at the next one.
3. Pushing back: find the largest rank in `b`, rotate it to the top in the shorter direction (`rb` or `rrb`), and `pa`. Repeat until `b` is empty.

**Complexity:** the window moves forward with every push, so finding the next element in `a` costs at most one pass of O(n) rotations per chunk: √n chunks × n = O(n√n). Because `b` ends up ordered chunk by chunk, the maximum is always within about one chunk (O(√n)) of the top or bottom, so pushing back costs n × O(√n). Total: **O(n√n) operations**. Extra space: O(1).

### 3. Complex: quick sort with stack partitioning, O(n log n)

**Idea:** recursive quick sort split across the two stacks.

- `quick_a(size)`: pick the **median** of the top `size` elements of `a` as the pivot. Push every element smaller than the pivot to `b` (rotating the others with `ra`), then undo the rotations so the untouched part is back on top. Recurse on the part left in `a`, then call `sort_the_b_stack` on the part sent to `b`.
- `sort_the_b_stack(size)`: the mirror operation. Elements greater than or equal to the median go back to `a` with `pa`, the rest are rotated with `rb`; the part sent to `a` is sorted with `quick_a`, and the rest of `b` is handled recursively.
- Sections of 3 elements or fewer are finished with dedicated small-case functions, which avoids useless partitioning at the bottom of the recursion.

**Complexity:** using the exact median halves every section, so the recursion depth is log₂ n. At each level every element is moved a constant number of times (one push plus at most one rotation and one reverse rotation to restore the order), which costs O(n) operations per level. Total: **O(n log n) operations**. Extra space: O(log n) for the recursion stack.

(Finding the median by counting smaller elements costs O(n²) CPU comparisons per section, but it produces no operations, and the subject measures complexity in operations only.)

### 4. Adaptive (default)

The adaptive strategy measures the disorder first, then picks the method suited to that regime:

| Disorder | Method used | Complexity |
|---|---|---|
| `< 0.2` | Insertion sort (Simple) | O(n²) |
| `0.2 ≤ d < 0.5` | Chunk sort (Medium) | O(n√n) |
| `≥ 0.5` | Quick sort (Complex) | O(n log n) |

**Rationale for the thresholds:**
- **Low disorder (< 0.2):** the stack is almost sorted, with few inverted pairs. Most elements are already close to their final position, so the cheapest-move insertion needs very few rotations per element. Its O(n²) bound is a worst case that this regime rarely approaches, and it avoids the fixed cost of partitioning or chunking a stack that is already mostly in order.
- **Medium disorder (0.2 to 0.5):** the order is partly broken. The chunk sort handles this well: its cost depends on chunk windows, not on how far each element is from its place, and the existing order helps it find elements of the current chunk quickly.
- **High disorder (≥ 0.5):** the stack is close to random or reversed. Quick sort with a median pivot gives balanced partitions whatever the input order, so it guarantees O(n log n) operations, the best bound of the three.

**Complexity bounds:** time is the bound of the selected method (O(n²), O(n√n) or O(n log n) operations). Space is O(n) for the two stacks plus O(1) extra (insertion, chunk) or O(log n) recursion (quick sort). The disorder itself is computed in O(n²) comparisons, but before any move, so it adds no operations.

### Performance

Maximum number of operations over 20 random runs per case, all verified with the checker:

| Numbers | `--simple` | `--medium` | `--complex` | `--adaptive` | Pass limit |
|---|---|---|---|---|---|
| 100 | 624 | 624 | 711 | 702 | 2000 |
| 500 | 5474 | 5371 | 5266 | 5399 | 12000 |

### Bonus: checker

1. Parses the arguments with the same functions as `push_swap` (same errors).
2. Reads standard input line by line with `get_next_line`.
3. Each line must exactly match one of the 11 operations, followed by `\n`; it is applied with the raw stack functions (`swap`, `push`, `rotate`, `reverse`), which do not print anything.
4. On an unknown or badly formatted line, it frees the line, reads the rest of the input until EOF (so `get_next_line` frees its internal buffer), frees both stacks, prints `Error` on stderr and exits.
5. At EOF it prints `OK` if `a` is sorted and `b` is empty, otherwise `KO`.

## Contributions

| Member | Parts |
|---|---|
| **balsaray** | Simple algorithm (insertion sort), stack operations (`sa`…`rrr`), `lst_pop.c`, operations counter, flags and strategy selection, `--bench` mode, bonus (`checker`) |
| **marsaleh** | Parsing and input validation, main program, ranking, medium algorithm (chunk sort), complex algorithm (quick sort) |
| **Both** | Disorder metric |

## Resources

- [Big O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Insertion sort (Wikipedia)](https://en.wikipedia.org/wiki/Insertion_sort)
- [Quicksort (Wikipedia)](https://en.wikipedia.org/wiki/Quicksort)
- [Bucket sort (Wikipedia)](https://en.wikipedia.org/wiki/Bucket_sort), the idea behind the chunk sort
- [Inversion (discrete mathematics) (Wikipedia)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)), the basis of the disorder metric
- [Stack (abstract data type) (Wikipedia)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))
- Donald E. Knuth, *The Art of Computer Programming, Vol. 3: Sorting and Searching*
- [Valgrind documentation](https://valgrind.org/docs/manual/manual.html), used to check for memory leaks

### Use of AI

AI (Claude) was used for:
- **Explaining concepts:** algorithmic complexity in the push_swap operation model, and how the different sorting strategies could be adapted to two stacks.
- **Norm and debugging:** finding norminette errors (function length, alignment, too many functions per file) and compile errors, and explaining how to fix them.
- **Writing this README:** drafting the structure and the explanations from our code and the subject.
