# Bitonic Sort: Historical Context and Applications, Algorithm, Implementation, and Analysis

## Project Overview

In this project, we investigate the history of Bitonic Sort and the motivations behind its development. We present the algorithm in both pseudocode and C++, test our implementation, analyze its performance and computational complexity, and briefly discuss its modern descendants.

## Files

- `sort_buffer.hpp`: Contains SortBuffer class used to contain the array elements.
- `bitonic_sort.hpp`: Declares `void sort(SortBuffer&, heritage::SortMetrics&)`.
- `bitonic_sort.cpp`: Recursive bitonic sort, recursive merge, and padding.
- `main.cpp`: Handles user input, calls the sorting function, and displays the sorted array and metrics.
- `ADS_metrics.hpp`: Metrics header supplied for the project.
- `PROOF.md`: Provides a proof of correctness for the Bitonic Sort algorithm.

## Build

**Standard build:**

```bash
g++ -std=c++20 -O2 -Wall -Wextra -Werror main.cpp bitonic_sort.cpp -o bitonic_sort
```

**AddressSanitizer build:**

```bash
g++ -std=c++20 -O1 -g -Wall -Wextra -Werror -fsanitize=address -fno-omit-frame-pointer main.cpp bitonic_sort.cpp -o bitonic_sort_asan
```

## Run

**Standard build:**

Linux/macOS:
```bash
./bitonic_sort
```

Windows (MinGW):
```powershell
.\bitonic_sort.exe
```

**AddressSanitizer build:**

Linux/macOS:
```bash
./bitonic_sort_asan
```

Windows (MinGW):
```powershell
.\bitonic_sort_asan.exe
```

Enter a positive array size, choose the sorting direction (a for ascending or d for descending), and then enter the specified number of integers.

## Testing

The following cases have been tested:

- Single-element arrays.
- Already sorted and reverse-sorted arrays.
- Arrays containing duplicate values.
- Arrays containing negative and positive integers.
- Array sizes that are not powers of two.
- Arrays containing `INT_MIN` and `INT_MAX`.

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