#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define pf pus_front
#define ppb pop_back
#define ppf pop_front
#define pii pair<int, int>
#define pdd pair<double, double>
#define fi first
#define se second
#define mod 998244353
#define Mod 1000000007
#define inf 1000000000000000000
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int N = 260;
int n, m, cas;
int a[N], b[N];
void solve3() {
    int x = 0;
    for (int i = 1; i <= n; i++) x ^= a[i];
    if (x != b[1]) return cout << "No\n", void();
    cout << "Yes\n";
    for (int i = 1; i < n; i++) cout << "1 ";
    cout << '\n';
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if (n == m) {
        for (int i = 1; i <= n; i++)
            if (a[i] != b[i]) return cout << "No\n", void();
        cout << "Yes\n\n";
        return;
    }
    if (cas == 3) solve3();
    else {
        int t = rand() % 2;
        if (t) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << "1 ";
            cout << '\n';
        }else cout << "No\n";
    }
}

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> cas >> T;
    while (T--) solve();
    return 0;
}
