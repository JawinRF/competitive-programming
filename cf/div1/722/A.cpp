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

/*
for a node i 



Sum |a[i] - a[i'] | 

but this way a edge is double counted
So divide the answer by 2 at the end


a[i]*k - sum a[i'] for a[i']<a[i] + sum (a[i'] ) for a[i']>=a[i] - a[i]*(edge degree - k ) 


2*a[i]*k - a[i]*(edge degree) - sumLess + sumMoreEqual



for a node i 
with a value x 

and neighbours k with value b[i] fixed 

the addition to beauty = | x - b1| + |x-b2| + |x-b3| + ... + |x-bk|
the graph of this variable x 
forms a convex . The maximum of a convex occurs at its endpoints [l,r] 
which means that the optimal construction will have each vertex i with value l[i] or r[i] and not anything in between


if parent is fixed its much easier : 

fix the value of root 

pass the root value as a param to a recursive function

F(u,p)

choose L[u ]

choose r[u] 


for each choice the u to parent contruvurz |x-p|

*/
void solve(){
    int n ;  cin >> n  ;
    vector<int> l(n) , r(n) ; 
    for(int i = 0 ; i < n ; ++i){
        cin >> l[i] >> r[i] ; 
    }
    vector<vector<int>> adj(n) ; 
    for(int i = 0 ; i+1 < n ; ++i){
        int u , v ; cin >> u >> v ;
        --u ; --v ;
        adj[u].pb(v) ; 
        adj[v].pb(u) ;
    }
    

    // TODO: Revisit. Store the two DP states per node in an array for O(n) time.
    // F(u,p)
    map<pair<int,int>,int> memo ;
    auto dfs = [&](auto &&self,int i , int par , int p)->int{
        if(memo.count({i,p})) return memo[{i,p}] ;
        int dp = 0 ; 
        for(int C:{l[i],r[i]}){
            int value = i==0?0:abs(C-p) ; 
            for(int v: adj[i]){
                if(v==par) continue ;
                value += self(self,v,i,C) ; 
            }
            dp = max(dp,value) ;
        }

        return memo[make_pair(i,p)] = dp  ; 
    };
    dfs(dfs,0,-1,0) ;
    put(memo[make_pair(0,0)]) ;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    using namespace chrono;
    auto start = high_resolution_clock::now();
    cerr<<"compiled"<<"\n";

    int tc =  1 ;
    cin >> tc ;

    while(tc--){
        solve();
    }
    auto end = high_resolution_clock::now();
    duration<double> diff = end - start;
    cerr << fixed << setprecision(9) << diff.count() << "\n";
    return 0;
}