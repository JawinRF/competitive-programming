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
class XorSegTree{
   public:
    int n;
    vector<int> treeX0,treeX1,lazy ;
    XorSegTree(int n): n(n), treeX0(4*n, 0), treeX1(4*n, 0), lazy(4*n , 0 ){}

    void build(vector<int> &arr,string &s, int v, int tl, int tr){
        if(tl == tr){
            if(s[tl] == '0') treeX0[v] = arr[tl];
            else treeX1[v] = arr[tl];
        }
        else{
            int tm = (tl + tr) / 2;
            build(arr, s, v*2, tl, tm);
            build(arr, s ,v*2+1, tm+1, tr);
            treeX0[v] = treeX0[v*2]^treeX0[v*2+1];
            treeX1[v] = treeX1[v*2]^treeX1[v*2+1];
        }
    }

    void RangeUpdate(int l,int r, int NodeL,int NodeR,int Node){
        if(NodeR< l || NodeL > r) return;
        if(NodeL>=l && NodeR<=r){
            int cnt = (lazy[Node]+1)%2 ;
            if(cnt==1){
                swap(treeX0[Node],treeX1[Node]);
                if(NodeL!=NodeR){
                    lazy[Node*2]++ ;
                    lazy[Node*2+1]++ ;
                }
            }
            lazy[Node] = 0 ;  
            return ; 
        }
        lazy[Node*2] += lazy[Node] ; 
        lazy[Node*2+1] += lazy[Node] ; 
        lazy[Node] = 0 ;
        int mid = (NodeL + NodeR) / 2;
        RangeUpdate(l,r,NodeL,mid,Node*2);
        RangeUpdate(l,r,mid+1,NodeR,Node*2+1);
        

        treeX0[Node] = (lazy[Node*2]%2?treeX1[Node*2]:treeX0[Node*2])^(lazy[Node*2+1]%2?treeX1[Node*2+1]:treeX0[Node*2+1]);
        treeX1[Node] = (lazy[Node*2]%2?treeX0[Node*2]:treeX1[Node*2])^(lazy[Node*2+1]%2?treeX0[Node*2+1]:treeX1[Node*2+1]);
    }

    int query(int l,int r, int NodeL,int NodeR,int Node,int g){
        if(NodeR< l || NodeL > r) return 0;

        if(NodeL>=l && NodeR<=r){
            int cnt = lazy[Node]%2 ;
            if(cnt==1){
                swap(treeX0[Node],treeX1[Node]);
                if(NodeL!=NodeR){
                    lazy[Node*2]++ ;
                    lazy[Node*2+1]++ ;
                }
            }
            lazy[Node] = 0 ;
            if(g==0) return treeX0[Node];
            else return treeX1[Node];
        }
        lazy[Node*2] += lazy[Node];
        lazy[Node*2+1] += lazy[Node];
        lazy[Node] = 0 ;
        int mid = (NodeL + NodeR) / 2;
        return query(l,r,NodeL,mid,Node*2,g)^query(l,r,mid+1,NodeR,Node*2+1,g);
    }
}; 
void solve(){
    int n ; cin >> n ; 
    vector<int> a(n) ; read(a) ;
    string s ; cin >> s ;
    XorSegTree seg(n) ; 
    seg.build(a,s,1,0,n-1) ;
    int q ; cin >> q ;
    while(q--){
        int t ; cin >> t ;
        if(t==1){
            int l,r ; cin >> l >> r ; --l,--r ;
            seg.RangeUpdate(l,r,0,n-1,1) ;
        }
        else{
            int g ; cin >> g ;
            cout<<seg.query(0,n-1,0,n-1,1,g)<<" " ;
        }
    }
    cout<<"\n" ;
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