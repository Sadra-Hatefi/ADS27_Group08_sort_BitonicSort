# Bitonic Sort: Historical Context and Applications, Algorithm, Implementation, and Analysis

## Historical Context and Motivation

In the 1960s, the United States saw rapid growth in the number of computers installed. General-purpose computer installations in the United States increased from approximately 6,000 in 1960 to over 67,000 by the end of 1968 (U.S. Congress, Joint Economic Committee, 1970, k. 165). To achieve higher throughput, computers increasingly began performing several operations simultaneously. This included performing I/O operations independently of computation, as well as using multiprocessor systems in which multiple processors could work concurrently. One example was the Burroughs D825 (1962), a modular multiprocessor system whose first installation was delivered to the U.S. Navy in July 1962. Its fully expanded configuration included four processor modules, 16 memory modules, 10 I/O control modules, and up to 64 peripheral devices. The processor modules shared access to one another, to all memory, and to I/O. By April 1964, 37 systems for other government agencies were in use or on order (Anderson, 1964, k. 30). However, this growth gave rise to a major problem in the design of such computing systems: interconnecting their various components, such as I/O devices, memories, and processing units, so that all required data transfers could be performed efficiently and reliably. There were two common approaches to this problem at the time K. E. Batcher published his paper: *high speed buses* and *cross-bar switches or matrices*. A bus is a communication channel connecting different parts of the computer. Such buses were time-shared, which meant each component could communicate through the bus only one at a time. The biggest problem with high speed buses was that they were limited by the speed of the available hardware. A crossbar switch or matrix is a switching structure which connects multiple inputs to multiple outputs (such as memory units to processors) using a grid of connections called cross-points.

![Crossbar switch](figures/crossbar.png)

*Figure 1: Crossbar switch architecture. Source: BrainKart (2017).*

![Switch architecture](figures/switch.png)

*Figure 2: Switch architecture. Source: BrainKart (2017).*

The limitations of this scheme are firstly, the amount of hardware (an $n$ by $m$ matrix requires $n \times m$ cross-points) and secondly, the "fan-in, fan-out" of the hardware, which means the number of inputs a component can receive (fan-in) and the number of other hardware elements the component can send an output to (fan-out). To provide an alternative solution, K. E. Batcher published his paper "Sorting Networks and Their Applications" on 30 April 1968 describing networks that have a fast sorting or ordering capability. Such networks could sort $2^k$ words in $\frac{1}{2}k(k+1)$ steps and could be used as a multiple-input, multiple-output switching network. They have the advantages over a normal crossbar of both requiring less hardware (an $n$-input $n$-output switching network could be built with approximately $\frac{1}{4}n(\log n)^2$ elements as opposed to $n^2$ in a normal crossbar) and having a constant fan-in, fan-out requirement on their elements. These networks allow thousands input and output lines to be integrated with a reasonable amount of hardware. They address the problem because they can be used as switching networks (networks which establish communication paths between input and output lines).

## Sorting Networks as Switching Networks

Consider a system with multiple input and output lines, where each output line is assigned a numerical address. To communicate with the output lines, the input lines send data along with the numerical address of the output that should receive it. The network then sorts the address-data pairs based on the input addresses and sends the corresponding data to the correct output lines.

For instance, consider a network where the numerical addresses of the output lines are $[1,2,3,4,5]$, and the input addresses are $[3,1,2,5,4]$, each associated with a data input. The network sorts the input addresses (along with their corresponding data) into the order $[1,2,3,4,5]$, ensuring that each data input is sent to its corresponding output line.

However, this approach assumes that each input line sends data to a unique output line, which is normally not the case, as an output line may receive requests from several input lines. This is known as the **conflict-resolution problem**.

### Conflict Resolution

To resolve this issue, we modify the aforementioned system in a few ways.

Firstly, instead of sending the actual data immediately, each active input now sends a request containing the desired output address, a control bit set to 1, and a priority number. The sorting network groups the inputs with the same address and orders them according to their priority number.

Secondly, each output line contains an additional item, an **output marker**, which identifies the corresponding output line. Like an input request, it includes the output line address, but contains no data and has a control bit of 0, which distinguishes it from real input requests. We then merge these markers with the already sorted input requests into a single list. Since the items are ordered by address, each output marker is placed immediately after all input requests directed to its corresponding output.

Thirdly, we introduce a new component, the **adjacent-word transfer network**, which examines the resulting list. This component looks at each output marker and checks the item immediately above it. If the control bit is 1, this means that it is a real input request, and a connection is established with the corresponding output line. Otherwise (if the control bit is 0), no connection is established. Since the input requests are also ordered according to their priority numbers, the input with the lowest priority number is selected in each case.

Finally, the adjacent-word transfer network sends signals back along the established communication paths. These signals notify the input and output lines whether their connection was successfully established. Once this process is complete, the actual data can be transmitted through the established connections.

### Other Applications

On top of this, there were other applications for these networks, such as implementing a multi-access memory, a multi-access content-addressable memory, and a multiprocessor. Of course, they may also simply be used for sorting and merging.

## Comparison Elements and Bitonic Sorters

A fundamental building block of these networks are comparison elements, which are components that receive two numbers $A$ and $B$ and present their minimum on their $L$ output and their maximum on the $H$ output. comparison elements can also be bi-directional, which allows the information to also travel in the opposite direction,

![Comparison Element](figures/comparator.png)

*Figure 3: Symbol for a comparison element. Source: BrainKart (2017).*

Using these components, Batcher provides two methods of constructing a sorting/merging network, "odd-even merging networks" and "bitonic sorters". We will focus on explaining bitonic sorters as well as how they can be extended to build a complete bitonic sort algorithm, we will implement the algorithm and perform an analysis on it.

### Bitonic Sequences

A **sequence** is called bitonic if it is the result of the concatenation of two monotonic sequences, one ascending and one descending. (The definition also includes sequences which are purely monotonically increasing or decreasing).

### Bitonic Merger

A **bitonic merger** is a procedure (or a hardware component that performs that procedure) that takes a bitonic sequence of length $x$ as input and transforms it into a fully sorted sequence using comparison elements. It does so by dividing the sequence into pairs whose positions differ by a distance $d$. where

$$
d = \frac{x}{2}, \frac{x}{4}, \ldots, 1
$$

At each stage, the elements within these pairs are compared using ascending or descending comparators, depending on the desired sorting order. For ascending order, two elements are swapped if the first is greater than the second; for descending order, they are swapped if the first is smaller than the second. The process is repeated with decreasing values of $d$ until $d = 1$, after which point the sequence is sorted.

![Bitonic merger](figures/bitonic_merger.png)

*Figure 4: Construction of bitonic sorters for 4 and 8 numbers. Source: Batcher (1968, k. 307, Fig. 1).*

Please notice that large bitonic sorters can be constructed from a number of smaller bitonic sorters, this allows large networks to be built of standard modules of convenient size.

### Constructing a Sorter for Arbitrary Sequences

A sorter for arbitrary sequences can be constructed from bitonic sorters using the following scheme, commonly known as sorting by merging:

We split the sequences into pairs of two and sort the pairs using a comparator. We then reverse the second sequence and concatenate the two sequences to form bitonic sequences. Next, we apply the bitonic sorter to these sequences and concatenate them again (reversing the second sequence) to form bitonic sequences of greater length. This process repeats until the resulting sequence has the same length as the original one.

