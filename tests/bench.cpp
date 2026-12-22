// Benchmarks for heritage::sort.
// It sorts generated inputs of several sizes and patterns, and writes one CSV row per run
// to standard output. Progress messages go to standard error.
// Usage: ./bitonic_bench > results.csv

// Headers and Libraries

#include "bitonic_sort.hpp"

#include <algorithm>  // Provides std::sort, std::copy and std::is_sorted
#include <climits>    // Provides INT_MIN and INT_MAX
#include <cstddef>    // Provides std::size_t
#include <exception>  // Provides std::exception
#include <functional> // Provides std::greater
#include <iomanip>    // Provides std::fixed and std::setprecision
#include <iostream>   // Provides std::cout and std::cerr
#include <random>     // Provides std::mt19937 and std::uniform_int_distribution
#include <vector>     // Provides std::vector

namespace {

    // Settings for the benchmark
    constexpr unsigned seed = 20261208u; // Fixed seed, so every run uses the same inputs
    constexpr int min_exponent = 4;      // Smallest power of two tested: 2^4 = 16
    constexpr int max_exponent = 18;     // Largest power of two tested: 2^18 = 262144
    constexpr int repetitions = 5;       // Number of times each (size, pattern, direction) is sorted

    // Input generators: each one returns n values arranged in a given pattern

    std::vector<int> make_random(std::size_t n, std::mt19937& generator) // fill vector with random int values from whole range
    {
        std::uniform_int_distribution<int> distribution(INT_MIN, INT_MAX);
        std::vector<int> values(n);

        for (int& value : values) 
        {
            value = distribution(generator);
        }
        return values;
    }

    std::vector<int> make_sorted(std::size_t n, std::mt19937& generator) 
    {
        std::vector<int> values = make_random(n, generator);
        std::sort(values.begin(), values.end());
        return values;
    } // Already in ascending order

    std::vector<int> make_reverse(std::size_t n, std::mt19937& generator) 
    {
        std::vector<int> values = make_random(n, generator);
        std::sort(values.begin(), values.end(), std::greater<int>());
        return values;
    } // Already in descending order

    struct Pattern // Used for testing and pairing name to a function pointer
    {
        const char* name;
        std::vector<int> (*make)(std::size_t, std::mt19937&);
    };

    
    const Pattern patterns[] = 
    {
        {"random", make_random},
        {"sorted", make_sorted},
        {"reverse", make_reverse},
    };

    // Returns vector with sizes to test: every power of two from 2^min_exponent to 2^max_exponent,
    // plus the size just above each one (2^k + 1), which has to be padded to 2^(k+1)
    std::vector<std::size_t> benchmark_sizes() 
    {
        std::vector<std::size_t> sizes;

        for (int k = min_exponent; k <= max_exponent; ++k) // 2^4 to 2^18
        {
            const std::size_t power = std::size_t{1} << k; // shifting by powers
            sizes.push_back(power);
            sizes.push_back(power + 1);
        }
        return sizes;
    }

}

int main() 
{
    try 
    {
        std::mt19937 generator(seed);

        // elapsed_us is a double (fractions of a microsecond). Fixed notation with 3 decimals, (nanoseconds) avoids scientific notation
        std::cout << std::fixed << std::setprecision(3);

        // CSV header: one column per field of heritage::SortMetrics
        std::cout << "n,pattern,direction,repetition,comparisons,element_swaps,buffer_moves,"
                     "alloc_count,peak_aux_bytes,elapsed_us\n";

        for (const std::size_t n : benchmark_sizes()) // for each size
        {
            for (const Pattern& pattern : patterns) // for each pattern
            {
                // GenerateoOne input per (size, pattern), reused for both directions and all repetitions
                const std::vector<int> input = pattern.make(n, generator);

                for (const bool ascending : {true, false}) // for each direction
                {
                    for (int repetition = 1; repetition <= repetitions; ++repetition) // for each repetition
                    {
                        // Fresh copy of the input for every run
                        SortBuffer buffer(n);
                        std::copy(input.begin(), input.end(), buffer.begin());

                        heritage::SortMetrics metrics;

                        // heritage::sort measures its own running time with ScopedTimer (metrics.elapsed_us)
                        heritage::sort(buffer, metrics, ascending);

                        // Make sure not timing a broken result
                        const bool sorted =
                            ascending ? std::is_sorted(buffer.begin(), buffer.begin() + n)
                                      : std::is_sorted(buffer.begin(), buffer.begin() + n, std::greater<int>());
                        if (!sorted) {
                            std::cerr << "Error: output not sorted for n = " << n << ", pattern = "
                                      << pattern.name << '\n';
                            return 1;
                        }

                        std::cout << n << ',' << pattern.name << ','
                                  << (ascending ? "ascending" : "descending") << ',' << repetition << ','
                                  << metrics.comparisons << ',' << metrics.element_swaps << ','
                                  << metrics.buffer_moves << ',' << metrics.alloc_count << ','
                                  << metrics.peak_aux_bytes << ',' << metrics.elapsed_us << '\n';
                    }
                }
            }
            std::cerr << "n = " << n << " done\n";
        }
    } catch (const std::exception& error) 
    {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    } // If any exception happens (for example std::bad_alloc for a very large size) --> report it

    return 0;
}
