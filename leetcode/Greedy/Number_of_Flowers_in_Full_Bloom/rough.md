# LC 2251 — Number of Flowers in Full Bloom

## Offline sweep line

- Convert each inclusive flower interval `[l,r]` to the half-open interval `[l,r+1)`.
- Generate an opening event at `l` and a closing event at `r+1`.
- Sort people by arrival time and keep their original indices.
- Before answering a query, process every event with a timestamp less than or equal to the arrival time.
- Update the active flower count as each event is processed. Store each answer at the original query index.

## Post-AC observation

Sort the starting and ending times in two separate arrays.

```text
active(t) = count(start <= t) - count(end < t)
```

Use `upper_bound` for starts and `lower_bound` for ends. This supports online queries after sorting the endpoints.

## Related problem

In [CF 2051E — Best Price](../../../cf/div3/995/rough.md), inclusive event ordering required debugging assistance. In LC 2251, the half-open conversion handled the same boundary condition during the independent solve.
