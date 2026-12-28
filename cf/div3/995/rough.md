# CF 2051E — Best Price

## My approach

For a customer with thresholds `a[i]` and `b[i]`, the price `p` determines the behavior.

| Price | Behavior |
| --- | --- |
| `p <= a[i]` | Buys and leaves a positive review |
| `a[i] < p <= b[i]` | Buys and leaves a negative review |
| `p > b[i]` | Does not buy |

- Consider each distinct value of `a[i]` and `b[i]` as a candidate price.
- Between consecutive thresholds, customer behavior stays the same. For integer prices, each region ends at a threshold because customers change behavior only when the price exceeds a threshold. With the same buyers and reviews, the largest price in the region gives the highest revenue.
- Each customer leaves a negative review at prices in the inclusive interval `[a[i]+1, b[i]]`.
- Use a sweep line to count active intervals. Consider the revenue only when the number of active intervals is at most `k`.

## Mistake

I processed closing events before evaluating revenue. This excluded customers with `b[i] == point` from the negative review count, even though they still buy at that price and leave a negative review.

### Counterexample

```text
1
1 0
1
2
```

Expected output is `1`. My original code returned `2`. At price `2`, the customer leaves a negative review, which exceeds the limit of zero.

## Correction

At each candidate price, use this order to include both endpoints of the negative review interval.

1. Process opening events.
2. Evaluate the answer.
3. Process closing events.

## Post-AC simplification

The accepted code computes revenue as follows.

```cpp
int good = close.size() - (o+closed);
int score = (o+good)*point;
```

Since `close.size() == n`, substitution gives `score = (o+n-o-closed)*point = (n-closed)*point`.

Since `a[i] < b[i]` for every customer, each `b[i]` goes into both `cb` and `close`. Each closing endpoint is in `points`. At evaluation time, `j` has counted every close at an earlier price. The closes at `point` are processed after evaluation. Thus `j == closed` and revenue is `(n-j)*point`.

The simplified sweep eliminates `close`, `upper_bound`, `good`, and `closed`.

```cpp
for(int point : points){
    while(i<n && ca[i]<=point){
        o++;
        i++;
    }

    if(o<=k){
        ans = max(ans,(n-j)*point);
    }

    while(j<n && cb[j]<=point){
        o--;
        j++;
    }
}
```

The sweep takes `O(n)` time because there are at most `2n` candidate prices and each pointer advances at most `n` times. Sorting still gives `O(n log n)` total time.