## Bitonic Sort Algorithm

We can now formulate the ascending Bitonic Sort algorithm (the descending version can be expressed in an analogous way).

Given an arbitrary sequence $A=[a_1,a_2,\ldots,a_n]$ of length $n$, for now, assume that $n=2^k$:

1. Divide the sequence into pairs of adjacent elements: $(a_1,a_2)$, $(a_3,a_4)$, ..., $(a_{n-1},a_n)$.
2. Apply the ascending comparator to each pair. Now we have $n/2$ pairs of elements in ascending order.
3. Take all the adjacent sorted sequences and combine them in pairs to form bitonic sequences. To do this, the first sequence is kept in ascending order, while the second sequence is reversed (placed in descending order).
4. Now we apply the bitonic merger to each bitonic sequence of length $x$ (in the first case, $x = 4$). Let $d$ be the distance between two elements $a_i$ and $a_{i+d}$, where:

```math
d = \frac{x}{2}, \frac{x}{4}, \ldots, 1
```

   At each stage, we divide the sequence into disjoint pairs whose positions differ by $d$, compare each pair and swap elements that are not in ascending order. This process is repeated for decreasing values of $d$, until $d = 1$.
5. This process is repeated for every pair of adjacent sorted sequences of the same length (in the first case, producing sorted sequences of length 4).

   At each subsequent iteration, the length of the sequences being combined doubles. Therefore, $x$ takes the values $4,8,16,\ldots,n$.
6. Repeat steps 3–5 until we get an array of length $n$; the array is sorted.

## Extension to Arbitrary Input Lengths

The original construction in Batcher's paper describes bitonic sorting networks containing $2^k$ inputs, where $k$ is a positive integer. To apply this algorithm to an array $A$ of arbitrary length $n$, we can define a new array $A'$ of length $m$, where

$$
m=2^{\lceil\log_2 n\rceil}.
$$

We fill the positions of $A'$ up to $n$ with the input elements and fill the remaining positions with a dummy variable (such as $+\infty$ or $-\infty$, as long as we know the positions of all dummy variables after applying the algorithm). In our case, we choose $+\infty$ (in C++, this can be expressed as `INT_MAX`).

For example:

$$
A=[7,2,5,8,1,6],\qquad N=6,\qquad M=8
$$

$$
A'=[7,2,5,8,1,6,+\infty,+\infty]
$$

## Worked Example

Let us go through an example:

$$
A=[7,2,5,8,1,6,3,4]
$$

1. We split $A$ into pairs: $(7,2)$, $(5,8)$, $(1,6)$, $(3,4)$.
2. We apply the ascending comparator: $(2,7)$, $(5,8)$, $(1,6)$, $(3,4)$.
3. We merge $(2,7)$ and $(5,8)$ into a bitonic sequence: $[2,7,8,5]$.
4. Compare at $d=2$ and swap if the elements are not in ascending order: $(2,8)\rightarrow(2,8)$, $(7,5)\rightarrow(5,7)$. Hence, we get $[2,5,8,7]$.
5. Compare at $d=1$ and swap if the elements are not in ascending order: $(2,5)\rightarrow(2,5)$, $(8,7)\rightarrow(7,8)$. Hence, we get $[2,5,7,8]$.
6. Repeating steps 3 and 4 for $(1,6)$ and $(3,4)$, we get $[1,3,6,4]$.
7. We now merge $[1,3,4,6]$ and $[2,5,7,8]$ into a bitonic sequence: $[1,3,4,6,8,7,5,2]$.
8. Compare at $d=4$ and swap if the elements are not in ascending order: $(1,8)\rightarrow(1,8)$, $(3,7)\rightarrow(3,7)$, $(4,5)\rightarrow(4,5)$, $(6,2)\rightarrow(2,6)$. Hence, we get $[1,3,4,2,8,7,5,6]$.
9. Compare at $d=2$ and swap if the elements are not in ascending order: $(1,4)\rightarrow(1,4)$, $(3,2)\rightarrow(2,3)$, $(8,5)\rightarrow(5,8)$, $(7,6)\rightarrow(6,7)$. Hence, we get $[1,2,4,3,5,6,8,7]$.
10. Repeating for $d=1$, we get $[1,2,3,4,5,6,7,8]$; the array is sorted.

If the size of $A$ had not been $2^k$, e.g. $A=[7,2,5,8,1,6,3]$, then we define $A'=[7,2,5,8,1,6,3,+\infty]$. We apply the algorithm to $A'$, and at the end we get $A'=[1,2,3,5,6,7,+\infty]$. We then remove the dummy variable to get $A=[1,2,3,5,6,7]$.

We then apply the algorithm to $A'$, and after that we can start removing the dummy variables, starting from the end of the array.

## Implementation

Before we discuss the details of the implementation, we would like to point out that certain parts of the implementation are slightly different from the theoretical algorithm we presented above. Most of them will be shown as we go, but the most important thing to keep in mind for now is that instead of allocating and deallocating memory every time we need to split an array or merge two arrays, we perform those steps by keeping track of the indices (more precisely, the first index of the array and the number of elements). This allows us to achieve better memory efficiency and reduces the risk of memory leaks. Also, throughout the implementation, we are purely using unsigned integers.

Let us start with the comparators:

```text
PROCEDURE COMPARE-AND-SWAP(A, i, j, is_ascending)

    IF is_ascending = TRUE THEN
        IF A[i] > A[j] THEN
            SWAP(A[i], A[j])
        END IF

    ELSE
        IF A[i] < A[j] THEN
            SWAP(A[i], A[j])
        END IF
    END IF

END PROCEDURE
```

Instead of implementing the ascending and descending comparators separately, we add a new parameter called `is_ascending`, which denotes whether we want to sort in ascending or descending order. In each case, we compare the elements `A[i]` and `A[j]` and, according to the `is_ascending` parameter, swap them if needed.

Next, we need to implement the bitonic merger:

```text
PROCEDURE BITONIC-MERGE(A, low, count, is_ascending)

    IF count <= 1 THEN
        RETURN
    END IF

    half ← count / 2

    FOR i ← low TO low + half - 1 DO
        COMPARE-AND-SWAP(A, i, i + half, is_ascending)
    END FOR

    BITONIC-MERGE(A, low, half, is_ascending)
    BITONIC-MERGE(A, low + half, half, is_ascending)

END PROCEDURE
```

Here, `A` is the array, `low` is the index of the first element of the array, `count` is the number of elements in the array, and `is_ascending`, as in the previous case, denotes the order in which we want to sort the array. If the array contains only one element or is empty, it is trivially sorted and bitonic, so we can just return the array. The `half` variable is equivalent to the aforementioned $d$, the comparison distance. The last element is at `low + half - 1` (as `A` is 0-indexed), so we iterate from `low` to `low + half - 1`, running the COMPARE-AND-SWAP procedure on distinct pairs at a distance of `half`. Now, instead of halving the variable `half` until it is equal to 1 and comparing the elements for each distance value of `half`, we recursively call the procedure on each half of the array, which has the same effect. For example, if, after the first for loop, we have the array $[0,1,2,3,4,5,6,7]$ and `half = 4`, doing comparisons at `half = 2` ($[0,2]$, $[1,3]$, $[2,4]$, $[3,5]$, $[4,6]$, $[5,7]$) is equivalent to calling the procedure on the two arrays $[0,1,2,3]$ and $[4,5,6,7]$. Then, for each array, `half = 2`, and we do the same comparisons (there is no need to merge the results of the recursive calls, as the splitting was done through indexing).

