#include <bits/stdc++.h>
#define int long long
#define vi vector<int>
#define pb push_back
using namespace std;
vi v[100010], vec[100010];
int dep[100010], f[100010], cnt[100010];
void dfs(int x, int fa)
{
    dep[x] = dep[fa] + 1, f[x] = fa;
    for (auto i : v[x])
    {
        if (i == fa) continue;
        dfs(i, x);
        cnt[x]++;
    }
}
vi calc(int x, int y)
{
    vi V;
    while (x != y)
    {
        if (dep[x] > dep[y])
        {
            V.pb(x);
            x = f[x];
        }
        else
        {
            V.pb(y);
            y = f[y];
        }
    }
    V.pb(x);
    return V;
}
int ans[2010][2010], w[2010];
signed main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c, n, m;
    cin >> c >> n;
    for (int i = 1; i < n; i++)
    {
        int x, y;
        cin >> x >> y;
        v[x].pb(y), v[y].pb(x);
    }
    if (5 <= c && c <= 8)
    {
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= n; j++) cnt[j] = 0;
            dfs(i, 0);
            priority_queue<pair<vi, int>, vector<pair<vi, int>>, greater<pair<vi, int>>> q;
            for (int j = 1; j <= n; j++)
            {
                vec[j].clear();
                if (cnt[j] == 0) q.push({vec[j], j});
            }
            int p = 1;
            vi last;
            while (!q.empty())
            {
                auto [vv, x] = q.top();
                q.pop();
                if (vv == last) ans[i][x] = p;
                else ans[i][x] = ++p;
                last = vv;
                if (!f[x]) continue;
                vec[f[x]].pb(ans[i][x]);
                if (vec[f[x]].size() == cnt[f[x]])
                {
                    sort(vec[f[x]].begin(), vec[f[x]].end(), greater<int>());
                    q.push({vec[f[x]], f[x]});
                }
            }
            for (int j = 1; j <= n; j++) w[j] = ans[i][j];
            sort(w + 1, w + n + 1);
            for (int j = 1; j <= n; j++) ans[i][j] = n - (upper_bound(w + 1, w + n + 1, ans[i][j]) - w) + 2;
        }
        cin >> m;
        while (m--)
        {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            cout << (ans[s][t] <= r ? 1 : 0) << '\n';
        }
        return 0;
    }
    if (c == 1)
    {
        int p = 0;
        for (int i = 1; i <= n; i++) if (v[i].size() == n - 1) p = i;
        dfs(p, 0);
        cin >> m;
        while (m--)
        {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vi vx, vy;
            if (ox == 0) vx = {s};
            else vx = calc(s, t);
            if (oy == 0) vy = {t};
            else vy = calc(s, t);
            int ans = 0;
            for (auto x : vx) for (auto y : vy)
            {
                if (x == p)
                {
                    int w = (y == p ? 1 : 2);
                    ans += (w <= r);
                }
                else
                {
                    int w = (y == x ? 1 : (y == p ? 2 : 3));
                    ans += (w <= r);
                }
            }
            cout << ans << '\n';
        }
        return 0;
    }
    if (c == 2)
    {
        dfs(1, 0);
        for (int i = 1; i <= n; i++) cnt[i] = 0;
        cin >> m;
        while (m--)
        {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vi vx, vy;
            if (ox == 0) vx = {s};
            else vx = calc(s, t);
            if (oy == 0) vy = {t};
            else vy = calc(s, t);
            int ans = 0;
            for (auto i : vx) cnt[i]++;
            for (auto i : vy) if (++cnt[i] == 2) ans++;
            for (auto i : vx) cnt[i]--;
            for (auto i : vy) cnt[i]--;
            cout << ans << '\n';
        }
        return 0;
    }
    cin >> m;
    while (m--) cout << 0 << '\n'; // I do my best.
    return 0;
}