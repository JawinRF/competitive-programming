# CF 1349A — Proof of the GCD/LCM streaming approach

For positive integers $a$, $b$, and $x$, we want to prove

$$
\boxed{
\gcd\bigl(\operatorname{lcm}(a,x),\operatorname{lcm}(b,x)\bigr)
=\operatorname{lcm}\bigl(\gcd(a,b),x\bigr)
}.
$$

## 1. Prime exponents

Let a prime $p$ have exponents $u,v,w$ in $a,b,x$. An absent prime has exponent zero. GCD takes the minimum exponent, and LCM takes the maximum exponent, so the two sides have exponents

$$
\min\bigl(\max(u,w),\max(v,w)\bigr)
\quad\text{and}\quad
\max\bigl(\min(u,v),w\bigr).
$$

## 2. Symmetry

> **Key observation — symmetry:**  
> If an expression does not care whether two variables are swapped, then it does not care about their relative ordering. Therefore, solving for any one ordering is sufficient; swapping the variables handles the other ordering.

Swapping $u$ and $v$ leaves both expressions unchanged. If $u>v$, swap them; otherwise, change nothing. So assume $u\le v$.

## 3. Derive the common expression by cases

Start with $\min(\max(u,w),\max(v,w))$.

**Case 1: $w\le u$.** The expression becomes

$$
\min(u,v)=u.
$$

Since $\max(u,w)=u$ here, this suggests $\max(u,w)$ as a possible common expression.

**Case 2: $u\le w\le v$.** The original expression becomes

$$
\min(w,v)=w.
$$

The suggested expression still works: $\max(u,w)=w$.

**Case 3: $v\le w$.** The original expression becomes

$$
\min(w,w)=w.
$$

Independently, $u\le v\le w$, so $\max(u,w)=w$. The third case also works.

Thus, in every case,

$$
\min\bigl(\max(u,w),\max(v,w)\bigr)=\max(u,w).
$$

On the right, $u\le v$ gives $\min(u,v)=u$, so

$$
\max\bigl(\min(u,v),w\bigr)=\max(u,w).
$$

Therefore the two exponents are equal. This holds for every prime, so unique prime factorization proves the original identity.

## 4. Extend to more inputs

For $a,b,c$, reuse the identity twice:

$$
\begin{aligned}
&\gcd\bigl(\operatorname{lcm}(a,x),\operatorname{lcm}(b,x),\operatorname{lcm}(c,x)\bigr)\\
&=\gcd\Bigl(\gcd\bigl(\operatorname{lcm}(a,x),\operatorname{lcm}(b,x)\bigr),\operatorname{lcm}(c,x)\Bigr)\\
&=\gcd\Bigl(\operatorname{lcm}\bigl(\gcd(a,b),x\bigr),\operatorname{lcm}(c,x)\Bigr)\\
&=\operatorname{lcm}\Bigl(\gcd\bigl(\gcd(a,b),c\bigr),x\Bigr)\\
&=\operatorname{lcm}\bigl(\gcd(a,b,c),x\bigr).
\end{aligned}
$$

The second reuse treats $\gcd(a,b)$ as $a$ and $c$ as $b$. Repeating this argument gives

$$
\boxed{
\gcd_{1\le j\le k}\operatorname{lcm}(a_j,x)
=
\operatorname{lcm}\Bigl(\gcd_{1\le j\le k}a_j,x\Bigr)
}.
$$

## 5. Apply the identity to the new pairs

Suppose we have processed $a_1,\ldots,a_{i-1}$ and now read $x=a_i$. The new pairs contribute

$$
L_i=
\gcd\bigl(
\operatorname{lcm}(a_1,x),
\ldots,
\operatorname{lcm}(a_{i-1},x)
\bigr).
$$

By the extended identity,

$$
L_i=
\operatorname{lcm}\bigl(
\gcd(a_1,\ldots,a_{i-1}),x
\bigr).
$$

Before processing $x$, maintain these two values:

- `g` is the GCD of all previous elements.
- `ans` is the GCD of the LCMs of all pairs among those elements.

Every pair after adding $x$ is either an old pair or a new pair containing $x$. Therefore, the new answer is the GCD of the old answer and $L_i$:

```cpp
ans = gcd(ans, lcm(g, x));
g = gcd(g, x);
```

The first update uses the previous prefix GCD to include all new pairs. Only afterward does the second update extend that prefix GCD with $x$. This order ensures that `g` still describes exactly the earlier elements when it is used in the first update.

## 6. Initialize with zero

Initialize both `g` and `ans` to zero, using

$$
\gcd(0,x)=x,\qquad
\operatorname{lcm}(0,x)=0,\qquad
\gcd(0,0)=0.
$$

After the first element, `g` equals that element and `ans` is still zero. After the second element, `ans` equals the LCM of the first pair. Every later iteration preserves the two stated meanings of `g` and `ans`. At the end, `ans` is the required GCD over all pairs.

## 7. Complexity

Each iteration performs a constant number of GCD and LCM operations. For positive inputs at most $A_{\max}$, the LCM values are at most $A_{\max}^2$. Euclid's algorithm therefore gives $O(n\log A_{\max})$ total time. The algorithm stores only a fixed number of integers, so its auxiliary space is $O(1)$.

The complete implementation is in [A2.cpp](A2.cpp).