Now, we can implement the bitonic sort:

```text
PROCEDURE BITONIC-SORT(A, low, count, is_ascending)

    IF count <= 1 THEN
        RETURN
    END IF

    half ← count / 2

    BITONIC-SORT(A, low, half, TRUE)
    BITONIC-SORT(A, low + half, half, FALSE)

    BITONIC-MERGE(A, low, count, is_ascending)

END PROCEDURE
```

If the array contains only one element or is empty, it is trivially sorted, and so we return. At each step, we save the midpoint of the array in the variable `half` and use that variable to recursively call the function on each half of the array. Finally, we run the bitonic merge on the entire array. Here, we utilize the fact that we have implemented both the ascending and descending versions of the algorithm in BITONIC-SORT and in COMPARE-AND-SWAP, so instead of sorting both halves in ascending order and then reversing the second half, we sort the first half in ascending order and the second half in descending order. Please notice that this implementation conveniently covers steps 1 and 2 of the previous description of the algorithm. We can see this in the following demonstration:

![Bitonic sort demonstration](figures/bitonic_sort_demonstration.png)

*Figure 5: Bitonic sort demonstration.*

Next, we define a procedure to find the next power of two. This will be useful in the next step:

```text
PROCEDURE NEXT-POWER-OF-TWO(value)

    result ← 1

    WHILE result < value DO
        result ← result * 2
    END WHILE

    RETURN result

END PROCEDURE
```

We keep multiplying 1 by 2 until the `result` variable is larger than the `value`; hence, it is the next power of two.

Finally, we can define our SORT function:

```text
PROCEDURE SORT(A, n, is_ascending)

    original_size ← n

    IF original_size <= 1 THEN
        RETURN
    END IF

    padded_size ← NEXT-POWER-OF-TWO(original_size)

    IF padded_size = original_size THEN
        BITONIC-SORT(A, 0, original_size, is_ascending)
        RETURN
    END IF

    CREATE temporary array T of size padded_size

    FOR i ← 0 TO original_size - 1 DO
        T[i] ← A[i]
    END FOR

    IF is_ascending = TRUE THEN
        padding_value ← INT_MAX
    ELSE
        padding_value ← INT_MIN
    END IF

    FOR i ← original_size TO padded_size - 1 DO
        T[i] ← padding_value
    END FOR

    BITONIC-SORT(T, 0, padded_size, is_ascending)

    FOR i ← 0 TO original_size - 1 DO
        A[i] ← T[i]
    END FOR

    DEALLOCATE T

END PROCEDURE
```

We first store the original size of the array in a variable called `original_size`. If the size is 0 or 1, as before, we do not need to perform any operations, as the array is trivially sorted. Subsequently, we compute the size of the padded array. The padded array is an array whose size is a power of 2 and is obtained by adding dummy elements to the original array. If the size of the original array is already a power of 2, then we do not need to allocate memory for a new array, as we can perform the sort on the original one. Otherwise, we first allocate memory for an array `T` of size `padded_size`. Afterward, we copy all the elements from the original array to `T`. Then, we need to decide which padding value (dummy element) we are going to use: if the sorting order is ascending, we use `INT_MAX`; otherwise, we use `INT_MIN`. We fill the remaining positions in `T` with the padding values, sort `T` in the desired order, and copy the elements from `T` to `A` only up to the size of `A`, which is the original size. This gives us the original sorted array, as the dummy elements are guaranteed to be in positions `original_size` to `padded_size - 1`, regardless of the sorting order. Finally, we deallocate `T`. It is worth pointing out that this is the only case in which we allocate and/or deallocate an array in our implementation.

## Complexity Analysis

### Time Complexity

We will analyse the running time of the implemented algorithm using the RAM model. Under this model, all elementary operations, such as arithmetic operations, comparisons, and array indexing, take constant time.

Let $n$ be the size of the array $A$. We can start with the COMPARE-AND-SWAP function. No matter what the value of $n$ is, we run the function from top to bottom only once, and each operation within the function takes constant time, as it only contains comparisons and swaps. Therefore, its complexity is $\Theta(1)$.

Moving on to the BITONIC-MERGE function, we have two recursive calls, each calling the function with half the size of $A$. The variable `count` corresponds to $n$, the size of the input. In the rest of the function, we perform one comparison (`IF count <= 1`) and one assignment (`half ← count / 2`), both of which take constant time, which we can denote by $c_1$ and $c_2$, respectively. We also have a for loop that runs $n/2$ times, calling the COMPARE-AND-SWAP function, which has complexity $\Theta(1)$ and therefore takes constant time. We can denote this cost by $c_3$.

Hence, in the non-recursive part of the function, we perform $c_1 + c_2 + n/2 \cdot c_3$ operations. The number of operations therefore grows linearly with $n$, and the complexity of the non-recursive part of the function is $\Theta(n)$.

Let $T_{\text{BITONIC-MERGE}}$ be the time required to execute the function. We can form the following recurrence relation:

$$
T_{\text{BITONIC-MERGE}}(n) =
\begin{cases}
2T_{\text{BITONIC-MERGE}}(n/2) + \Theta(n), & n > 1\\
c_1, & n \leq 1
\end{cases}
$$

Here, we can apply the Master Theorem. Writing $T_{\text{BITONIC-MERGE}}$ in the form $T(n) = aT(n/b) + f(n)$, we obtain $a = b = 2$ and $f(n) = \Theta(n)$. This is the second case of the Master Theorem,

$$
f(n) = \Theta\left(n^{\log_b a}\log^k n\right)
$$

for some constant $k \geq 0$, where $k = 0$. Thus, we have:

$$
T_{\text{BITONIC-MERGE}}(n)
= \Theta\left(n^{\log_b a}\log^{k+1}n\right)
= \Theta(n\log n).
$$

The BITONIC-SORT function includes two recursive calls, one call to BITONIC-MERGE, and two constant-time operations: a comparison (`IF count <= 1`) and an assignment (`half ← count / 2`), taking $c_1$ and $c_2$ time, respectively. Since BITONIC-MERGE has complexity $\Theta(n\log n)$, we can deduce that the running time of the non-recursive part of BITONIC-SORT is of order $\Theta(n\log n) + c_1 + c_2 = \Theta(n\log n)$.

Let $T_{\text{BITONIC-SORT}}$ be the time required to execute the function. We can express the following recurrence relation:

$$
T_{\text{BITONIC-SORT}}(n) =
\begin{cases}
2T_{\text{BITONIC-SORT}}(n/2) + \Theta(n\log n), & n > 1\\
c_1, & n \leq 1
\end{cases}
$$

Once again, we can apply the Master Theorem. This time, $a = b = 2$, $f(n) = \Theta(n\log n)$, and therefore $k = 1$. As a result, we have:

$$
T_{\text{BITONIC-SORT}}(n) = \Theta(n\log^{k+1}n) = \Theta(n\log^2 n).
$$

