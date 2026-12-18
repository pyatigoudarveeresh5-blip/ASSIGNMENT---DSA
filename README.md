# Data Structures and Algorithms Assignment

C11 solutions and tests for the problems in the supplied assignment PDF.

## Files

- `dsa.h` declares the functions and node types.
- `dsa.c` implements the algorithms.
- `test_dsa.c` checks the examples and edge cases.

## Build and run

With GCC or Clang installed, run

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic dsa.c test_dsa.c -o test_dsa
./test_dsa
```

On Windows PowerShell, run `.\test_dsa.exe` if the compiler produces `test_dsa.exe`. The test program prints `All assignment tests passed.` on success.

## Problems

The PDF skips number 5 and uses number 8 twice. Both problems labeled 8 are included below in their original order.

| PDF number | Problem | Function | Approach | Time |
| --- | --- | --- | --- | --- |
| 1 | Valid brackets | `is_valid` | Stack | O(n) |
| 2 | Longest valid parentheses | `longest_valid_parentheses` | Index stack | O(n) |
| 3 | Merge sorted lists | `merge_two_lists` | Relink nodes | O(m + n) |
| 4 | Swap adjacent pairs | `swap_pairs` | Pointer rewiring | O(n) |
| 6 | Rotate list right | `rotate_right` | Find length and split | O(n) |
| 7 | Remove sorted duplicates | `delete_duplicates` | Walk adjacent nodes | O(n) |
| 8 | Inorder traversal | `inorder_traversal` | Depth-first traversal | O(n) |
| 8 | Count unique BSTs | `num_trees` | Catalan recurrence | O(n²) |
| 9 | Generate unique BSTs | `generate_trees` | Combine left and right subtrees | Output-dependent |
| 10 | Symmetric tree | `is_symmetric` | Compare mirrored nodes | O(n) |
| 11 | Same tree | `is_same_tree` | Compare corresponding nodes | O(n) |
| 12 | Recover BST | `recover_tree` | Find inorder inversions | O(n) |
| 13 | Level order traversal | `level_order` | Breadth-first search | O(n) |
| 14 | Sliding window maximum | `max_sliding_window` | Monotonic deque | O(n) |
| 15 | Longest bounded subarray | `longest_subarray` | Sliding window with two monotonic deques | O(n) |

## Memory and input conventions

- List operations reuse input nodes. `delete_duplicates` frees removed nodes, so allocate those lists with `malloc`.
- Free arrays returned by `inorder_traversal` and `max_sliding_window` with `free`. Use `free_levels` for `level_order` results and `free_trees` for generated trees.
- Generated trees have independent nodes. Use `free_list` and `free_tree` for heap-allocated input nodes when finished.
- Output count and size pointers must be non-null. Empty results use `NULL` and a zero count.
- Bracket inputs follow the character restrictions in the PDF. The parentheses function expects only `(` and `)`.
- `num_trees` supports the assignment range through 19 and returns zero above it. `generate_trees` supports 1 through 8 and returns an empty result outside that range.
- An invalid window size returns an empty result. A negative subarray limit returns zero.
- Allocation failure terminates the program with `abort()`.
