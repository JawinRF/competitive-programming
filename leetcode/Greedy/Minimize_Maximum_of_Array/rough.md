# [2439. Minimize Maximum of Array](https://leetcode.com/problems/minimize-maximum-of-array/)

### 1. Your approach

For a candidate maximum $m$, you traverse from right to left.

```cpp
c = max(0LL, nums[i]+c-m);
```

Here, `c` represents the minimum excess that must be transferred to the left.

Since the operation only permits transferring values leftward, your traversal direction is essential. [LeetCode](https://leetcode.com/problems/minimize-maximum-of-array/?utm_source=chatgpt.com)

Your feasibility check is monotonic, so binary search applies.

- **Time:** $O(n\log(A_{\max}+1))$
- **Auxiliary space:** $O(1)$

### 2. Can we eliminate binary search entirely?

There's a beautiful mathematical observation here.

Consider any prefix of length $k$.

Since elements can only move leftward, the sum of any prefix can **never decrease**.

Therefore, if the final maximum is $m$, every prefix must satisfy

$$
a_0+a_1+\cdots+a_{k-1}\leq km
$$

Rearranging,

$$
m\geq\left\lceil\frac{\operatorname{prefixSum}(k)}{k}\right\rceil
$$

This must hold for every prefix.

Consequently,

$$
\boxed{\text{ans}=\max_{1\leq k\leq n}
\left\lceil\frac{\operatorname{prefixSum}(k)}{k}\right\rceil}
$$

Your own greedy algorithm proves sufficiency. If excess reaches index zero and causes it to exceed $m$, some prefix must have contained more than its total capacity.
