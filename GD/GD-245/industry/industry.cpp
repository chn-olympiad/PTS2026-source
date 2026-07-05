#include <bits/stdc++.h>
#define fi first
#define endl '\n'
#define se second
#define il inline
#define pb push_back
#define INF 0x3f3f3f3f
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 0
#else
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
#endif
typedef long long ll;
typedef pair<int, int> pii;
const int N = 1e5 + 10;
const int lgn = 20;
int n, m, st[N][lgn], dep[N], vis[N], pos[N];
vector<int> G[N];
void dfs(int u, int fa)
{
    dep[u] = dep[st[u][0] = fa] + 1;
    for (int i = 1; i < lgn; i++)
        st[u][i] = st[st[u][i - 1]][i - 1];
    for (auto v : G[u])
    {
        if (v == fa) continue;
        dfs(v, u);
    }
}
int lca(int u, int v)
{
    if (dep[u] < dep[v]) swap(u, v);
    for (int i = lgn - 1; ~i; i--)
        if (dep[st[u][i]] >= dep[v])
            u = st[u][i];
    if (u == v) return u;
    for (int i = lgn - 1; ~i; i--)
        if (st[u][i] != st[v][i])
            u = st[u][i], v = st[v][i];
    return st[u][0];
}
int dis(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
void dfs1(int u, int fa)
{
    st[u][0] = fa;
    for (auto v : G[u])
        if (v != fa)
            dfs1(v, u);
}
vector<int> vec;
void dfs2(int u)
{
    if (st[u][0] && !vis[st[u][0]])
    {
        vis[st[u][0]] = 1;
        dfs2(st[u][0]);
        vec.pb(st[u][0]);
    }
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int Cas;
    cin >> Cas >> n;
    for (int i = 1, u , v; i < n; i++)
        cin >> u >> v, G[u].pb(v), G[v].pb(u);
    if (Cas == 1)
    {
        cin >> m;
        int x;
        for (int i = 1; i <= n; i++)
            if (G[i].size() == n - 1)
                x = i;
        while (m--)
        {
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            vector<int> a, b;
            a.pb(s), b.pb(t);
            if (o1)
            {
                if (s != t)
                {
                    if (s != x && t != x) a.pb(x);
                    a.pb(t);
                }
            }
            if (o2)
            {
                if (s != t)
                {
                    if (s != x && t != x) b.pb(x);
                    b.pb(s);
                }
            }
            int ans = 0;
            for (auto u : a)
                for (auto v : b)
                {
                    if (u == x)
                        ans += (v != x) + 1 <= r;
                    else
                        ans += (v == u ? 1 : int(v == x ? (2 <= r) : (3 <= r)));
                }
            cout << ans << endl;
        }
        return 0;
    }
    if (Cas == 2)
    {
        dfs(1, 0);
        cin >> m;
        while (m--)
        {
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            if (o1 + o2 == 0) cout << (s == t) << endl;
            else if (o1 + o2 == 2) cout << dis(s, t) + 1 << endl;
            else cout << 1 << endl;
        }
        return 0;
    }
    if (3 <= Cas && Cas <= 11)
    {
        cin >> m;
        while (m--)
        {
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            dfs1(s, 0);
            for (int i = 1; i <= n; i++) vis[i] = 0;
            int res = 0;
            for (int i = n; i >= 1; i--)
                if (!vis[i])
                {
                    vec.clear(), dfs2(i);
                    for (auto  x : vec) pos[x] = ++res;
                }
            res++;
            for (int i = 1; i <= n; i++)
                if (!vis[i])
                    pos[i] = res;
            cout << (pos[t] <= r) << endl;
        }
    }
    return 0;
}