Following that, we have the NEXT-POWER-OF-TWO function. It contains an assignment (`result ← 1`) at the beginning and a return at the end, taking constant times $c_1$ and $c_3$, respectively, as well as a while loop. Each iteration of the while loop takes constant time, as it performs only one assignment (`result ← result * 2`).

The while loop repeatedly doubles the variable `result` (starting at 1) until it reaches or exceeds the value of `value`. Let $k$ be the number of iterations of the loop. At each iteration, we have $result = 2^k$. The loop stops as soon as $2^k$ exceeds or equals $n$. Hence, $2^{k-1}$ must be strictly smaller than $n$, giving:

$$
2^{k-1} < n \leq 2^k
\iff
k-1 < \log_2 n \leq k
\iff
\log_2 n \leq k < \log_2 n + 1.
$$

More specifically, $k = \lceil \log_2 n \rceil$, which grows logarithmically. As a result,

$$
T_{\text{NEXT-POWER-OF-TWO}}(n) = \Theta(\log n).
$$

Lastly, we can determine the time complexity of our SORT function:

```text
1.  PROCEDURE SORT(A, n, is_ascending)

2.      original_size ← n

3.      IF original_size <= 1 THEN
4.          RETURN
5.      END IF

6.      padded_size ← NEXT-POWER-OF-TWO(original_size)

7.      IF padded_size = original_size THEN
8.          BITONIC-SORT(A, 0, original_size, is_ascending)
9.          RETURN
10.     END IF

11.     CREATE temporary array T of size padded_size

12.     FOR i ← 0 TO original_size - 1 DO
13.         T[i] ← A[i]
14.     END FOR

15.     IF is_ascending = TRUE THEN
16.         padding_value ← INT_MAX
17.     ELSE
18.         padding_value ← INT_MIN
19.     END IF

20.     FOR i ← original_size TO padded_size - 1 DO
21.         T[i] ← padding_value
22.     END FOR

23.     BITONIC-SORT(T, 0, padded_size, is_ascending)

24.     FOR i ← 0 TO original_size - 1 DO
25.         A[i] ← T[i]
26.     END FOR

27.     DEALLOCATE T

28. END PROCEDURE
```

We can summarize the information in the following table, where $`m = \text{padded\_size}`$:

| Line | Operation                                         | Times            | Unit cost                           |
| ---- | ------------------------------------------------- | ---------------- | ----------------------------------- |
| 2    | Assign `n` to `original_size`                     | $1$              | $c_1$                               |
| 3    | Check whether `original_size <= 1`                | $1$              | $c_2$                               |
| 4    | Return (if condition is true)                     | $0$ or $1$       | $c_3$                               |
| 6    | Calculate `padded_size` using `NEXT-POWER-OF-TWO` | $0$ or $1$       | $T_{\text{NEXT-POWER-OF-TWO}}(n)$   |
| 7    | Check whether `padded_size = original_size`       | $0$ or $1$       | $c_4$                               |
| 8    | Call `BITONIC-SORT` on the original array        | $0$ or $1$       | $T_{\text{BITONIC-SORT}}(n)$        |
| 9    | Return (if condition is true)                     | $0$ or $1$       | $c_3$                               |
| 11   | Allocate temporary array `T`                      | $0$ or $1$       | $c_5$                               |
| 12   | Initialize loop index                             | $0$ or $1$       | $c_6$                               |
| 12   | Increment loop index                              | $0$ or $n$       | $c_7$                               |
| 13   | Copy an element from `A` to `T`                   | $0$ or $n$       | $c_8$                               |
| 15   | Check sorting order                               | $0$ or $1$       | $c_9$                               |
| 16   | Assign `INT_MAX` to `padding_value`               | $0$ or $1$       | $c_{10}$                            |
| 18   | Assign `INT_MIN` to `padding_value`               | $0$ or $1$       | $c_{10}$                            |
| 20   | Initialize loop index                             | $0$ or $1$       | $c_6$                               |
| 20   | Increment loop index                              | $0$ or $m-n$     | $c_7$                               |
| 21   | Assign padding value to `T[i]`                    | $0$ or $m-n$     | $c_{10}$                            |
| 23   | Call `BITONIC-SORT` on the temporary array       | $0$ or $1$       | $T_{\text{BITONIC-SORT}}(m)$        |
| 24   | Initialize loop index                             | $0$ or $1$       | $c_6$                               |
| 24   | Increment loop index                              | $0$ or $n$       | $c_7$                               |
| 25   | Copy an element from `T` to `A`                   | $0$ or $n$       | $c_8$                               |
| 27   | Deallocate temporary array `T`                    | $0$ or $1$       | $c_{11}$                            |

In the best case, we have an array $A$ of length $n = 2^p$, for some integer $p > 0$. In this case, the code will execute lines 2–9, skipping line 4. Hence:

$$
T_{\text{SORT}}(n) = c_1 + c_2 + T_{\text{NEXT-POWER-OF-TWO}}(n) + c_4 + T_{\text{BITONIC-SORT}}(n) + c_3
$$

$$
T_{\text{BITONIC-SORT}}(n) = \Theta(n\log^2 n)
$$

even in the best case, as the algorithm still performs all the comparisons and recursive calls, and only the swap operations are skipped. We already know that $T_{\text{NEXT-POWER-OF-TWO}}(n) = \Theta(\log n)$. Therefore:

$$
T_{\text{SORT}}(n)
= c_1 + c_2 + \Theta(\log n) + c_4 + \Theta(n\log^2 n) + c_3
= \Theta(n\log^2 n).
$$

In the worst case, we have an array $A$ of length $n > 1$, where $n$ is not a power of two and $A$ is sorted in the opposite order. In this case, the program will execute the code from top to bottom, skipping lines 8 and 9 and executing either line 16 or line 18 (but not both). Consequently:

$$
\begin{aligned}
T_{\text{SORT}}(n) ={}&
c_1 + c_2 + T_{\text{NEXT-POWER-OF-TWO}}(n) + c_4 + c_5 + c_6 \\
&+ n\cdot c_7 + n\cdot c_8 + c_9 + c_{10} + c_6 \\
&+ (m-n)c_7 + (m-n)c_{10} + T_{\text{BITONIC-SORT}}(m) \\
&+ c_6 + n\cdot c_7 + n\cdot c_8 + c_{11}
\end{aligned}
$$

Simplifying:

$$
T_{\text{SORT}}(n)
= T_{\text{BITONIC-SORT}}(m) + \Theta(\log n)
+ n(2c_7 + 2c_8 - c_7 - c_{10})
+ m(c_7 + c_{10})
$$

We know that $m = 2^{\lceil \log_2 n \rceil}$, so $n < m < 2n$. In particular, $T_{\text{BITONIC-SORT}}(m) = \Theta(m\log^2 m) = \Theta(n\log^2 n)$, and we can write:

$$
\begin{aligned}
T_{\text{SORT}}(n) ={}&
\Theta(n\log^2 n) + \Theta(\log n) \\
&+ n(2c_7 + 2c_8 - c_7 - c_{10}) \\
&+ 2^{\lceil \log_2 n \rceil}(c_7 + c_{10}) \\
={}& \Theta(n\log^2 n).
\end{aligned}
$$

Therefore, the complexity of our implementation, $T_{\text{SORT}}(n)$, is $\Theta(n\log^2 n)$ in any case.

