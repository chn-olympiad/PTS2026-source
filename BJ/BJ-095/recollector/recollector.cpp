#include<bits/stdc++.h>
#define rep(i, l, r) for(int i = (l), i##END = (r); i <= i##END; ++i)
#define per(i, l, r) for(int i = (l), i##END = (r); i >= i##END; --i)
using namespace std;
using ll = long long;
constexpr int N{105}, P{998244353};
int tid, T, n, sz[N];
vector<int> e[N];
ll inv[N], f[N][N][N], sf[N][N], g[N][N][N], h[N][N][N], sh[N][N], tf[N][N], th[N][N], tg[N][N];
namespace cone
{
    int h[N], sz[N], len[N];
    ll pr, ans;
    void pre(int u, int fa)
    {
        if(fa)
            e[u].erase(find(e[u].begin(), e[u].end(), fa));
        sz[u] = 1;
        for(int v : e[u])
            pre(v, u), sz[u] += sz[v];
    }
    void dfs(int u, int fa)
    {
        int s = 0;
        for(int v : e[u])
            dfs(v, u), s += len[v];//cout<<u<<' '<<len[u]<<endl;
        len[u] = e[u].empty() ? 1 : len[h[u]] + 1;
        if(!e[u].empty())
            pr = pr * len[h[u]] % P * inv[s] % P;
    }
    void Dfs(int u)
    {
        if(u == n + 1)
        {
            pr = 1;
            dfs(1, 0);//cout<<"PR"<<pr<<endl;
            rep(i, 1, n) for(int v : e[i]) if(v != h[i])
                (ans += pr * sz[v]) %= P;
            return;
        }
        if(e[u].empty())
            Dfs(u + 1);
        for(int v : e[u])
            h[u] = v, Dfs(u + 1);
    }
    void main()
    {
        ans = 0;
        memset(h, 0, sizeof(h));
        pre(1, 0);
        Dfs(1);
        cout << ans << '\n';
    }
}
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    inv[1] = 1;
    rep(i, 2, N - 1)
        inv[i] = (P - P / i) * inv[P % i] % P;
    for(cin >> tid >> T; T--;)
    {
        cin >> n;
        bool fg = 1;
        rep(i, 1, n)
            e[i].clear();
        rep(i, 2, n)
        {
            int u, v;
            cin >> u >> v;
            if(u != i - 1 || v != i)
                fg = 0;
            e[u].emplace_back(v);
            e[v].emplace_back(u);
        }
        if(fg)
            cout << "0\n";
        else
            cone::main();
    }
    return 0;
}
/*
0 1
5
1 2
1 3
1 4
2 5
*/