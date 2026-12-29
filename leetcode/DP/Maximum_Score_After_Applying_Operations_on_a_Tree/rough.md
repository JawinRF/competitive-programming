# LC 2925 — Maximum Score After Applying Operations on a Tree

## Final reasoning

Define $f(u)$ as the minimum sum retained within the subtree of $u$ such that every path from $u$ to a leaf has a nonzero sum.

1. **Retain $u$.** Every path in the subtree passes through $u$, so retaining its positive value satisfies all of them. The cost is $\mathrm{values}[u]$.
2. **Remove $u$.** Each child subtree must satisfy the same guarantee on its own. The child subtrees are disjoint, so their costs add.

For an internal node,

$$
f(u) = \min\left(\mathrm{values}[u], \sum_{v\text{ child of }u} f(v)\right).
$$

A leaf must retain its own value because the path consists of that leaf alone. Thus $f(\mathrm{leaf})=\mathrm{values}[\mathrm{leaf}]$.

The maximum score is the sum of all values minus $f(\mathrm{root})$. The DFS computes each node's state once. It takes $O(n)$ time and $O(n)$ space.

## Unsuccessful priority-queue approaches

The code below comes from the editor's saved history. The original counterexample inputs were unavailable. These examples trace the recovered drafts by hand.

### Max-heap and subtree marking (draft 5)

With `edges = [[0,1]]` and `values = [5,1]`, the max-heap processes the root first. It retains `5` and marks the leaf before the leaf has a chance to contribute. The resulting score is `1`. Retaining the leaf gives the optimal score of `5`.

### Min-heap and the parent check (drafts 6 and 7)

With `edges = [[0,1],[1,2]]` and `values = [5,2,1]`, draft 6 initially retains the leaf. It later treats the unmarked parent of node `1` as a reason to replace that retained `1` with `2`. This gives a score of `6`. Keeping the leaf gives `7`.

Draft 7 excludes the parent from the check. On `edges = [[0,1]]` with `values = [5,1]`, it then marks the leaf without retaining it and does the same to the root. It reports `6` even though the path needs one positive value. The optimum is `5`.

### Explicit leaf handling (draft 10)

With `edges = [[0,1],[1,2],[0,3]]` and `values = [5,4,3,3]`, both leaves are retained for a total cost of `6`. Node `1` is marked after the comparison with its leaf, but its cached value stays zero. The root therefore sees a cost of `3` and misses that retaining the root for `5` would replace both leaves. The draft gives `9` instead of the optimal `10`.

### Checking each child's aggregate (draft 18)

With `edges = [[0,1],[1,2],[1,3]]` and `values = [4,5,1,6]`, the min-heap retains node `2` before it reaches the root. Recursing into node `1` reports a positive aggregate of `1` and marks the other leaf. The path `0 → 1 → 3` is still uncovered. The draft reports `15`. The best valid score is `12`, obtained by retaining the root for `4`.

### Recovered code

The drafts are in save order. Each block preserves the solution class, including unfinished edits.

<details>
<summary>Draft 1</summary>

```cpp
class Solution {
public:
    int func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<int>& mark, vector<int>& c) {
        if(mark[node])return c[node] ;
        int sum = 0 ;
        for(auto &child : adj[node]){
            int res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<int> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }

        int up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            bool must = false ; 
            for(auto &child : adj[node]){
                if(!mark[child]){
                    must = true ; 
                    break ;
                }
            }
            int res = func(node, adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return up ;
    }
};
```

</details>

<details>
<summary>Draft 2</summary>

```cpp
class Solution {
public:
    int func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<int>& mark, vector<int>& c) {
        if(mark[node])return c[node] ;
        int sum = 0 ;
        for(auto &child : adj[node]){
            int res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<int> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }

        int up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            bool must = false ; 
            for(auto &child : adj[node]){
                if(!mark[child]){
                    must = true ; 
                    break ;
                }
            }
            int res = func(node, adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return up ;
    }
};
```

</details>

<details>
<summary>Draft 3</summary>

```cpp
class Solution {
public:
    int func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<int>& mark, vector<int>& c) {
        if(mark[node])return c[node] ;
        int sum = 0 ;
        for(auto &child : adj[node]){
            int res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<int> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        int up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            bool must = false ; 
            for(auto &child : adj[node]){
                if(!mark[child]){
                    must = true ; 
                    break ;
                }
            }
            int res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return up ;
    }
};
```

</details>

<details>
<summary>Draft 4</summary>

```cpp
class Solution {
public:
    int func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<int>& mark, vector<int>& c) {
        if(mark[node])return c[node] ;
        int sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            int res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<int> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        int up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            bool must = false ; 
            for(auto &child : adj[node]){
                if(!mark[child]){
                    must = true ; 
                    break ;
                }
            }
            int res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return up ;
    }
};
```