### Space Complexity

There are two sources of additional memory:

1. The temporarily allocated array `T`.
2. The recursion stack used by BITONIC-SORT and BITONIC-MERGE.

For the auxiliary space used by the temporary array, we create an array `T` of length $`\text{padded\_size} = 2^{\lceil \log_2 n \rceil}`$. We know that $`n \leq \text{padded\_size} < 2n`$. The array uses at least $n$ and at most $2n - 1$ units of memory, so space complexity grows linearly with $n$. Let $S(n)$ denote the space complexity of an input of size $n$. We therefore have:

$$
S_{\text{temporary}}(n) = \Theta(n)
$$

At each recursive call of BITONIC-MERGE, the size of the array segment being processed is divided by 2, and we stop when the size reaches 1. Each recursive call uses a constant amount of stack memory, as it only contains elementary operations in the non-recursive section. Therefore, the maximum recursion depth is $\log_2 n$ and $S_{\text{BITONIC-MERGE}}(n) = \Theta(\log_2 n)$.

At each recursive call of BITONIC-SORT, we call BITONIC-SORT twice, each using half of the array segment, and then we call BITONIC-MERGE on the resulting array after the two recursive calls. With the same reasoning as for BITONIC-MERGE, the maximum recursion depth is $\log_2 n$. After both recursive calls finish, the function invokes BITONIC-MERGE, which has a space complexity of $\Theta(\log_2 n)$. The maximum stack usage is the current BITONIC-SORT call stack plus the BITONIC-MERGE call stack, and thus:

$$
S_{\text{BITONIC-SORT}}(n) = \Theta(\log n) + \Theta(\log n) = \Theta(\log n)
$$

Therefore, the total space complexity is:

$$
S_{\text{SORT}}(n) = \Theta(n) + \Theta(\log n) = \Theta(n)
$$


## Correctness Testing

Before measuring the performance of our implementation, we need to be confident that it sorts correctly. A fast sorting routine is worthless if its output is wrong, and every timing we report later assumes that the code being timed is correct. We therefore wrote an automated test program, `tests/tests.cpp`, which needs no user input. It performs the same steps as `main.cpp` (copy the values into a `SortBuffer`, call `heritage::sort`, read the buffer back), but generates the input in code. Each test is a *check*: the program counts how many checks were run and how many failed, prints a description of every failure (input size, sorting direction, expected and actual output), and exits with code 0 only if every check passed.

The tests are organised in two groups.

**1. Hand-checked cases.** These are small arrays whose correct output we wrote down by hand. They cover the situations listed under "Testing" in `README.md` and the two worked examples of this report. Ten of them are sorted in ascending order and eight in descending order.

**2. Comparison against `std::sort` (differential testing).** We generate random arrays, sort a copy of each with our implementation and another copy with the C++ standard library's `std::sort` (with `std::greater<int>()` for descending order), and require both results to be identical. Equality of the two vectors proves two things at once: the output is in the requested order, and it contains exactly the same values as the input (no value was lost, duplicated or altered). The arrays cover:

- every size from 1 to 300, plus the sizes 1000, 1023, 1024, 1025, 4096 and 5000;
- both sorting directions;
- two value ranges: the whole `int` range, and the values 0 to 9, which produce many duplicates.

The random number generator (`std::mt19937`) is initialised with a fixed seed, so every run of the program tests exactly the same arrays and any failure can be reproduced.

In total the program performs 1,242 checks (18 hand-checked cases and 1,224 random comparisons), and all of them pass.

### Edge and Boundary Cases

An *edge case* is an input at the extreme of what the algorithm accepts; a *boundary case* is an input at the point where the behaviour of the code changes. In our implementation, the most important boundary is between sizes that are powers of two (sorted directly) and sizes that are not (copied into a padded temporary array). The table below lists the cases we test and why each one matters.

| Case | Why it matters | Where it is tested |
| ---- | -------------- | ------------------ |
| $n = 1$ | Smallest size accepted by `main.cpp`; `sort` returns immediately | Hand-checked (both directions); random comparison |
| $n = 2$, $n = 3$ | Smallest arrays that use a comparator; $n = 3$ is the smallest size that needs padding | Hand-checked ($n = 3$); random comparison |
| $n = 2^k$ (e.g. 256, 1024, 4096) | No padding: the array is sorted in place | Random comparison; benchmark |
| $n = 2^k - 1$ (e.g. 255, 1023) | Padding with a single dummy element | Random comparison |
| $n = 2^k + 1$ (e.g. 257, 1025) | Largest amount of padding: the array is padded to $2^{k+1}$, almost twice its size | Random comparison; benchmark (every $k$ from 4 to 18) |
| Already sorted / reverse-sorted input | Extreme input orders; our hypothesis in the Complexity Analysis section was that input sorted in the opposite order is the worst case | Hand-checked (both directions); benchmark patterns `sorted` and `reverse` |
| Duplicate values | Comparators must handle equal values | Hand-checked; random comparison with values 0 to 9 |
| Negative and positive values | Signed comparisons | Hand-checked; random comparison over the whole `int` range |
| `INT_MIN` and `INT_MAX` | Extreme values of `int` | Hand-checked (both directions) |
| `INT_MAX` in an ascending sort, `INT_MIN` in a descending sort | These values are equal to the padding value, so real elements tie with dummy elements | Hand-checked |
| Ascending and descending order | Both directions use different comparators and different padding values | Every test is run in both directions |

The ties with the padding value deserve a comment. When we sort in ascending order with padding, a real `INT_MAX` cannot be told apart from a dummy `INT_MAX`. This does not cause an error: after sorting, the first $n$ positions of the padded array contain the $n$ smallest values, which are exactly the input values, and copying back only those $n$ positions returns the correct result. The same argument holds for `INT_MIN` in descending order.

The benchmark (next section) also measures how fast the implementation handles two of these cases:

- **Sizes just above a power of two ($n = 2^k + 1$).** One element more than a power of two makes the sort 1.58 to 2.67 times slower than for $2^k$ elements (median times, random input). At the largest size, sorting 262,145 elements took 95.5 ms against 59.3 ms for 262,144 elements, and required a temporary array of 2,097,152 bytes, whereas powers of two need none. Details are in "Cost of padding" below and in Figure 8.
- **Already sorted and reverse-sorted input.** These inputs were faster to sort than random input at every one of the 15 measured sizes, in both directions. At $n = 262144$, sorting in ascending order took 39.6 ms (sorted input) and 38.1 ms (reverse-sorted input) against 59.3 ms (random input). Details are in "Influence of the input order" below and in Figures 9 and 10.

The remaining cases in the table (single elements, duplicates, extreme values and ties with the padding value) concern correctness only and were not timed separately.

## Experimental Performance Analysis

In the Complexity Analysis section we derived, under the RAM model, that our implementation runs in $\Theta(n\log^2 n)$ time and uses $\Theta(n)$ auxiliary memory when padding is needed. Asymptotic notation hides constant factors and only describes behaviour for large $n$, so in this section we measure the implementation on real inputs. The experiments have five goals:

1. to check that the number of operations performed matches the exact count predicted by the theory;
2. to check that the running time grows like $n\log^2 n$;
3. to measure the cost of padding, i.e. of sizes that are not powers of two;
4. to measure whether the order of the input (random, already sorted, reverse-sorted) influences the running time, and thereby evaluate the worst-case hypothesis of the Complexity Analysis section;
5. to measure the auxiliary memory used.

