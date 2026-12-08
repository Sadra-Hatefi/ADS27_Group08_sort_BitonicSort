// Automated correctness tests for heritage::sort.
// Uses the same steps as main.cpp (SortBuffer -> heritage::sort -> read the buffer back),
// but generates the input in code instead of reading it from std::cin.
// Exit code: 0 if every check passes, 1 otherwise.

// Headers and Libraries
#include "bitonic_sort.hpp"

#include <algorithm>  // Provides std::sort and std::min
#include <climits>    // Provides INT_MIN and INT_MAX
#include <cstddef>    // Provides std::size_t
#include <exception>  // Provides std::exception
#include <functional> // Provides std::greater
#include <iostream>   // Provides std::cout and std::cerr
#include <random>     // Provides std::mt19937 and std::uniform_int_distribution
#include <string>     // Provides std::string and std::to_string
#include <vector>     // Provides std::vector

namespace 
{
    std::size_t checks_run = 0;
    std::size_t checks_failed = 0;


    // Records result of one check and prints description if failed
    void check(bool passed, const std::string& description) 
    {
        ++checks_run;
        if (!passed) 
        {
            ++checks_failed;
            std::cerr << "FAILED: " << description << '\n';
        }
    }


    // Turns array (vector) into text (failure messages, only the first 20 values are shown)
    std::string to_text(const std::vector<int>& values) 
    {
        std::string text = "["; // starting point
        const std::size_t shown = std::min<std::size_t>(values.size(), 20);

        for (std::size_t i = 0; i < shown; ++i) 
        {
            if (i > 0) 
            {
                text += ", ";
            }
            text += std::to_string(values[i]); // appends to string
        }
        if (values.size() > shown) 
        {
            text += ", ...";
        }
        return text + "]";
    }


    /* Copies the input into a SortBuffer, sorts it with heritage::sort and returns the result.
       The metrics are returned through the reference so that later tests can inspect them */
    std::vector<int> run_bitonic(const std::vector<int>& input, bool ascending, heritage::SortMetrics& metrics) 
    {
        SortBuffer buffer(input.size());

        for (std::size_t i = 0; i < input.size(); ++i) 
        {
            buffer.begin()[i] = input[i];
        }

        heritage::sort(buffer, metrics, ascending);

        return std::vector<int>(buffer.begin(), buffer.begin() + input.size());
    }


    // Same as above, but for tests that do not need the metrics
    std::vector<int> run_bitonic(const std::vector<int>& input, bool ascending)
    {
        heritage::SortMetrics metrics;
        return run_bitonic(input, ascending, metrics);
    }


    // Reference result computed with the standard library
    std::vector<int> reference_sort(std::vector<int> values, bool ascending) 
    {
        if (ascending) 
        {
            std::sort(values.begin(), values.end());
        } 
        else 
        {
            std::sort(values.begin(), values.end(), std::greater<int>());
        }
        return values;
    }


    // string for direction
    std::string direction_name(bool ascending) 
    {
       if (ascending) 
            return "ascending";
        return "descending";
    }


    // Sorts the input and checks the result against an expected output written by hand
    void expect_result(const std::string& name,
                       const std::vector<int>& input,
                       bool ascending,
                       const std::vector<int>& expected) 
    {
        const std::vector<int> actual = run_bitonic(input, ascending);
        check(actual == expected, name + " (" + direction_name(ascending) + "): input " + to_text(input) + ", expected " + to_text(expected) + ", got " + to_text(actual));
    }


