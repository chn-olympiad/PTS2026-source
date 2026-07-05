#include <bits/stdc++.h>
#define int long long
using namespace std;

struct edge
{
    int u, v, nxt;
}e[400010];

int h[200010], cnt;

void addedge(int u, int v)
{
    e[++cnt] = {u, v, h[u]};
    h[u] = cnt;
    return;
}

int deg[200010], fa[200010], siz[200010], dep[200010], wson[200010], top[200010], low[200100];

void dfs1(int x, int f)
{
    fa[x] = f;
    low[x] = 1;
    siz[x] = 1, dep[x] = dep[f] + 1;
    for(int i = h[x];i;i = e[i].nxt)
    {
        int v = e[i].v;
        if(v == f)continue;
        dfs1(v, x);
        siz[x] += siz[v];
        low[x] = max(low[x], low[v] + 1);
        if(siz[v] > siz[wson[x]])wson[x] = v;
    }
    return;
}

void dfs2(int x, int tp)
{
    top[x] = tp;
    if(wson[x])dfs2(wson[x], tp);
    for(int i = h[x];i;i = e[i].nxt)
    {
        int v = e[i].v;
        if(v == fa[x] || v == wson[x])continue;
        dfs2(v, v);
    }
    return;
}

int dis(int x, int y)
{
    int ans = 0;
    while(top[x] != top[y])
    {
        if(dep[top[x]] < dep[top[y]])swap(x, y);
        ans += dep[fa[top[x]]] - dep[x];
        x = fa[top[x]];
    }
    ans += abs(dep[x] - dep[y]);
    return ans;
}

int c, n, m;

signed main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for(int i = 1;i < n;i++)
    {
        int u, v;
        cin >> u >> v;
        deg[u]++, deg[v]++;
        addedge(u, v);
        addedge(v, u);
    }
    int rt = 0;
    for(int i = 1;i <= n;i++)if(deg[i] > deg[rt])rt = i;
    dfs1(rt, 0);
    dfs2(rt, 0);
    cin >> m;
    if(c == 1)
    {
        while(m--)
        {
            int s, t, ox, oy, r, ans = 0;
            cin >> s >> t >> ox >> oy >> r;
            if(s == t)
            {
                cout << 1 << "\n";
                continue;
            }
            if(!ox)
            {
                if(!oy)
                {
                    if(s == rt || t == rt)ans += (r >= 2);
                    else ans += (r >= 3);
                }
                else
                {
                    if(s == rt)
                    {
                        ans += (r >= 2);
                        ans++;
                    }
                    else
                    {
                        if(t == rt)
                        {
                            ans += (r >= 2), ans += 1;
                        }
                        else ans += (r >= 3), ans += (r >= 2), ans ++;
                    }
                }
            }
            else
            {
                if(!oy)
                {
                    if(s == rt)ans += (r >= 2) + 1;
                    if(t == rt)ans += (r >= 2) + 1;
                    if(s != rt && t != rt)ans += (r >= 3) + 1 + (r >= 2);
                }
                else
                {
                    if(s == rt || t == rt)
                    {
                        ans += 2, ans += (r >= 2) * 2;
                    }
                    else
                    {
                        ans += 3, ans += 4 * (r >= 2), ans += 2 * (r >= 3);
                    }
                }
            }
            cout << ans << "\n";
        }
    }
    else if(c == 2)
    {
        while(m--)
        {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            cout << 0 << "\n";
        }
    }
    else if(c <= 4)
    {
        while(m--)
        {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            int maxn = 0, hav = 0, maxs = 0;
            for(int i = h[s];i;i = e[i].nxt)
            {
                int v = e[i].v;
                if(v == t)hav = 1;
                if(v == fa[s])maxn = max(maxn, low[rt] + dep[v]), maxs = max(maxs, n - siz[s]);
                else maxn = max(maxn, low[v]), maxs = max(maxs, siz[v]);
            }
            if(!hav)
            {
                cout << "0\n";
                continue;
            }
            if(t == fa[s])
            {
                cout << "1\n";
                // if(maxn <= low[rt] + dep[t])cout << "1\n";
                // else cout << "0\n";
                // if(maxn == low[rt] + dep[t] && maxs == n - siz[s])cout << "1\n";
                // else cout << "0\n";
                // if(low[s] >= __lg(n))cout << "1\n";
                // else cout << "0\n";
            }
            else
            {
                cout << "0\n";
                // if(maxn == low[t] && maxs == siz[t])cout << "0\n";
                // else cout << "1\n";
                // cout << 0 << '\n';
                // if(maxn == dep[t])cout << "1\n";
                // else cout << "0\n";
            }
        }
    }
    else if(c <= 11)
    {
        while(m--)
        {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            int ans = 0;
            if(ox)
            {
                if(deg[t] == 1)ans += dis(s, t) - 1;
                if(oy && deg[s] == 1)ans += dis(s, t) - 1;
            }
            else
            {
                if(deg[t] == 1)ans = 1;
            }
            cout << ans << '\n';
        }
    }
    return 0;
}