### Benchmark Design

The measurements are produced by the benchmark program `tests/bench.cpp`. It sorts generated arrays with `heritage::sort` and writes one line of CSV per run to `results.csv`. The program varies four parameters:

- **Size.** Every power of two from $2^4 = 16$ to $2^{18} = 262144$, plus the size just above each one, $2^k + 1$. Powers of two double at every step, so on a logarithmic axis they are equally spaced, and they are sorted without padding. The sizes $2^k + 1$ are the worst case for padding: one extra element doubles the size of the array that is actually sorted.
- **Input pattern.** Random values from the whole `int` range (`random`), values already in ascending order (`sorted`) and values already in descending order (`reverse`). Bitonic sort is a sorting network, so the comparisons it performs do not depend on the data, but the number of swaps does. The patterns let us measure how much this matters.
- **Sorting direction.** Ascending and descending, because the two directions use different comparators and different padding values.
- **Repetition.** Every combination of size, pattern and direction is sorted 5 times. Running times vary from run to run because of other processes, caches and changes of the processor's clock speed, so a single measurement is not reliable. We summarise the 5 runs by their median, which, unlike the mean, is not pulled away by a single unusually slow run.

In total this gives $30 \text{ sizes} \times 3 \text{ patterns} \times 2 \text{ directions} \times 5 \text{ repetitions} = 900$ runs.

Several details make the measurements fair and reproducible:

- One input array is generated per size and pattern, and every repetition sorts a fresh copy of it. Sorting the same buffer again would mean sorting an already sorted array, which is a different experiment.
- The random number generator uses a fixed seed, so every execution of the benchmark sorts the same inputs.
- After every run the program checks that the output is sorted, and stops with an error otherwise, so a broken result can never be timed.
- The time is measured by `heritage::ScopedTimer` inside `sort`. It therefore includes everything our implementation does: computing the padded size, allocating and filling the padded array, sorting, copying the result back and freeing the array. It does not include generating the input or checking the output.
- On our test machine all measured times are multiples of $0.1\,\mu s$, and the shortest measured run took $0.4\,\mu s$. Times of the smallest sizes are therefore only a few timer steps long and should be read with care.

The benchmark was compiled with g++ 13.1.0 and the flag `-O2`, and run on an Intel Core i5-10300H processor under Windows 11, version 26H2.

### Measured Quantities

Each line of `results.csv` describes one run. The first four columns identify the run (`n`, `pattern`, `direction`, `repetition`); the remaining six are the fields of `heritage::SortMetrics` recorded by our implementation. In the formulas below, $n$ is the input size and $m$ is the size of the array actually sorted ($m = n$ if $n$ is a power of two, otherwise the next power of two).

| Column | Meaning | Why we measure it | What we expect |
| ------ | ------- | ----------------- | -------------- |
| `comparisons` | Number of calls of the compare-and-swap function | A count of elementary operations that does not depend on the machine; it corresponds to the number of comparators in Batcher's network | Exactly $\frac{m}{4}\log_2 m\,(\log_2 m + 1)$, the same for every pattern, direction and repetition of a given size |
| `element_swaps` | Number of comparisons that actually exchanged two elements | Shows how much work depends on the input | At most `comparisons`; different for each pattern; identical across the 5 repetitions, because they sort the same input |
| `buffer_moves` | Number of values copied into or out of the padded array | Measures the extra work caused by padding | 0 if $n$ is a power of two; otherwise $n + (m - n) + n = m + n$ ($n$ copies in, $m - n$ dummy values, $n$ copies back) |
| `alloc_count` | Number of temporary arrays allocated | Shows when padding allocates memory | 0 if $n$ is a power of two, otherwise 1 |
| `peak_aux_bytes` | Size of the temporary array in bytes | Measures the auxiliary memory of the Space Complexity section | 0 if $n$ is a power of two, otherwise $m \cdot$ `sizeof(int)` |
| `elapsed_us` | Running time of the call to `sort`, in microseconds | The quantity we ultimately care about; it depends on the machine and on noise | Grows like $n\log^2 n$; summarised by the median of the 5 repetitions |

`peak_aux_bytes` only counts the padded array. The recursion stack, which uses $\Theta(\log n)$ memory according to the Space Complexity section, is not measured by the metrics.

### Expected Results

From the analysis in the previous sections we expect the following.

1. **Exact comparison count.** For a power of two $n = 2^k$, bitonic sort performs
   ```math
   C(n) = \frac{n}{4}\,k\,(k+1)
   ```
   comparisons, independently of the input. For a size that is padded to $m$, the count is $C(m)$.
2. **Growth of the running time.** If the running time is proportional to the number of comparisons, then $T(n) \approx c \cdot n\log^2 n$ for some constant $c$ that depends on the machine. Dividing the measured time by $n\log^2 n$ should therefore give a curve that levels off as $n$ grows. It will not be perfectly flat, for two reasons. First, for small $n$ the fixed costs of each call, such as the function call itself and starting and stopping the timer, weigh more. Second, the exact count is $\frac{n}{4}k(k+1)$ rather than $\frac{n}{4}k^2$, so even the number of comparisons divided by $n\log^2 n$ equals $\frac{k+1}{4k}$, which decreases slowly from $0.3125$ at $k = 4$ to about $0.264$ at $k = 18$.
3. **Cost of padding.** An array of $2^k + 1$ elements is padded to $2^{k+1}$, so it requires
   ```math
   \frac{C(2^{k+1})}{C(2^k)} = \frac{2(k+2)}{k}
   ```
   times as many comparisons as an array of $2^k$ elements: 3 at $k = 4$, 2.4 at $k = 10$ and about 2.22 at $k = 18$. If the time follows the comparisons, the running time should grow by a similar factor.
4. **Influence of the input order.** The comparisons are identical for every pattern; only the swaps, and therefore the memory writes, differ. In the Complexity Analysis section we stated, as a hypothesis, that the worst case is an array whose size is not a power of two and that is sorted in the opposite order of the requested one. Expectation 3 covers the first part of this hypothesis (the size); the patterns `sorted` and `reverse` let us test the second part (the input order).
5. **Memory.** For a size $2^k + 1$, the padded array holds $2^{k+1}$ integers, so the auxiliary memory is between $n$ and $2n$ integers, as derived in the Space Complexity section. For powers of two no temporary array is allocated.

### Processing the Results

The 900 lines of `results.csv` are imported into Excel (sheet `results`) and summarised in a second sheet (`processed`) that contains one row per power of two, $k = 4, \ldots, 18$. Each column answers one of the questions above.