    // FIXED CASES: these are hand-checked cases. (covering the list under "Testing" in README.md + two worked examples from REPORT.md),
    // since these are hard coded, and small enough to be digestible for us, we know what their output should be... Hence we pass the correct output as paart of 'expect_result()'
    void test_fixed_cases() 
    {
        // Single-element arrays
        expect_result("single element", {42}, true, {42});
        expect_result("single element", {42}, false, {42});

        // Pre-sorted and reverse-sorted arrays
        expect_result("already sorted", {1, 2, 3, 4, 5, 6}, true, {1, 2, 3, 4, 5, 6});
        expect_result("already sorted", {1, 2, 3, 4, 5, 6}, false, {6, 5, 4, 3, 2, 1});
        expect_result("reverse sorted", {6, 5, 4, 3, 2, 1}, true, {1, 2, 3, 4, 5, 6});
        expect_result("reverse sorted", {6, 5, 4, 3, 2, 1}, false, {6, 5, 4, 3, 2, 1});

        // Arrays containing duplicate values
        expect_result("duplicates", {5, 1, 5, 1, 5}, true, {1, 1, 5, 5, 5});
        expect_result("duplicates", {5, 1, 5, 1, 5}, false, {5, 5, 5, 1, 1});

        // Arrays containing negative and positive integers
        expect_result("negative and positive", {-3, 7, 0, -10, 4}, true, {-10, -3, 0, 4, 7});
        expect_result("negative and positive", {-3, 7, 0, -10, 4}, false, {7, 4, 0, -3, -10});

        // Test for arbitrary array sizes (not powers of two) (uses padding)
        expect_result("size 3", {3, 1, 2}, true, {1, 2, 3});
        expect_result("size 3", {3, 1, 2}, false, {3, 2, 1});

        // Arrays containing INT_MIN and INT_MAX, including ties with the padding value
        expect_result("INT_MIN and INT_MAX", {INT_MAX, 0, INT_MIN, -1}, true, {INT_MIN, -1, 0, INT_MAX});
        expect_result("INT_MIN and INT_MAX", {INT_MAX, 0, INT_MIN, -1}, false, {INT_MAX, 0, -1, INT_MIN});
        expect_result("INT_MAX ties with padding", {INT_MAX, 1, INT_MAX}, true, {1, INT_MAX, INT_MAX});
        expect_result("INT_MIN ties with padding", {INT_MIN, 1, INT_MIN}, false, {1, INT_MIN, INT_MIN});

        // Worked examples from REPORT.md (normal and arbitrary length)
        expect_result("REPORT.md worked example", {7, 2, 5, 8, 1, 6, 3, 4}, true, {1, 2, 3, 4, 5, 6, 7, 8});
        expect_result("REPORT.md padded example", {7, 2, 5, 8, 1, 6, 3}, true, {1, 2, 3, 5, 6, 7, 8});
    }


    // TESTING FOR RANDOM ARRAYS compared against std::sort.
    // using a fixed seed, thus every run uses the same inputs and any failure can be reproduced
    void test_against_std_sort() 
    {
        std::mt19937 generator(20261208u); // Mersenne Twister random number generator with seed
        std::uniform_int_distribution<int> full_range(INT_MIN, INT_MAX);
        std::uniform_int_distribution<int> small_range(0, 9); // Produces many duplicate values

        // Every size from 1 to 300, plus a few larger sizes around a power of two
        std::vector<std::size_t> sizes;
        for (std::size_t n = 1; n <= 300; ++n) // build list of sizes
        {
            sizes.push_back(n);
        }

        const std::size_t larger_sizes[] = {1000, 1023, 1024, 1025, 4096, 5000};
        for (const std::size_t n : larger_sizes)
        {
            sizes.push_back(n);
        }

        for (const std::size_t n : sizes) 
        {
            for (const bool ascending : {true, false}) 
            {
                for (const bool use_small_range : {false, true}) // every combination (sizes, ascending, ranges)
                {
                    std::vector<int> input(n); // filling the input array
                    for (int& value : input) 
                    {
                        if (use_small_range) // pick which distribution/range to use
                        {
                            value = small_range(generator);
                        } 
                        else 
                        {
                            value = full_range(generator);
                        }
                    }

                    const std::vector<int> actual = run_bitonic(input, ascending); // run both sorts to compare
                    const std::vector<int> expected = reference_sort(input, ascending);

                    check(actual == expected, "random input, n = " + std::to_string(n) + ", " + direction_name(ascending) + (use_small_range ? ", values 0..9" : ", full int range") + ": expected " + to_text(expected) + ", got " + to_text(actual));
                }
            }
        }
    }
}

int main() {
    try {
        test_fixed_cases();
        test_against_std_sort();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    } // If heritage::sort throws (for example std::bad_alloc), the test run stops and reports it

    std::cout << checks_run << " checks run, " << checks_failed << " failed\n";

    return checks_failed == 0 ? 0 : 1;
}