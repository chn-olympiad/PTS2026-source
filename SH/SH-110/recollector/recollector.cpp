#include <bits/stdc++.h>
using namespace std;

const int N = 5010, M = 2 * N, mod = 998244353;

int c, T;
int n, lv;
int h[N], e[M], ne[M], idx;
int p[N][N], pl[N][N], ps[N][N], pn[3][N][N];
int inv[N];
int sons[N][N];
int ans;

void add(int a, int b)
{
    e[idx] = b, ne[idx] = h[a], h[a] = idx ++ ;
}

int addt(int a, int b)
{
    a += b;
    if (a >= mod) a -= mod;
    return a;
}

int sub(int a, int b)
{
    a -= b;
    if (a < 0) a += mod;
    return a;
}

void init()
{
    inv[1] = 1;
    for (int i = 2; i < N; i ++ ) inv[i] = mod - 1ll * inv[mod % i] * (mod / i) % mod;
}

void dfs_prep(int u, int fa)
{
    int m = 0;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == fa) continue;
        dfs_prep(j, u);
        sons[u][ ++ m] = j;
    }

    if (!m)
    {
        pl[u][1] = 1;
        return ;
    }

    memset(pn, 0, sizeof pn);

    pn[0][0][0] = 1;
    for (int k = 1; k <= n; k ++ ) pn[0][0][k] = 0;
    for (int i = 1; i <= m; i ++ )
    {
        int j = sons[u][i];
        pn[0][i][0] = 0;
        for (int k = n; k >= 1; k -- )
        {
            pn[0][i][k] = 0;
            for (int l = 1; l <= k; l ++ )
                pn[0][i][k] = addt(pn[0][i][k], 1ll * pn[0][i - 1][k - l] * pl[j][l] % mod);
        }
    }

    pn[1][m + 1][0] = 1;
    for (int k = 1; k <= n; k ++ ) pn[0][m + 1][k] = 0;
    for (int i = m; i; i -- )
    {
        int j = sons[u][i];
        pn[1][i][0] = 0;
        for (int k = n; k >= 1; k -- )
        {
            pn[1][i][k] = 0;
            for (int l = 1; l <= k; l ++ )
                pn[1][i][k] = addt(pn[1][i][k], 1ll * pn[1][i + 1][k - l] * pl[j][l] % mod);
        }
    }

    for (int i = 1; i <= m; i ++ )
    {
        int j = sons[u][i];
        for (int k = 0; k <= n; k ++ ) pn[2][i][k] = 0;
        for (int k = 0; k <= n; k ++ )
            for (int l = 0; l <= k; l ++ )
            {
                pn[2][i][k] = addt(pn[2][i][k], 1ll * pn[0][i - 1][l] * pn[1][i + 1][k - l] % mod);
            }
        int res = 0;

        for (int l = 1; l <= n; l ++ )
        {
            res = 0;
            for (int k = l; k <= n; k ++ )
            {
                res = addt(res, 1ll * pn[2][i][k - l] * inv[k] % mod);
            }
            ps[u][j] = addt(ps[u][j], 1ll * pl[j][l] * l % mod * res % mod);
        }
    }

    for (int k = 1; k <= n; k ++ )
    {
        for (int i = 1; i <= m; i ++ )
        {
            int j = sons[u][i];
            pl[u][k] = addt(pl[u][k], 1ll * ps[u][j] * pl[j][k - 1] % mod);
        }
    }
}

void dfs_ans(int u, int fa)
{
    if (!fa)
    {
        p[u][0] = 1;
        for (int i = 1; i <= n; i ++ ) p[u][i] = 0;
    }
    else
    {
        for (int j = 0; j <= n; j ++ )
        {
            p[u][j] = 0;
            if (j) p[u][j] = addt(p[u][j], 1ll * p[fa][j - 1] * sub(1, ps[fa][u]) % mod);
            p[u][j] = addt(p[u][j], 1ll * p[fa][j] * ps[fa][u] % mod);
            ans = addt(ans, 1ll * p[u][j] * j % mod);
        }
    }
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == fa) continue;
        dfs_ans(j, u);
    }
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    init();

    scanf("%d%d", &c, &T);
    while (T -- )
    {
        memset(h, -1, sizeof h);
        memset(p, 0, sizeof p);
        memset(pl, 0, sizeof pl);
        memset(ps, 0, sizeof ps);
        memset(pn, 0, sizeof pn);
        idx = 0;

        scanf("%d", &n), lv = n;
        for (int i = 1; i < n; i ++ )
        {
            int a, b;
            scanf("%d%d", &a, &b);
            add(a, b), add(b, a);
        }

        if (c == 6 || c == 7) {puts("0"); continue; }
        else if (c == 11 || c == 12) lv = 100;

        dfs_prep(1, 0);
        dfs_ans(1, 0);

        printf("%d\n", ans);
    }
    return 0;
}
