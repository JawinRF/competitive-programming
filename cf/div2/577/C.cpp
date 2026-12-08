#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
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
Median can also be said as 

[0...m-1] | [m....n-1] 
instead of 

[0...m] | m | [m+1....n-1]
*/
void solve(){
    int n , k ; cin >> n >> k ;
    vector<int> a(n) ; read(a) ;
    if(n==1){
        put(a[0]+k) ;
        return ;
    }
    sort(all(a)) ;
    int m = a[n/2] ; 
    int l = m+1 , r = 2'000'000'000 ;

    while(l<=r){
        int mid = (l+r)/2 ;

        int splitR = n ;  // inclusive R = [splitR,...,n-1] 
        for(int i = 0; i<n; ++i){
            if(a[i]>=mid){
                splitR = i ;
                break ; 
            }
        }

        int lcnt = splitR , rcnt = n-splitR ;
        int c = 0 ;
        if (rcnt==(n+1)/2){
            c = a[splitR] - mid ;
        }
        else if(rcnt>(n+1)/2){
            c = a[splitR] - mid ; 
            int diff = max(0LL, rcnt - (n+1)/2) ; 
            for(int i = splitR+1 ; (i-splitR)<=diff ; ++i){
                c += a[i] - (mid-1) ; 
            }
        }
        else{
            // rcnt < (n+1)/2
            c = mid - a[splitR-1] ;
            int diff = (n+1)/2 - rcnt ; 
            for(int i = splitR-2 ; (splitR-i)<=diff ; --i){
                c += mid - a[i] ; 
            }
        }

        if(c<=k){
            m = mid ; 
            l = mid+1 ;
        }
        else{
            r = mid-1 ;
        }
    }
    put(m) ;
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
    // cin >> tc ;

    while(tc--){
        solve();
    }
    auto end = high_resolution_clock::now();
    duration<double> diff = end - start;
    cerr << fixed << setprecision(9) << diff.count() << "\n";
    return 0;
}