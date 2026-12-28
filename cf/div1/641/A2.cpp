#include <iostream>
#include <numeric>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n ; cin >> n ;
    long long g = 0 , ans = 0 ;
    for(int i = 0 ; i<n ; ++i){
        long long x ; cin >> x ;
        ans = gcd(ans,lcm(g,x)) ;
        g = gcd(g,x) ;
    }
    cout << ans << "\n" ;
}
