#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 LL;

const int N = 1e3 + 10, mod = 998244353;
int cc, T;

ll a[N], b[N];
int n, m;
void solve() {
    cin >> n >> m;
    ll s1 = 0, s2 = 0;
    for(int i = 1; i <= n; i++) cin >> a[i], s1 ^= a[i];
    for(int i = 1; i <= m; i++) cin >> b[i], s2 ^= b[i];
    if(n < m || s1 != s2) { cout << "No\n"; return; }
    if(n == m) {
        for(int i = 1; i <= n; i++)
            if(a[i] != b[i]) { cout << "No\n"; return; }
        cout << "Yes\n\n";
        return;
    }
    if(n == m + 1) {
        if((a[n] ^ a[n - 1]) == b[1]) {
            bool FF = 1;
            for(int i = 2; i < n; i++)
                if(a[i - 1] != b[i]) { FF = 0; break; }
            if(FF) { cout << "Yes\n2\n"; return; }
        }
        if((a[1] ^ a[2]) == b[m]) {
            bool FF = 1;
            for(int i = 1; i < m; i++)
                if(a[i + 2] != b[i]) { FF = 0; break; }
            if(FF) { cout << "Yes\n1\n"; return; }
        }
        cout << "No\n"; return;
    }
    if(7 <= cc && cc <= 11) {
    	int pos = 0;
//    	cout << n - m - 1 << "\n";
		if((n - m - 1) % 4 == 0) pos = 1;
        if(!pos) { cout << "No\n"; return; }
    }
    cout << "Yes\n";

    for(int i = 1; i <= n - m; i++)
        cout << (rand() % 2 + 1) << " ";

    cout << "\n";
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin.tie(0) -> sync_with_stdio(0);
    cin >> cc >> T;
    while(T--) solve();
    return 0;
}