| Column | Definition | Purpose |
| ------ | ---------- | ------- |
| `k`, `n` | $k$ and $n = 2^k$ | One row per power of two. Since $n = 2^k$, $\log_2 n = k$, which keeps the formulas exact |
| `comparisons` | `comparisons` measured for size $n$ | The measured work for $n$ (expectation 1) |
| `predicted` | $\frac{n}{4}k(k+1)$ | The work predicted by the theory |
| `match` | TRUE if the measured and predicted counts are equal, and the count is the same in all 30 runs of that size | Confirms the exact formula and that the comparisons do not depend on the input |
| `random`, `sorted`, `reverse` | Median `elapsed_us` of the 5 ascending runs for each pattern | The running time for each input order (expectations 2 and 4) |
| `ns per n·log²n` | $\dfrac{1000 \cdot \text{random}}{n\,k^2}$ | Time divided by $n\log^2 n$, converted from microseconds to nanoseconds. If $T(n) \approx c\,n\log^2 n$, this column tends to the constant $c$, so a curve that levels off confirms the growth rate (expectation 2) |
| `n+1` | $n + 1 = 2^k + 1$ | The boundary case with the most padding |
| `comparisons n+1` | `comparisons` measured for size $n + 1$ | The measured work for the padded size |
| `predicted n+1` | $\frac{2n}{4}(k+1)(k+2)$ | The predicted work: $n + 1$ is padded to $m = 2n = 2^{k+1}$, so $\log_2 m = k + 1$ |
| `random n+1` | Median `elapsed_us` of the 5 ascending runs with random input of size $n + 1$ | The running time of the padded size |
| `time ratio` | `random n+1` / `random` | How much longer one extra element makes the sort, as measured |
| `comparisons ratio` | `comparisons n+1` / `comparisons` | How much more work one extra element causes, as predicted: exactly $\frac{2(k+2)}{k}$ |

Comparing the last two columns tells us whether the running time follows the number of comparisons. If the time ratio is close to the comparisons ratio, the cost of one comparison is the same with and without padding. If it is lower or higher, comparisons are cheaper or more expensive in the padded array, and the difference has to be explained.

### Results

Table 1 summarises the `processed` sheet. Times are medians of 5 runs in microseconds, for ascending order. The columns are explained in the previous subsection.

| $k$ | $n$ | comparisons (= predicted) | random (µs) | sorted (µs) | reverse (µs) | ns per n·log²n | random, $n+1$ (µs) | time ratio | comparisons ratio |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 4 | 16 | 80 | 0.6 | 0.4 | 0.5 | 2.34 | 1.6 | 2.67 | 3.00 |
| 5 | 32 | 240 | 1.2 | 1.0 | 0.9 | 1.50 | 2.5 | 2.08 | 2.80 |
| 6 | 64 | 672 | 3.9 | 2.2 | 2.1 | 1.69 | 8.9 | 2.28 | 2.67 |
| 7 | 128 | 1,792 | 7.1 | 5.2 | 5.0 | 1.13 | 14.0 | 1.97 | 2.57 |
| 8 | 256 | 4,608 | 18.2 | 11.8 | 11.7 | 1.11 | 34.7 | 1.91 | 2.50 |
| 9 | 512 | 11,520 | 45.6 | 27.3 | 27.3 | 1.10 | 87.6 | 1.92 | 2.44 |
| 10 | 1,024 | 28,160 | 143.0 | 62.7 | 62.8 | 1.40 | 226.6 | 1.58 | 2.40 |
| 11 | 2,048 | 67,584 | 242.8 | 142.8 | 143.6 | 0.98 | 424.1 | 1.75 | 2.36 |
| 12 | 4,096 | 159,744 | 555.5 | 498.5 | 370.5 | 0.94 | 1,038.0 | 1.87 | 2.33 |
| 13 | 8,192 | 372,736 | 1,299.3 | 723.8 | 727.5 | 0.94 | 2,199.5 | 1.69 | 2.31 |
| 14 | 16,384 | 860,160 | 2,699.5 | 1,691.6 | 1,606.9 | 0.84 | 6,292.8 | 2.33 | 2.29 |
| 15 | 32,768 | 1,966,080 | 6,482.2 | 3,521.6 | 3,522.9 | 0.88 | 14,562.4 | 2.25 | 2.27 |
| 16 | 65,536 | 4,456,448 | 13,358.6 | 8,419.6 | 7,729.8 | 0.80 | 21,125.9 | 1.58 | 2.25 |
| 17 | 131,072 | 10,027,008 | 27,663.5 | 16,717.6 | 16,309.2 | 0.73 | 47,029.9 | 1.70 | 2.24 |
| 18 | 262,144 | 22,413,312 | 59,251.8 | 39,609.0 | 38,054.9 | 0.70 | 95,487.7 | 1.61 | 2.22 |

*Table 1: Summary of the benchmark results (sheet `processed`).*

#### Operation counts and memory (expectations 1 and 5)

The measured number of comparisons equals the predicted $\frac{m}{4}\log_2 m\,(\log_2 m + 1)$ for all 30 sizes, and it is the same in all 30 runs of each size (3 patterns × 2 directions × 5 repetitions): the `match` column is TRUE in every row, and `comparisons n+1` equals `predicted n+1` in every row. This confirms both the exact comparison count of Batcher's network and the fact that the comparisons do not depend on the input.

The other counters also behave exactly as predicted in all 900 runs: `buffer_moves` is $0$ for powers of two and $m + n$ otherwise, `alloc_count` is $0$ or $1$, and `peak_aux_bytes` is $0$ for powers of two and $4m$ otherwise (4 bytes per `int`). The auxiliary memory therefore ranges from 128 bytes at $n = 17$ to 2,097,152 bytes (2 MiB) at $n = 262145$, while sizes that are powers of two need no temporary array at all.

`element_swaps` is identical in the 5 repetitions of every case, as expected, since they sort the same input.

#### Growth of the running time (expectation 2)

![Running time against input size](figures/results/perf_time_vs_n.png)

*Figure 6: Median running time against the input size, for the three input patterns (ascending order, both axes logarithmic). Source: own measurements.*

On logarithmic axes, the running time for every pattern lies close to a straight line (Figure 6), from 0.6 µs at $n = 16$ to 59.3 ms at $n = 262144$ for random input. Over the last four doublings (from $n = 16384$ to $n = 262144$), each doubling of $n$ multiplied the time by 2.06 to 2.40, while $n\log^2 n$ grows by 2.24 to 2.30 per doubling.

![Running time divided by n log squared n](figures/results/perf_normalised_time.png)

*Figure 7: Running time divided by $n\log^2 n$, in nanoseconds. A flat curve would mean that the time is exactly proportional to $n\log^2 n$. Source: own measurements.*

Figure 7 divides the time by $n\log^2 n$. For random input the value falls from 2.34 ns at $n = 16$ to 0.70 ns at $n = 262144$; for sorted and reverse-sorted input it falls from 1.56 and 1.95 ns to 0.47 and 0.45 ns. Apart from some upward bumps between neighbouring sizes, the curves fall as $n$ grows, so over the measured range the running time does not grow faster than $n\log^2 n$. The curves also do not level off yet: between $n = 2048$ and $n = 262144$ the value for random input still drops by 29%, of which the slowly decreasing factor $\frac{k+1}{4k}$ explained under "Expected Results" accounts for only about 3%. Over the sizes we measured, the running time therefore grows somewhat more slowly than $n\log^2 n$. Our measurements cannot determine the cause or whether the curve levels off for larger $n$. For the smallest sizes, part of the decline is plausibly due to fixed costs per call (function calls, starting and stopping the timer), which weigh more when there are few comparisons; effects of the hardware, such as caches and changes of the processor's clock speed, are not part of the RAM model and may also contribute. Isolated bumps, such as random input at $n = 1024$ or sorted input at $n = 4096$, show that some medians are still affected by measurement noise.

