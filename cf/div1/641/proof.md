# CF 1349A — Proof of the GCD/LCM streaming approach

**Study needed.** Prove the distributive identity using prime exponents, then derive the two updates in the streaming solution.

For positive integers $a$, $b$, and $x$, the identity is

$$
\boxed{
\gcd\bigl(\operatorname{lcm}(a,x),\operatorname{lcm}(b,x)\bigr)
=\operatorname{lcm}\bigl(\gcd(a,b),x\bigr)
}
$$

Choose any prime $p$. Let its exponents in $a$, $b$, and $x$ be $u$, $v$, and $w$. An absent prime has exponent zero.

A common divisor can contain at most the smaller exponent from its two inputs. Therefore, the GCD takes the minimum exponent. A common multiple must contain at least the larger exponent. Therefore, the LCM takes the maximum exponent.

The exponent of $p$ on the left side of the identity is

$$
\min\bigl(\max(u,w),\max(v,w)\bigr).
$$

The exponent on the right side is

$$
\max\bigl(\min(u,v),w\bigr).
$$

We can assume $u \leq v$, because exchanging $u$ and $v$ leaves both expressions the same. Taking the maximum with the same $w$ preserves this order.

$$
\max(u,w) \leq \max(v,w).
$$

Thus the left side reduces to $\max(u,w)$. On the right side, $\min(u,v)=u$, so it also reduces to $\max(u,w)$.

Both sides have the same exponent for every prime. Unique prime factorization then gives equality of the two integers.

To apply the identity to Orac and LCM, suppose we have processed $a_1,\ldots,a_{i-1}$ and now read $x=a_i$. The new pairs contribute

$$
L_i=
\gcd\bigl(
\operatorname{lcm}(a_1,x),
\ldots,
\operatorname{lcm}(a_{i-1},x)
\bigr).
$$

Combine the first two terms with the identity. Combine that result with the third term, and continue. The common $x$ can stay outside the GCD throughout this process.

$$
L_i=
\operatorname{lcm}\bigl(
\gcd(a_1,\ldots,a_{i-1}),x
\bigr).
$$

Before processing $x$, maintain these two values.

- `g` is the GCD of all previous elements.
- `ans` is the GCD of the LCMs of all pairs among those elements.

Every pair after adding $x$ is either an old pair or a new pair containing $x$. The GCD of all pair contributions is therefore the GCD of the old answer and $L_i$.

```cpp
ans = gcd(ans,lcm(g,x)) ;
g = gcd(g,x) ;
```

The first update uses the previous prefix GCD to include all new pairs. The second update extends that prefix GCD to include $x$. This order makes `g` describe exactly the earlier elements when it is used in the first update.

Initialize both values to zero. The implementation uses

$$
\gcd(0,x)=x,\qquad
\operatorname{lcm}(0,x)=0,\qquad
\gcd(0,0)=0.
$$

After the first element, `g` equals that element and `ans` is still zero. After the second element, `ans` equals the LCM of the first pair. Every later iteration preserves the two stated meanings of `g` and `ans`. At the end, `ans` is the required GCD over all pairs.

Each iteration performs a constant number of GCD and LCM operations. For positive inputs at most $A_{\max}$, the LCM values are at most $A_{\max}^2$. Euclid's algorithm therefore gives $O(n\log A_{\max})$ total time. The algorithm stores only a fixed number of integers, so its auxiliary space is $O(1)$.

The complete implementation is in [A2.cpp](A2.cpp).
