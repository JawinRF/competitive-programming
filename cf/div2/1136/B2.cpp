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
consider +--
b > 0:
    we get (a,b) -> (a+2,b-1)

    and a+2+b-1 = a+b+1 = n+1
    so each +-- operation increases the no of stones by 1
b == 0:
    we get (a,0) -> (a-1,0)
    net decrease by 1

so a +-- operation is always valid.
for n <= 100 and len(s) < 1000, we can always have a string with 'n' such "+--" segments.
with such a string, the no of stones follows a unimodal function.

if we get the highest value, its achieved with the b'th such segment.
so having a string with n such segments ensures that the pt returned by grader is related to count of b.
if grader returns t, we know b = ceil(t,3).
given n, a = n-b
we report a+2*b.

Now:

for -+ at (3,1), Yukari can either do (2,1) or (4,0). then '+' we get (2,2) or (3,1), both giving 4.
so for given such string we may arrive at same values differently.
so can the above idea be the best one?

Every time she preserves an extra 2 instead of consuming it, she must sacrifice a stone.
That extra 2 can subsequently generate another stone, but this merely compensates for the earlier sacrifice.
Therefore deviating from your greedy strategy cannot produce a better result.
Hence the proof.
*/
void solve(){
    int n ; cin >> n ;
    string s ; 
    for(int i = 0 ; i < n ; ++i) s += "+--" ;
    cout<< s << endl ;
    int t ; cin >> t ;
    int b = ceil_div(t,3) ;
    int a = n - b ;
    cout<< a + 2*b << endl ;
}

signed main() {
    // ios_base::sync_with_stdio(false);
    // cin.tie(0);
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