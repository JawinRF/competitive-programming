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

vector<int> f(int n) {
    vector<int> smallest_prime_factor(n+1);
    for (int i = 2; i * i <= n; ++i) {
        if (!smallest_prime_factor[i]) {
            for (int j = i * i; j <= n; j += i)
                smallest_prime_factor[j] = i;
        }
    }
    for (int i = 2; i <= n; ++i) {
        if (smallest_prime_factor[i] == 0){
            smallest_prime_factor[i] = i;
        }
    }
    return smallest_prime_factor ; 
}
class Solution {
public:
    int findValidSplit(vector<int>& nums) {
        int n = nums.size();
        vector<int> spf = f(1e6);
        unordered_map<int, int> f , c ; 
        for(int i = 0 ; i < n ; ++i){
            int x = nums[i] ; 
            while(x > 1){
                int p = spf[x] ; 
                f[p]++ ;
                while(x % p == 0) x /= p ;
            }
        }
        int bad = 0 ;
        for(int i = 0 ; i+1 < n ; ++i){
            int x = nums[i] ; 
            while(x > 1){
                int p = spf[x] ; 
                c[p]++ ;
                if(c[p] == f[p]) bad-- ; 
                if(c[p] == 1) bad++ ;
                while(x % p == 0) x /= p ;
            }
            if(bad==0) return i ;
        }
        return -1 ;
    }
};