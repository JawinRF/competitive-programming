# CF 1349A — Orac and LCM

## My original rough work

```text
gcd over all pairs i,j such that i<j lcm(a[i],a[j])




if prime p occurs k1 times in a[i] and k2 times in a[j]
then in lcm of a[i] and a[j] it occurs max(k1,k2) times

example lcm(2,4) = 4


but in case of gcd we have gcd(2,4) = 2
which is min(k1,k2) 


if G is the final gcd and we consider a prime p 
then p must occur max( min(k_i,k_j) over all pairs i<j ) 

consider a two elements with the highest frequency of p 
then p must occur the second largest time
 the number of prime factors is atmost logn 

so we can get all primes in n*log(A_max ) 


to get freq we can just divide and do 

for a number its log A[i] base p 

n * log A[i] 


we can do in flight 
```

## First approach and MLE

I factorized each number using a prime-factor sieve and stored the positive exponents in a vector for each prime. I resized every vector to length `n` to store zeros for elements where that prime was absent. With `P` distinct primes, the resized vectors use `O(nP)` memory. This caused one reported MLE.

## Correction and tuple-based solution

For a prime `p`, let `k_i` be its exponent in `a[i]`, including zero when `p` is absent. Each pair's LCM takes the maximum exponent. The outer GCD takes the minimum of those maxima.

```text
exponent of p = min over i < j of max(k_i, k_j)
```

The maximum of any two exponents is at least the second smallest exponent. Taking the two smallest exponents attains that bound, including when they are equal.

I independently replaced the vectors with three values per prime. The tuple stores the number of elements containing the prime, the smallest positive exponent, and the second smallest positive exponent.

| Count | Missing zeros | Required exponent |
| --- | --- | --- |
| `cnt < n-1` | At least two | Zero |
| `cnt == n-1` | One | Smallest positive exponent |
| `cnt == n` | Zero | Second smallest positive exponent |

## Implementation observations

- The sieve stores a valid prime divisor for each value greater than 1. A later prime can overwrite an earlier entry, so the stored divisor can be larger than the smallest prime factor. Repeated division still gives the correct factorization.
- Exact reconstruction can multiply by `p` once per unit of the selected exponent. This uses integer arithmetic throughout and avoids rounding from `powl`.

## Study needed — distributive property of GCD and LCM

Prove this identity and use it to derive the streaming solution from a blank file.

$$
\gcd(\operatorname{lcm}(a,x),\operatorname{lcm}(b,x))
=\operatorname{lcm}(\gcd(a,b),x)
$$

For each prime, let `u`, `v`, and `w` be its exponents in `a`, `b`, and `x`. The identity reduces to

$$
\min(\max(u,w),\max(v,w)) = \max(\min(u,v),w).
$$

If `u <= v`, then `max(u,w) <= max(v,w)`. Both sides equal `max(u,w)`. The case `v <= u` follows by exchanging the two inputs.

When a new element `x` arrives, the new pairs consist of `x` with every earlier element. Applying the identity repeatedly gives

$$
\gcd\bigl(\operatorname{lcm}(a_1,x),\ldots,\operatorname{lcm}(a_{i-1},x)\bigr)
=\operatorname{lcm}\bigl(\gcd(a_1,\ldots,a_{i-1}),x\bigr).
$$

Keep `g` as the GCD of the previous elements and `ans` as the GCD of their pairwise LCMs. Start both at zero. For each `x`, set `ans = gcd(ans,lcm(g,x))` and then set `g = gcd(g,x)`. The first element contributes no pairs because `lcm(0,x) = 0`.

The [streaming solution](A2.cpp) takes `O(n log A_max)` time and `O(1)` auxiliary space.

The [full proof](proof.md) derives the distributive identity from prime exponents and proves the streaming updates, including initialization.
