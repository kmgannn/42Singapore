must norminette, musn't quit unexpectedly except for undefined behaviour, no memory leaks allowed.

if needed, submit makefile that compiles with source file

swap operations (swapping first to elements of X)
- do nothing if there's only one or no elements
- can be done together at the same time

push operations (take first element at top of B and put at the top of A & vice versa)
- do nothing if B is empty & vice versa

(reverse) rotate operations (shift all elements of the stack by 1)
- first element becomes the last (ra/rb/rra/rrb)
- can be done at the same time (rr/rrr)

implement 4 distinct sorting strategies, selecting a strategy at runtime based on input config

stating complexiy class must directly reflect cost (measured in number of operations generated)

W3schools, geeks for geeks

time complexity
- time taken for an algorithm to do its job fully (i.e. runtime but not actual time -> language, how the algorithm is written, hardware, OS, RAM, amount of data etc etc)
- time complexity compares number of operations needed to run an algo on large amounts of data, ceteris paribus


space complexity


# Algorithm types

## Simple Algo
| Algorithm | Core Mechanism | Worst Time / Extra Space | `push_swap` Fit | Pros | Cons |
| --- | --- | --- | --- | --- | --- |
| **Bubble Sort** | Repeatedly swaps adjacent out-of-order neighbors | $O(n^2)$ / $O(1)$ | High move count; requires rotating deep pairs to top + `sa` | Easy to grasp; only swaps adjacent elements at the top of `a` | Slow on large/reversed lists; lots of `ra`/`rra` + `sa` overhead |
| **Selection Sort** | Scans for next smallest/largest item and places it in sequence | $O(n^2)$ / $O(1)$ | Heavy scanning + rotations to bring target to top of `a` | Clear per-round target; predictable scan structure | Still scans unsorted items even when nearly sorted; rotation-heavy |
| **Insertion Sort** | Inserts each next item into its sorted spot | $O(n^2)$ / $O(1)$ | Good when nearly sorted; awkward deep shifts on stacks | Approaches $O(n)$ on already/nearly sorted inputs; builds ordered prefix | Shifting into the middle of a stack costs extra moves vs. arrays |
| **Min/Max Extraction** | Finds `min` or `max`, rotates to top, pushes (`pb`) to stash `b` | $O(n^2)$ / $O(1)$ | Very natural with stacks `a` and `b`; clean and easy to debug | Uses stack `b` cleanly as a staging stash; straightforward logic | Still $O(n^2)$ moves as `n` grows to 100 or 500 |
| **Gnome Sort** | Single pointer steps forward if sorted; swaps & steps back if not | $O(n^2)$ / $O(1)$ | Stepping backward in a stack means `rra`—costly in moves | Minimal control logic without nested loops | Reverse-rotating (`rra`) to step backward racks up extra instructions |
| **Cocktail Shaker** | Alternates left-to-right and right-to-left neighbor swaps | $O(n^2)$ / $O(1)$ | Reduces one-way turtle lag slightly, still rotation-heavy | Fixes one-directional "turtle" lag in a single pass | Still relies on neighbor swaps and stack rotations; high move count |
| **Odd-Even Sort** | Alternates swapping odd-even pairs and even-odd pairs | $O(n^2)$ / $O(1)$ | Sequential stack gets no parallel benefit; extra pass overhead | Clean two-phase parity rule; great teaching model for parallelism | Inefficient on a single sequential stack; many passes on large `n` |

## Medium algo

## Complex algo

# Algorithm usage

## Representing stack
- Doubly linked list

|Pros|Cons|
|-|-|
| All operations shift the pointer without moving the array | Each node requires memory allocation which must be tracked and freed cleanly (valgrind is watching) |

- Integer Array
|Pros|Cons|
|-|-|
|Simple and fast to index|Needing to size and free the memory buffer correctly, |

If you tried to use a rigid array where position++ handles everything, every time you pushed an element to stack b, you would have to shift every single item in memory to make room or plug the gap. That would become extremely messy and slow. For bottom/top of the stack elements, to remove or insert requires shifting the elements up andd down.

A linked list node solves this because the items don't need to sit next to each other in memory. Each node carries its own value plus a physical address (*next) pointing straight to the next node, no matter where it lives in memory. When you do pb, you aren't shifting an array—you are just instantly changing one pointer to snap a node onto the top of stack