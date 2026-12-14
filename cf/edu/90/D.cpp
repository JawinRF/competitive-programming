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
if subarray length is even . reversing would swap positions of even idx and odd idx elements
else it doesn't

so doing odd length subarrays is off no use


If we consider even length subarray flip
=> l and r have different parity

p[l-1] + s[r+1] + ( odd positional sum [ l...r ] )


for idx = i and i is odd then

where l is even
p[l-1] + (odd[r] - odd[l-1] ) +s[r+1] 


if i is even
l is odd
p[l-1] + (odd[r] - odd[l-1] ) + s[r+1] 



for a given i:

odd[i]+s[i+1] + (p[l-1]-odd[l-1]) 

maintain two variables l odd and l even
for lodd make it -INF , leven = 0 
*/
void solve(){
    int n ; cin >> n ; 
    vector<int> a(n) ; read(a) ;
    vector<int> p(n) , s(n) ; 
    p[0] = a[0] ; 
    for(int i = 1 ; i < n ; ++i){
        p[i] = p[i-1] + (i%2 == 0 ? a[i] : 0); 
    }
    s[n-1] = ((n-1)%2 == 0 ? a[n-1] : 0) ;
    for(int i = n-2 ; i >= 0 ; --i){
        s[i] = s[i+1] + (i%2 == 0 ? a[i] : 0) ; 
    }
    vector<int> odd(n)  ; 
    odd[0] = 0 ; 
    for(int i = 1 ; i < n ; ++i){
        odd[i] = odd[i-1] + (i%2 == 1 ? a[i] : 0) ; 
    }
    int lodd = -INF , leven = 0 ;

    int ans = 0; 
    for(int i = 0 ; i < n ; ++i){
        if(i%2 == 0){
            ans += a[i] ; 
        }
    }

    for(int i = 1; i < n ; ++i){
        int fixed = odd[i] + (i+1 < n ? s[i+1] : 0) ;
        if(i%2 == 0){
            ans = max(ans , fixed + lodd) ;
            leven = max(leven , p[i-1]-odd[i-1]); 
        }
        else{
            ans = max(ans , fixed + leven) ; 
            lodd = max(lodd , p[i-1]-odd[i-1]) ;
        }
    }

    put(ans) ; 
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