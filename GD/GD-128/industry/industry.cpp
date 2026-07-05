#include <bits/stdc++.h>
#define IOS ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
using namespace std;
const int N = 1e5 + 10;
int n, m, dg[N], rt;
bool pd(int s, int t, int r) {
    if (s == rt and t == rt)
        return r >= 1;
    if (s == rt and t != rt)
        return r >= 2;
    if (s != rt and s == t)
        return r >= 1;
    if (s != rt and t == rt)
        return r >= 2;
    return r >= 3;
}
int work(int s, int oy, int st, int tt, int r) {
    if (!oy or st == tt)
        return pd(s, tt, r);
    int ret = pd(s, st, r) + pd(s, tt, r);
    if (st != rt and tt != rt)
        ret += pd(s, rt, r);
    return ret;
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    IOS;
    cin >> n >> n;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        dg[u]++, dg[v]++;
    }
    for (int i = 1; i <= n; i++)
        if (dg[i] > 1)
            rt = i;
    cin >> m;
    for (int i = 1, s, t, ox, oy, r; i <= m; i++) {
        cin >> s >> t >> ox >> oy >> r;
        int ans = 0;
        ans = work(s, oy, s, t, r);
        if (ox and s != t) {
            ans += work(t, oy, s, t, r);
            if (s != rt and t != rt)
                ans += work(rt, oy, s, t, r);
        }
        cout << ans << "\n";
    }
    return 0;
}