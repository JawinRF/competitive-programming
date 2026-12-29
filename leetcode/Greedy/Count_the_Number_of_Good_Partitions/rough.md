# LC 2963 — Count the Number of Good Partitions

## Original discussion

> Wait, isn't the next one also straightforward? Isn't it just like I need to have duplicate occurrences of a number in the same subarray? So define an interval that says like the first occurrence of a number and last occurrence of a number. Overlapping intervals, you just do the union. Now after that, what intervals are left? They are not overlapping. Just count the number of such intervals. And do stars and bars. It looks like it works. If you have one, two, three, four, then intervals is like 0,0, 1,1, 2,2, 3,3 and that's all. And after union we have still four intervals. We need to stars and bars. You get answer as 8. When you have 1,1, 1,1, then there's only one single interval. Stars and bars also gives you one answer. When you have 1,2, 1,3, then you have two intervals, one going from 0 to 2 and another one going from 3 to 3. Then when you do stars and bars, you get answer 2

**Yes. You've essentially solved it already.**

Your entire reasoning is correct.

1. Construct an interval `[first[x], last[x]]` for every distinct element.
2. Merge overlapping intervals.
3. Let the number of remaining intervals be $m$.

Each merged interval is indivisible because cutting anywhere inside it would separate occurrences of at least one element.

### Your stars and bars observation

Suppose you have four independent blocks:

```plaintext
[A] | [B] | [C] | [D]
```

There are three potential partition boundaries. Each boundary has two independent choices:

- Cut here.
- Don't cut here.

Therefore,

$$
\boxed{\text{answer}=2^{m-1}}
$$

Your stars and bars reasoning also works mathematically. If you want exactly $k$ nonempty subarrays, the number of ways is

$$
\binom{m-1}{k-1}
$$

Summing over every possible $k$:

$$
\sum_{k=1}^{m}\binom{m-1}{k-1}=2^{m-1}
$$

| Array | Merged intervals | Answer |
| --- | --- | --- |
| `[1,2,3,4]` | 4 | 8 |
| `[1,1,1,1]` | 1 | 1 |
| `[1,2,1,3]` | 2 | 2 |

All three of your examples are correct.

## Implementation observations

The saved map-based solution creates one interval `[first[x], last[x]]` per distinct value and sorts those intervals by start. Its time complexity is $O(n\log n)$ and its auxiliary space is $O(n)$.

Another way to generate the intervals is to emit `[i, last[nums[i]]]` for each index. Each extra interval for a repeated value lies inside that value's first-to-last interval, so these extra intervals leave the merged blocks unchanged. The intervals generated in index order are already sorted by start.

[code.cpp](code.cpp) preserves the earlier saved source. In that code, `cnt` counts the gaps between blocks. The first block starts at `0`, and `p` starts at `0`, so the first block does not increment `cnt`. The exponent is therefore `cnt`. [draft.cpp](draft.cpp) preserves the open editor version, which subtracts one again.

## Post-AC optimization

Store the last index of each value. Scan the array from left to right and maintain the largest last index encountered so far. A cut is possible when the current index reaches that maximum and another element follows. With a hash table for last indices, this takes $O(n)$ expected time and $O(n)$ auxiliary space.
