# Bitonic Sort: Historical Context and Applications, Algorithm, Implementation, and Analysis

## Project Overview

In this project, we investigate the history of Bitonic Sort and the motivations behind its development. We present the algorithm in both pseudocode and C++, test our implementation, analyze its performance and computational complexity, and briefly discuss its modern descendants.

## Files

- `include/sort_buffer.hpp`: Contains the SortBuffer class used to hold the array elements.
- `include/bitonic_sort.hpp`: Declares `void sort(SortBuffer&, heritage::SortMetrics&, bool is_ascending)`.
- `include/ADS_metrics.hpp`: Metrics header supplied for the project.
- `src/bitonic_sort.cpp`: Recursive bitonic sort, recursive merge, and padding.
- `src/main.cpp`: Handles user input, calls the sorting function, and displays the sorted array and metrics.
- `tests/tests.cpp`: Automated correctness tests (no user input needed).
- `PROOF.md`: Provides a proof of correctness for the Bitonic Sort algorithm.

## Build

Run all commands from the project folder (the one that contains `src/` and `include/`).

**Standard build:**

```bash
g++ -std=c++20 -O2 -Wall -Wextra -Werror -Iinclude src/main.cpp src/bitonic_sort.cpp -o bitonic_sort
```

**AddressSanitizer build:**

```bash
g++ -std=c++20 -O1 -g -Wall -Wextra -Werror -fsanitize=address -fno-omit-frame-pointer -Iinclude src/main.cpp src/bitonic_sort.cpp -o bitonic_sort_asan
```

## Testing

The tests are automated using `tests/tests.cpp`. And require no input. 
Its `main()` method runs a series of predefined sorting tests with hard coded arrays and specified outputs by calling `test_fixed_cases()`, 
afterwards it evaluates the correctness of Bitonic Sort by sorting random arrays against `std::sort` using `test_against_std_sort()`.

**Build:**

```bash
g++ -std=c++20 -O2 -Wall -Wextra -Werror -Iinclude tests/tests.cpp src/bitonic_sort.cpp -o bitonic_tests
```

**Build with AddressSanitizer and UndefinedBehaviorSanitizer:**

```bash
g++ -std=c++20 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer -Iinclude tests/tests.cpp src/bitonic_sort.cpp -o bitonic_tests_asan
```

**Run:**

Linux/macOS:
```bash
./bitonic_tests
```

Windows (MinGW):
```powershell
.\bitonic_tests.exe
```

The program works by printing the number of checks and failures (for instance: `1242 checks run, 0 failed`) if every check passes; it should exit with code 0. 
In the case of a chack failing, it prints a line starting with `FAILED:` that shows the input size, the sorting direction, and the expected and actual output; in such scenario the program will exit with code 1.

**What is tested:**

1. Hand-checked cases with known outputs, in both sorting directions:
   - Single-element arrays.
   - Already sorted and reverse-sorted arrays.
   - Arrays containing duplicate values.
   - Arrays containing negative and positive integers.
   - Array sizes that are not powers of two.
   - Arrays containing `INT_MIN` and `INT_MAX`, including ties with the padding value.
   - The two worked examples from `REPORT.md`.
2. Random arrays compared against `std::sort`: every size from 1 to 300, plus 1000, 1023, 1024, 1025, 4096 and 5000, in both directions, with values from the whole `int` range and from 0 to 9 (many duplicates). The random seed is fixed, so every run uses the same inputs.

## Metrics

- `comparisons`: Total number of comparisons performed by the compare-and-swap function.
- `element_swaps`: Swaps performed by the compare-and-swap function.
- `buffer_moves`: Assignments into or out of the temporary padded array.
- `alloc_count`: The number of temporary heap allocations made by `sort`.
- `peak_aux_bytes`: Temporary padded-array capacity in bytes.
- `elapsed_us`: Elapsed time measured by `heritage::ScopedTimer`.

## Effort Division

**Sadra Vakilzadeh Hatefi**
- Historical Context and Motivation
- Sorting Networks as Switching Networks
- Comparison Elements and Bitonic Sorters
- Bitonic Sort Algorithm and Extension to Arbitrary Input Lengths
- Implementation

**Asha Rigada Miranda**
- Implementation
- Correctness Tests
- Checking Edge and Boundary Cases
- Performance Analysis
- Modern Descendants