#### Cost of padding (expectation 3)

![Cost of one extra element](figures/results/perf_padding_cost.png)

*Figure 8: Time ratio and comparisons ratio between $2^k + 1$ and $2^k$ elements (random input, ascending order). Source: own measurements.*

Sorting $2^k + 1$ elements takes 1.58 to 2.67 times as long as sorting $2^k$ elements, while it requires exactly $\frac{2(k+2)}{k}$ times as many comparisons, between 3.00 ($k = 4$) and 2.22 ($k = 18$). At 14 of the 15 sizes, the time ratio is lower than the comparisons ratio; the only exception is $n = 16384$ (2.33 against 2.29). In other words, a comparison costs less time in a padded array than in an array without padding, even though the measured time of the padded case also includes allocating the temporary array and the $m + n$ buffer moves. Our measurements do not show why. A possible explanation, which we did not test, is that the padding values are all equal to `INT_MAX`, so comparisons between two padding values never swap, and their outcome is easy for the processor to predict.

Since every size from $2^k + 1$ to $2^{k+1}$ is padded to the same $2^{k+1}$ elements and therefore performs the same comparisons, sizes just above a power of two do the most work per input element. In our measurements, one extra element beyond a power of two cost 1.6 to 2.7 times the running time and a temporary array of about twice the input size.

#### Influence of the input order (expectation 4)

![Running time by input order](figures/results/perf_input_patterns1.png)

*Figure 9: Median running time for each input pattern and sorting direction, at $n = 262144$. Source: own measurements.*

![Share of comparisons that swapped](figures/results/perf_input_patterns2.png)

*Figure 10: Share of the comparisons that swapped two elements, for each input pattern and sorting direction, at $n = 262144$. Source: own measurements.*

As predicted, all patterns perform exactly the same comparisons. The number of swaps is also almost the same: at $n = 262144$, between 49.7% and 50.3% of the comparisons swapped two elements, for every pattern and direction (Figure 10). Input in the opposite order of the requested one causes the most swaps at most sizes (13 of 15 sizes in ascending order, 14 of 15 in descending order), but only marginally: at $n = 262144$ in ascending order, reverse-sorted input caused 11,272,182 swaps against 11,205,145 for random input, about 0.6% more.

The running time, however, differs clearly (Figure 9). Random input was the slowest pattern at all 15 sizes, in both directions. At $n = 262144$ in ascending order, random input took 59.3 ms, about 1.5 times as long as sorted (39.6 ms) and reverse-sorted input (38.1 ms).

Since the comparisons, the positions in memory that are accessed and, almost exactly, the number of swaps are the same for every pattern, the difference must come from how quickly the processor executes the same operations on different data, which the RAM model does not capture. A likely explanation, which we did not measure, is branch prediction: `compare_and_swap` decides with an `if` statement whether to swap, and the processor guesses the outcome of such decisions in advance. For sorted and reverse-sorted input the decisions are likely to follow regular patterns that are easy to guess; for random input they are not. Confirming this would require hardware performance counters (for example `perf` on Linux) or a version of `compare_and_swap` without a branch.

The sorting direction makes no systematic difference. At $n = 262144$ descending order was about 2% faster for every pattern, but at smaller sizes the difference goes either way (for example, random input took 143.0 µs ascending and 103.4 µs descending at $n = 1024$, but 555.5 µs ascending and 767.0 µs descending at $n = 4096$).

#### Evaluation of the worst-case hypothesis

In the Complexity Analysis section we hypothesised that the worst case for our implementation is an array of length $n > 1$ whose size is not a power of two and that is sorted in the opposite order of the requested one. Our results allow us to evaluate both parts of this hypothesis.

- **Size: confirmed.** Sizes that are not powers of two are padded, and sizes just above a power of two do the most work per element: one extra element beyond $2^k$ cost 1.6 to 2.7 times the running time and a temporary array of about twice the input size (see "Cost of padding").
- **Input order: not confirmed.** In terms of operations, the number of comparisons is identical for every input, and input in the opposite order causes the most swaps at most sizes, but only marginally (about 0.6% more than random input at $n = 262144$). In terms of running time, our results show the opposite of the hypothesis: random input was the slowest pattern at all 15 sizes in both directions, while reverse-sorted input was among the fastest: at $n = 262144$, random input took about 1.5 times as long as reverse-sorted input.

The same holds for the padded sizes $2^k + 1$: random input was the slowest pattern at every padded size in ascending order, and at every padded size except the two smallest ($n = 17$ and $n = 33$, whose times are only a few timer steps long) in descending order. Among the inputs we measured, the slowest case on our machine is therefore a random input whose size is just above a power of two. Our Complexity Analysis uses the RAM model, which counts operations, and in those terms the opposite order is indeed (marginally) the most expensive input. The running time, however, also depends on how the processor executes these operations, which the RAM model does not describe.

#### Measurement noise

The 5 repetitions of a case sort the same input, so their differences are pure measurement noise. For $n \ge 1024$, the difference between the slowest and the fastest of the 5 runs was typically 5.9% of the median, but reached 74.8% in one case. The first repetition was the slowest of the five in 90 of the 180 cases, whereas it would be the slowest in about one case in five if the order of the runs did not matter. Both observations justify summarising the repetitions by their median rather than by a single run or by the mean.

#### Summary

- The implementation performs exactly the number of comparisons predicted by the theory, for every size and input.
- Over the measured range, the running time grows no faster than $n\log^2 n$, and in fact slightly more slowly (apart from some bumps caused by noise); the measurements do not show whether the normalised time levels off for larger $n$.
- Sizes just above a power of two do the most work per element: one extra element cost 1.6 to 2.7 times the running time and a temporary array of about twice the input size, but less time than the extra comparisons alone would predict.
- The input order barely changes the number of operations, but random input is about 1.5 times slower than sorted or reverse-sorted input.
- Our worst-case hypothesis is confirmed for the size of the input (padding) but not for its order: input sorted in the opposite order causes marginally more swaps, but it is among the fastest inputs to sort, while random input is the slowest.
- The auxiliary memory matches the Space Complexity section: none for powers of two, $4m$ bytes otherwise.


## References

Anderson, J.P. (1964) 'The Burroughs D825', *Datamation*, 10(4), pp. 30–34. Available at: https://www.bitsavers.org/magazines/Datamation/196404.pdf (Accessed: 17 November 2026).

Batcher, K.E. (1968) 'Sorting networks and their applications', in *Proceedings of the Spring Joint Computer Conference (AFIPS '68)*, 30 April–2 May 1968, pp. 307–314. Association for Computing Machinery. Available at: https://doi.org/10.1145/1468075.1468121 (Accessed: 17 November 2026).

BrainKart (2017) 'Parallel hardware'. Available at: https://www.brainkart.com/article/Parallel-Hardware_9324/ (Accessed: 17 November 2026).

United States Congress, Joint Economic Committee, Subcommittee on Economy in Government (1970) *Economy in government property management: Procurement of data processing equipment*. 91st Congress, 2nd Session, 1 July 1970. Washington, DC: U.S. Government Printing Office. Available at: https://www.govinfo.gov/content/pkg/CHRG-91jhrg49580/pdf/CHRG-91jhrg49580.pdf (Accessed: 17 November 2026).