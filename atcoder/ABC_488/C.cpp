#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int k = 0;
    for (char c : s) {
        k += (c == '1');
    }
    int inside = 0;
    int ans = INT_MAX;
    for (int i = 0; i < n; i++) {
        inside += (s[i] == '1');
        if (i >= k) {
            inside -= (s[i-k] == '1');
        }
        if (i >= k - 1) {
            ans = min(ans, k - inside);
        }
    }
    cout << ans << "\n";
}
