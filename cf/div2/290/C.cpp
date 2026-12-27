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

*/
bool func(int pos, int l , int r,vector<vector<char>> &v,vector<vector<int>> &mpp){
    if(l>=r) return true ;

    while(l<=r && (int)v[l].size()==pos) l++ ;

    for(int i = l ; i<=r ;){
        int nxt = i+1 ;
        while(nxt<=r){
            if((int)v[nxt].size()==pos) return false ;
            if(v[nxt][pos]!=v[i][pos]) break ;
            nxt++ ;
        }
        if(nxt<=r){
            mpp[v[i][pos]-'a'].push_back(v[nxt][pos]-'a') ;
        }
        
        if(!func(pos+1,i,nxt-1,v,mpp)) return false;
        i = nxt ;
    }
    return true ;
}

void solve(){
    int n ; cin >> n ; 
    vector<vector<char>> v(100) ; 
    vector<vector<int>> mpp(26) ;
    for(int i = 0 ; i<n ; ++i){
        string s ; cin >> s ;
        for(int j = 0 ; j<(int)s.size() ; ++j){
            v[i].push_back(s[j]) ; 
        }
    }
    if(!func(0,0,n-1,v,mpp)){
        put("Impossible") ;
        return ;
    }
    vector<int> indeg(26,0) ;
    for(int i = 0 ; i<26 ; ++i){
        for(int j = 0 ; j<(int)mpp[i].size() ; ++j){
            indeg[mpp[i][j]]++ ;
        }
    }
    queue<int> q  ; 
    for(int i = 0 ; i<26 ; ++i){
        if(indeg[i]==0){
            q.push(i) ; 
        }
    }
    vector<char> ans ; 
    vector<bool> vis(26,false) ;
    while(!q.empty()){
        int u = q.front() ; q.pop() ; 
        ans.push_back((char)(u+'a')) ;
        vis[u] = true ;
        for(int i = 0 ; i<(int)mpp[u].size() ; ++i){
            int v = mpp[u][i] ; 
            indeg[v]-- ; 
            if(indeg[v]==0){
                q.push(v) ; 
            }
        }
    }
    for(int i = 0 ; i<26 ; ++i){
        if(!vis[i]){
            put("Impossible") ;
            return ;
        }
    }
    for(int i = 0 ; i<(int)ans.size() ; ++i){
        cout << ans[i] ;
    }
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
