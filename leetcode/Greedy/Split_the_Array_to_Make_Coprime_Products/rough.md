# LC 2584 — Split the Array to Make Coprime Products

## Original reasoning

The naive solution computes prefix and suffix products and checks their GCD. However, these products overflow.

Instead, represent numbers using their distinct prime factors. The products are coprime exactly when no prime occurs on both sides.

The product of the first seven primes is $510510$. Multiplying by the eighth prime exceeds $10^6$. Therefore every input element contains at most seven distinct prime factors.

Precompute prime divisors using a sieve. When factoring an element, divide out all copies of each prime before counting the next distinct factor.

- `f[p]` is the number of elements containing prime `p`.
- `c[p]` is the number of processed elements containing prime `p`.

A prime is bad when $0 < c[p] < f[p]$. Maintain a global counter of bad primes while sweeping from left to right.

- When `c[p]` becomes `1`, increment `bad`.
- When `c[p]` becomes `f[p]`, decrement `bad`.

For primes appearing in exactly one element, both conditions cancel each other. The earliest split where `bad == 0` is the answer. Check only positions with a nonempty suffix.

With $M=10^6$, the expected time is $O(M\log\log M+n\log M)$ and the auxiliary space is $O(M)$.

## Post-AC observation

Both problems prohibit splitting occurrences of a common entity across partition boundaries. Here, the entities are prime factors instead of array values. An alternative solution could construct and merge first-to-last occurrence intervals of prime factors. [LC 2963 — Count the Number of Good Partitions](../Count_the_Number_of_Good_Partitions/rough.md)

Prime factors can also represent the properties needed for GCD and LCM. The split only needs to know whether a prime is present. Orac and LCM uses the exponent of each prime. [CF 1349A — Orac and LCM](../../../cf/div1/641/rough.md)
