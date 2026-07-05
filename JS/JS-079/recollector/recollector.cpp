#include<bits/stdc++.h>
using namespace std;
int n;
const int mod = 998244353;
const int MAXN = 5e3 + 10;
vector<int> to[MAXN];
int fa[MAXN], dep[MAXN], sz[MAXN];
int x[MAXN];
vector<pair<int, int>> son[MAXN];
void add(int &x, int y)
{
    x += y;
    if (x >= mod) x -= mod;
}
int power(int a, int b)
{ 
    if (a == 0) return 1;
    int ret = 1;
    for(; b; b >>= 1)
    {
        if (b & 1) ret = 1ll * ret * a % mod;
        a = 1ll * a * a % mod;
    }
    return ret;
}
void pdfs(int u)
{
    dep[u] = dep[fa[u]] + 1;
    sz[u] = 1;
    for(auto v : to[u])
    {
        if (v == fa[u]) continue;
        fa[v] = u;
        pdfs(v);
        sz[u] += sz[v];
    }
}
int ans;
vector<pair<int, int>> e[MAXN];
int tot[MAXN], s[MAXN];
void print(int x)
{
    for(int i = 1; i <= 114514; ++i)
    {
        if (1ll * x * i % mod < 10000000) 
        {
            cout << 1ll * x * i % mod << '/' << i << ' ';
            return;
        }
    }
    cout << "err" << '\n';
}
void dfs(int u)
{
    for(auto v : to[u])
    {
        if (v == fa[u]) continue;
        dfs(v);
    } 
    cout << "-----" << u << '\n';
    for(int i = 1; i <= n; ++i) e[i].clear();
    for(auto t : son[u])
    {
        int r = t.first;
        e[dep[r]].push_back(t);
    } 
    int ret = 1;
    for(int i = n; i; --i)
    {
        if (e[i].empty()) continue;
        cout << "----" << i << '\n';
        int sum = 1;
        for(auto t : e[i])
        {
            cout << t.first << ' ';
            add(s[t.second], x[t.first]);
        }
        cout << '\n';
        for(auto v : to[u])
        {
            if (v == fa[u] || !s[v]) continue;
            s[v] = 1ll * (s[v] + 1) * power(2, mod - 2) % mod;
            sum = 1ll * sum * s[v] % mod;
        }
        for(auto t : e[i]) 
        {
            int r = t.first;
            x[r] = 1ll * ret * power(tot[t.second], mod - 2) % mod * x[r] % mod * sum % mod * power(s[t.second], mod - 2) % mod;
        }
        for(auto t : e[i])
        {
            if (!s[t.second]) continue;
            ret = 1ll * ret * power(tot[t.second], mod - 2) % mod;
            add(tot[t.second], s[t.second]);
            ret = 1ll * ret * tot[t.second] % mod;
            s[t.second] = 0;
        }
        cout << "-----\n";
    }
    int cnt = to[u].size() - (u > 1);
    //cout << u << ' ' << cnt << '\n';
    if (!cnt) x[u] = 1;
    for(auto t : son[u])
    {
        int r = t.first;
        x[r] = 1ll * x[r] * power(cnt, mod - 2) % mod;
        add(ans, 1ll * x[r] * sz[t.second] % mod);
        cout << r << ' ';
        print(x[r]);
        cout << '\n';
    }
    cout << "------\n";
}
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int c, T;
    cin >> c >> T;
    while (T--)
    {
        cin >> n;
        for(int i = 1; i <= n; ++i) to[i].clear();
        for(int i = 0, u, v; i < n - 1; ++i)
        {
            cin >> u >> v;
            to[u].push_back(v);
            to[v].push_back(u);
        }
        pdfs(1);
        for(int i = 1; i <= n; ++i) 
        {
            son[i].clear();
        }
        for(int i = 2; i <= n; ++i)
        {
            if (to[i].size() > 1) continue;
            int u = i;
            while (u > 1)
            {
                son[fa[u]].push_back({i, u});
                u = fa[u];
            }
        }
        ans = 0;
        dfs(1);
        cout << ans << '\n';
        cout << "\n\n\n\n\n\n"; 
    }
    return 0;
}//qingkong