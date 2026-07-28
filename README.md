# B-Trees in C++ (LEDA)

A C++ implementation of **B-Trees** using the [LEDA](https://www.algorithmic-solutions.info/leda_manual/MANUAL.html) library, based on the pseudocode from *Introduction to Algorithms* (CLRS, 3rd edition, 2009). The project also includes an experimental performance comparison between the custom B-Tree implementation and two built-in LEDA data structures: `dictionary` and `sortseq`.

## Contents

- [`b_trees.cpp`](./b_trees.cpp) — custom B-Tree implementation
- [`dict.cpp`](./dict.cpp) — benchmarks using LEDA's `dictionary`
- [`sortseq.cpp`](./sortseq.cpp) — benchmarks using LEDA's `sortseq`

## Description

### B-Trees (`b_trees.cpp`)

The implementation consists of two classes:

- a general **B-Tree** class (creates an empty tree given its order)
- a **B-Tree node** class, responsible for handling changes to the tree's nodes

The core operations (`insert`, `search`, `split node`, `fill`, `merge`, `delete`) follow the CLRS pseudocode as closely as possible.

The `performancetest()` function generates a number of random values, inserts them into the tree, and measures the execution time for `insert`, `search`, and `delete`.

### Dictionary (`dict.cpp`)

Benchmarks on LEDA's `dictionary` structure using random values (no order parameter, since this is a binary tree rather than a B-Tree). Search is performed using `lookup`.

### Sortseq (`sortseq.cpp`)

Similar benchmarks on LEDA's `sortseq` structure, following the same approach as the dictionary tests (random values, `lookup` for search).

## Results

Tests were run with **1 million random values** (B-Tree of order 10), measuring insert, search, and delete times for each structure.

**Observations:**
- For the **B-Tree**, search and insert are quite fast, but delete is noticeably slower than the other operations.
- For the **dictionary**, all operations are very fast, with insert showing the largest (theoretical) overhead.
- For **sortseq**, insert is the slowest operation, though the structure remains fast overall.

Overall, among the three, **dictionary** was the fastest structure across the board, followed by **sortseq**, with **B-Tree** being the slowest.



