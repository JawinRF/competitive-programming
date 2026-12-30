# LC 1937 — Maximum Number of Points with Cost

## Original discussion

> for this doesnt this make sense
>
> ```text
> c2
>
> ck-c2 + best[c2...]
> c2 - ck + best[...c2]
> ```
>
> `best[i]` refers to solution to matrix with n columns but r-1 rows
> where the last cell picked was i

Yes, your DP state and the idea of splitting the transition into two ranges are correct.

Let $c_2$ be the current column and $c_k$ be the previous column.

$$
dp[r][c_2]=\mathrm{points}[r][c_2]+\max_{c_k}(\mathrm{best}[c_k]-|c_k-c_2|)
$$

Breaking the absolute value into two cases:

**Case 1 — $c_k\geq c_2$**

$$
\mathrm{best}[c_k]-c_k+c_2
$$

**Case 2 — $c_k\leq c_2$**

$$
\mathrm{best}[c_k]+c_k-c_2
$$

Your signs are reversed if $c_2$ is your fixed current column.

Now remember **CF 1373D — Maximum Sum on Even Positions**? You independently discovered a very similar optimization there.

Separate the fixed terms from the variable terms. You're almost there.

> got AC

<details>
<summary>Accepted implementation and template</summary>

```cpp
#include <bits/stdc++.h>
#pragma GCC optimize("O3", "unroll-loops")
#define int long long
#define ll long long
#define eb emplace_back
using namespace std;
int mod = 1e9+7;
const int INF = 1e18;
#define pb push_back
#define ull unsigned long long
#define all(s) (s).begin(), (s).end()
#define pairii pair<int,int>
#define getsum(v) accumulate(v.begin(), v.end(), 0LL)
#define read(v) for (auto &ele : v) cin >> ele;
#define readOff(v, offset, endoff) for(int traveller = offset ; traveller <= endoff ; ++traveller) cin >> v[traveller];
#define show(v, begin) for(int showj = begin ; showj < (ll)v.size() ; ++showj) cout << v[showj] << ((showj == (ll)v.size() - 1) ? "\n" : " ");
#define read2d(v) for (auto &row : v) for (auto &x : row) cin >> x;
#define show2d(v) for (const auto &row : v) { for (const auto &x : row) cout << x << " "; cout << "\n"; }
#define sputdouble(val) cout << fixed << setprecision(16) << val <<" "
void yes(bool a) { cout << (a ? "yes" : "no") << "\n"; }
void YES(bool a) { cout << (a ? "YES" : "NO") << "\n"; }
void Yes(bool a) { cout << (a ? "Yes" : "No") << "\n"; }
#define put(billu) cout << billu << "\n";
#define sput(billu) cout << billu << " ";
#define rep(i, InclusiveEnd) for(int i = 0 ; i <= InclusiveEnd; ++i)
struct Edge {int u, v, w;};
int dx[] = {-1,1,0,0} , dy[] = {0,0,-1,1} ;
int ceil_div(int a, int b){ assert(b > 0); return (a + b - 1) / b; }
int floor_div(int a, int b){ assert(b > 0); return a / b; }
int MSB(int p){ assert(p > 0);return 63 - __builtin_clzll(p) ;}
pair<int,int> intersection(pair<int,int> &p1,pair<int,int> &p2){return {max(p1.first,p2.first),min(p1.second,p2.second)}; }
void unique(vector<int> &b) {sort(b.begin(), b.end());auto it = std::unique(b.begin(), b.end());b.erase(it, b.end());}
ll exp(ll x, ll n, ll m) {assert(n >= 0);x %= m;ll res = 1;while (n > 0) {if (n % 2 == 1) {res = res * x % m;}x = x * x % m;n /= 2;}return res;}
int addmod(int a, int b) {assert((a + b) < 2 * mod);a += b;if (a >= mod) a -= mod;return a;}
template <typename T, typename U>
ostream& operator<<(ostream& os, const pair<T, U>& p) {
    os << p.first << " " << p.second << "\n" ;
    return os;
}

#undef int

class Solution {
public:
    long long maxPoints(vector<vector<int>>& points) {
        int n = points.size();
        int m = points[0].size();
        vector<ll> dp(m, 0);
        for(int i = 0 ; i<m ; ++i) dp[i] = points[0][i];

        for(int i = 1 ; i<n ; ++i){
            vector<ll> left(m, 0), right(m, 0);
            left[0] = dp[0];
            right[m-1] = dp[m-1]-(m-1);
            for(int j = 1 ; j<m ; ++j){
                left[j] = max(left[j-1], dp[j]+j);
            }
            for(int j = m-2 ; j>=0 ; --j){
                right[j] = max(right[j+1], dp[j]-j);
            }
            for(int j = 0 ; j<m ; ++j){
                dp[j] = points[i][j] + max(left[j]-j, right[j]+j);
            }
        }
        return *max_element(dp.begin(), dp.end());
    }
};
```

</details>

**L5 — 1937. Maximum Number of Points with Cost (2106) — AC**

Your implementation is asymptotically optimal.

| Approach | Time | Auxiliary space |
| --- | --- | --- |
| Naive DP | $O(nm^2)$ | $O(m)$ |
| Your optimized DP | $O(nm)$ | $O(m)$ |

### The important observation

You independently recognized that an absolute-value transition could be split into two ranges.

$$
\max_k(dp[k]-|k-j|)
$$

Becomes:

$$
\max\begin{cases}
\displaystyle\max_{k\leq j}(dp[k]+k)-j \\
\displaystyle\max_{k\geq j}(dp[k]-k)+j
\end{cases}
$$

You then precomputed both maxima and reduced each transition from $O(m)$ to $O(1)$.

## Final reasoning

Before processing row $i$, $dp[j]$ is the maximum score after processing the previous rows and selecting column $j$ in the last row. The first row initializes $dp$ with its point values.

The direct transition for column $j$ checks every previous column $k$.

$$
\mathrm{new\_dp}[j]=\mathrm{points}[i][j]+\max_k(dp[k]-|k-j|).
$$

When $k\leq j$, the expression inside the maximum is $dp[k]+k-j$. When $k\geq j$, it is $dp[k]-k+j$. Precompute the two extrema over the previous row.

$$
\begin{aligned}
\mathrm{left}[j] &= \max_{k\leq j}(dp[k]+k), \\
\mathrm{right}[j] &= \max_{k\geq j}(dp[k]-k).
\end{aligned}
$$

Compute both arrays before overwriting $dp$. Then update each column with

$$
dp[j]=\mathrm{points}[i][j]+\max(\mathrm{left}[j]-j,\mathrm{right}[j]+j).
$$

The answer is the maximum entry after the last row.

[CF 1373D — Maximum Sum on Even Positions](../../../cf/edu/90/D.cpp) uses the same idea of separating the fixed endpoint contribution from the choice that can be maintained as a running maximum.
