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

   $$
   d = \frac{x}{2}, \frac{x}{4}, \ldots, 1
   $$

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

## References

Anderson, J.P. (1964) 'The Burroughs D825', *Datamation*, 10(4), pp. 30–34. Available at: https://www.bitsavers.org/magazines/Datamation/196404.pdf (Accessed: 17 November 2026).

Batcher, K.E. (1968) 'Sorting networks and their applications', in *Proceedings of the Spring Joint Computer Conference (AFIPS '68)*, 30 April–2 May 1968, pp. 307–314. Association for Computing Machinery. Available at: https://doi.org/10.1145/1468075.1468121 (Accessed: 17 November 2026).

BrainKart (2017) 'Parallel hardware'. Available at: https://www.brainkart.com/article/Parallel-Hardware_9324/ (Accessed: 17 November 2026).

United States Congress, Joint Economic Committee, Subcommittee on Economy in Government (1970) *Economy in government property management: Procurement of data processing equipment*. 91st Congress, 2nd Session, 1 July 1970. Washington, DC: U.S. Government Printing Office. Available at: https://www.govinfo.gov/content/pkg/CHRG-91jhrg49580/pdf/CHRG-91jhrg49580.pdf (Accessed: 17 November 2026).