</details>

<details>
<summary>Draft 5</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            bool must = false ; 
            for(auto &child : adj[node]){
                if(!mark[child]){
                    must = true ; 
                    break ;
                }
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 6</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            bool must = false ; 
            for(auto &child : adj[node]){
                if(!mark[child]){
                    must = true ; 
                    break ;
                }
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 7</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            bool must = false ; 
            for(auto &child : adj[node]){
                if(p[node]!=child && !mark[child]){
                    must = true ; 
                    break ;
                }
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 8</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1){
                
            bool must = false ; 
            for(auto &child : adj[node]){
                if(p[node]!=child && !mark[child]){
                    must = true ; 
                    break ;
                }
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 9</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            bool must = false ; 
            for(auto &child : adj[node]){
                if(p[node]!=child && !mark[child]){
                    must = true ; 
                    break ;
                }
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 10</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            bool must = false ; 
            for(auto &child : adj[node]){
                if(p[node]!=child && !mark[child]){
                    must = true ; 
                    break ;
                }
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 11</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 12</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            bool must = false ; 
            for(auto &child : adj[node]){
                if(p[node]!=child && !mark[child]){
                    must = true ; 
                    break ;
                }
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 13</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            bool must = false ; 
            for(auto &child : adj[node]){
                if(p[node]!=child && !mark[child]){
                    must = true ; 
                    break ;
                }
            }
            for(auto &child:adj[node]){
                
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 14</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            bool must = false ; 
            for(auto &child : adj[node]){
                if(p[node]!=child && !mark[child]){
                    must = true ; 
                    break ;
                }
            }
            for(auto &child:adj[node]){
                int m = func()
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 15</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            bool must = false ; 
            for(auto &child : adj[node]){
                if(p[node]!=child && !mark[child]){
                    must = true ; 
                    break ;
                }
            }
            for(auto &child:adj[node]){
                if(child==p[node])continue ;
                int m = func(child,node,adj,values,mark,c)
                
            }
            ll res = func(node,p[node] ,adj, values, mark, c) ;
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 16</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            bool must = false ; 
            for(auto &child:adj[node]){
                if(child==p[node])continue ;
                ll m = func(child,node,adj,values,mark,c) ;
                if(m==0){
                    must = true ; 
                }
            }
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 17</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            bool must = false ; 
            int res = 0 ;
            for(auto &child:adj[node]){
                if(child==p[node])continue ;
                ll m = func(child,node,adj,values,mark,c) ;
                if(m==0){
                    must = true ; 
                }
                res += m ;
            }
            if(must || val<=res){
                c[node] = val; 
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>

<details>
<summary>Draft 18</summary>

```cpp
class Solution {
public:
    ll func(int node, int par ,vector<vector<int>>& adj, vector<int>& values, vector<ll>& mark, vector<ll>& c) {
        if(mark[node])return c[node] ;
        ll sum = 0 ;
        for(auto &child : adj[node]){
            if(child==par)continue ;
            ll res = func(child, node ,adj, values, mark, c) ;
            sum += res ;
        }
        mark[node] = 1 ;
        return sum ; 
    }
    void dfs(int node,int par, vector<vector<int>>& adj,vector<int>& p){
        for(auto &child : adj[node]){
            if(child==par)continue ;
            p[child] = node ;
            dfs(child,node,adj,p) ;
        }
    }
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n) ; 
        for(auto &edge : edges){
            adj[edge[0]].push_back(edge[1]) ; 
            adj[edge[1]].push_back(edge[0]) ;
        }
        vector<ll> mark(n,0) , c(n,0) ; 
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq ;
        for(int i = 0 ; i < n ; ++i){
            pq.push({values[i],i}) ; 
        }
        vector<int> p(n,-1) ;
        dfs(0,-1,adj,p) ;
        ll up = 0 ;
        while(!pq.empty()){
            auto [val,node] = pq.top() ; pq.pop() ;
            if(val==0 || mark[node])continue ;
            if(adj[node].size()==1 && node!=0){
                c[node] = val ;
                mark[node] = 1 ;
                up += val ;
                continue ;
            }
            bool must = false ; 
            int res = 0 ;
            for(auto &child:adj[node]){
                if(child==p[node])continue ;
                ll m = func(child,node,adj,values,mark,c) ;
                if(m==0){
                    must = true ; 
                }
                res += m ;
            }
            if(must || val<=res){
                c[node] = val; 
                mark[node] = 1 ;
                up += val - res ;
            }
        }
        return accumulate(values.begin(),values.end(),0LL)-up ;
    }
};
```

</details>
