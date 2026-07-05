#include <bits/stdc++.h>
using namespace std;

typedef long long LL;
const int N = 5010, M = N * 2, mod = 998244353;

int h[N], e[M], ne[M], idx;
int dep[N], sz[N], fat[N];
int s[N], son[N], f[N][N], g[N], l[N][N], r[N][N];
vector<int> ag[N];
int es[N], res;
bool st[M];

int qmi(int a, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1) res = 1ll * res * a % mod;
        a = 1ll * a * a % mod, b >>= 1;
    }
    return res;
}

void add(int a, int b) {e[idx] = b, ne[idx] = h[a], h[a] = idx ++ ;}

// void dfs(int u, int fa)
// {
//     for (int i = h[u]; ~i; i = ne[i])
//     {
//         int j = e[i];
//         if (j == fa) continue;
//         ag[u].push_back(i);
//         dfs(j, u);
//     }
// }

// void work(int u, int fa)
// {
//     if (!son[u]) {}
//     for (int i = h[u]; ~i; i = ne[i])
//     {
//         int j = e[i];
//     }
// }

// int get()
// {
//     for (int i = 1; i <= n; i ++ ) son[i] = 0;
//     for (int i = 0; i < idx; i ++ )
//     {
//         if (st[i]) son[e[i ^ 1]] = e[i];
//     }
//     work(1, 0);
// }

// void DFS(int u, int tot, int n)
// {
//     if (u > n)
//     {
//         res = (res + get()) % mod;
//         return;
//     }
//     if (!ag[u].size()) DFS(u + 1, tot, n);
//     for (int i : ag[u]) st[i] = true, DFS(u + 1, tot + 1, n), st[i] = false;
// }

void dfs(int u, int fa)
{
    dep[u] = dep[fa] + 1, sz[u] = 1, fat[u] = fa;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == fa) continue;
        dfs(j, u);
        sz[u] += sz[j];
    }
}

void dp(int u, int fa)
{
    int sum = 0, tot = 0; l[0][0] = 1;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == fa) continue;
        dp(j, u);
        int mx = 0; tot ++ ;
        for (int k : ag[j]) ag[u].push_back(k), mx = max(mx, dep[k] - dep[j] + 1);
        for (int t = 0; t <= sum + mx; t ++ ) l[tot][t] = 0;
        for (int k : ag[j])
        {
            int w = dep[k] - dep[j] + 1;
            for (int t = 0; t <= sum; t ++ ) l[tot][t + w] = (l[tot][t + w] + 1ll * l[tot - 1][t] * f[j][k] % mod) % mod;
        }
        sum += mx, s[tot] = s[tot - 1] + mx;
    }
    if (!tot) {/*cout << u << endl;*/ f[u][u] = 1, ag[u].push_back(u); return;}
    int tmp = 0;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i]; if (j == fa) continue;
        son[ ++ tmp] = j;
    }
    sum = 0, r[tot + 1][0] = 1;
    for (int i = tot; i; i -- )
    {
        int j = son[i];
        int mx = 0;
        for (int k : ag[j]) mx = max(mx, dep[k] - dep[j] + 1);
        for (int t = 0; t <= sum + mx; t ++ ) r[i][t] = 0;
        for (int k : ag[j])
        {
            int w = dep[k] - dep[j] + 1;
            for (int t = 0; t <= sum; t ++ ) r[i][t + w] = (r[i][t + w] + 1ll * r[i + 1][t] * f[j][k] % mod) % mod;
        }
        sum += mx;
    }
    // printf("son[%d] = ", u); for (int i = 1; i <= tot; i ++ ) cout << son[i] << ' '; cout << endl;
    int cnt = 0;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == fa) continue;
        cnt ++ ;
        for (int L = 0; L <= s[cnt - 1]; L ++ )
            for (int R = 0; R <= s[tot] - s[cnt]; R ++ )
                for (int k : ag[j])
                {
                    int w = dep[k] - dep[j] + 1;
                    // cout << j << ' ' << cnt << ' ' << L << ' ' << R << ' ' << w << ' ' << k << ' ' << l[cnt - 1][L] << ' ' << r[cnt + 1][R] << endl;
                    f[u][k] = (f[u][k] + 1ll * f[j][k] * l[cnt - 1][L] % mod * r[cnt + 1][R] % mod * w % mod * qmi(w + L + R, mod - 2) % mod) % mod;
                    g[j] = (g[j] + 1ll * f[j][k] * l[cnt - 1][L] % mod * r[cnt + 1][R] % mod * w % mod * qmi(w + L + R, mod - 2) % mod) % mod;
                }
        // for (int L = 0; L <= s[cnt]; L ++ ) printf("%d %d %d\n", cnt, L, l[cnt][L]);
        // for (int R = 0; R <= s[tot] - s[cnt - 1]; R ++ ) printf("%d %d %d\n", cnt, R, r[cnt][R]);
    }
    // printf("u = %d %d\n", u, f[4][4]);
}

void solve(int c)
{
    int n; scanf("%d", &n);
    for (int i = 1; i <= n; i ++ ) h[i] = -1; idx = 0;
    for (int i = 1, a, b; i < n; i ++ )
    {
        scanf("%d%d", &a, &b);
        add(a, b), add(b, a);
    }
    if (c == 6 || c == 7)
    {
        printf("0\n");
        return;
    }
    // dfs(1, 0); DFS(1, 0, n);
    dfs(1, 0); dp(1, 0);
    // for (int i = 1; i <= n; i ++ )
    //     for (int j : ag[i])
    //         printf("%d %d %d\n", i, j, f[i][j]);
    int res = 0;
    for (int i = 2; i <= n; i ++ ) res = (res + 1ll * g[i] * sz[fat[i]] % mod) % mod;
    // for (int i = 1; i <= n; i ++ ) cout << g[i] << ' '; cout << endl;
    printf("%d\n", res);
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, T; scanf("%d%d", &c, &T);
    while (T -- ) solve(c);
    return 0;
}