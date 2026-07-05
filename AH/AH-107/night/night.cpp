#include <bits/stdc++.h>
using namespace std;
#define int long long
int c, tt;
int n, m;
const int N = 2e5 + 10;
int a[N], b[N];
signed main(void) {
    freopen("night4.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> c >> tt;
    while (tt --) {
        cin >> n >> m;
        for (int i = 1; i <= n; i ++) cin >> a[i];
        for (int i = 1; i <= m; i ++) cin >> b[i];
        if(c == 3 || m == 1) {
            int ans = 0;
            for (int i = 1; i <= n; i ++) ans ^= a[i];
            if(ans != b[1]) cout <<"No\n";
            else {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; i ++) cout << 2 << ' ';
                cout << endl;
            }
        }
        else if(c >= 7 && c <= 11 || c == 0) {
            int np = m;
            int las = n;
            int now = 0;
            for (int i = n; i > 3; i --) {
                now ^= a[i];
                if(now == b[np] && ((las - i + 1) % 4 == 1)) {
                    now = 0;
                    np --;
                    las = i - 1;
                }
            }
            if(np == 3) cout << "Yes\n\n";
            else cout << "No\n";
        }
    }
    return 0;
}
