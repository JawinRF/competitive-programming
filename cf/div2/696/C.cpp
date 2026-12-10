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
F(sum,unvisited): be true if we can pick two numbers from unvisited such that their sum is equal to sum and recurse
pick the largest number X from the array which is in unvisited
and pick another number Y from the array which is in unvisited such that X+Y = sum

*/
vector<pair<int,int>> ans ;
bool f(int sum , multiset<int> &ms,vector<pair<int,int>> &stk){
    if(ms.empty()){
        ans = stk ;
        return true ;
    }

    bool ok = false ;

    auto mx = prev(ms.end()) ;
    int X = *mx ;
    ms.erase(mx) ; 

    int Y = sum - X ; 
    auto it2 = ms.find(Y) ;
    stk.push_back({X,Y}); 
    if(it2!= ms.end()){
        ms.erase(it2) ;
        ok |= f(X,ms,stk) ;
        ms.insert(Y) ;
    }
    stk.pop_back() ;
    ms.insert(X);

    return ok ;
}
void solve(){
    int n  ; cin >> n ;
    n *= 2 ; 
    vector<int> a(n) ; read(a) ;
    multiset<int> ms ;
    for(int i = 0 ; i < n ; ++i) ms.insert(a[i]) ;

    vector<pair<int,int>> stk ; 
    for(int i = 0 ; i<n ; ++i){
        int sum = a[i] + *prev(ms.end()) ;
        if(f(sum,ms,stk)){
            YES(1) ;
            put(sum) ;
            for(auto &[x,y] : ans) cout << x << " " << y << "\n" ;
            return ; 
        }
    }
    YES(0) ;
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