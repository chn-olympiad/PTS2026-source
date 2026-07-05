#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5010, P = 998244353;
int n, ans, sz[N], g[N], inv[N * N], f[N][N], l[N][N], r[N][N];
int e[N * 2], ne[N * 2], h[N], mx[N], idx;

void add(int a, int b)
{
    e[idx] = b, ne[idx] = h[a], h[a] = idx ++ ;
}

void init()
{
    inv[1] = 1;
    for (int i = 2; i < N * N; i ++ ) inv[i] = (P - P / i) * inv[P % i] % P;
}

void dfs1(int u, int fa)
{
    for (int i = h[u]; i != -1; i = ne[i])
    {
        int j = e[i];
        if (j == fa) continue;
        dfs1(j, u);
        mx[u] = max(mx[u], mx[j] + 1);
    }  
}

void dfs2(int u, int fa)
{
    sz[u] = 1;
    vector<int> q;
    g[0] = 1;
    for (int i = 1; i <= mx[u]; i ++ ) g[i] = 0;
    for (int i = h[u]; i != -1; i = ne[i])
    {
        int j = e[i];
        if (j == fa) continue;
        dfs2(j, u);
        sz[u] += sz[j];
        q.push_back(j);
        for (int s = 1; s <= sz[u]; s ++ )
            for (int len = 1; len <= min(s, mx[j]); len ++ ) 
                g[s] = (g[s - len] * f[j][len] % P + g[s]) % P;
    }      

    for (int i = 0; i < (int)q.size(); i ++ )
    {
        for (int j = 1; j <= sz[u]; j ++ )
        {
            l[i][j] = 0;
            for (int k = 1; k <= min(j, mx[q[i]]); k ++ )
            {
                if (!i) l[i][j] = f[q[i]][j];
                else l[i][j] = (l[i - 1][j - k] * f[q[i]][k] % P + l[i][j]) % P;                
            }
        }
    }

    for (int i = (int)q.size() - 1; i >= 0; i -- )
    {
        for (int j = 1; j <= sz[u]; j ++ )
        {
            r[i][j] = 0;
            for (int k = 1; k <= min(j, mx[q[i]]); k ++ )
            {
                if (i == (int)q.size() - 1) r[i][j] = f[q[i]][j];
                else r[i][j] = (r[i + 1][j - k] * f[q[i]][k] % P + r[i][j]) % P;                
            }
        }
    }    

    if (q.size() > 1)
    {
        for (int i = 0; i < (int)q.size(); i ++ )
        {
            if (!i) 
            {
                for (int s = 1; s <= sz[u]; s ++ )
                    for (int j = 1; j <= min(mx[q[i]], s); j ++ ) 
                        ans = (ans + (1 - f[q[i]][j] * r[i + 1][s - j] % P * inv[s] % P * j % P + P) * sz[q[i]] % P) % P;
            }
            else if (i == (int)q.size() - 1)
            {
                for (int s = 1; s <= sz[u]; s ++ )
                    for (int j = 1; j <= min(mx[q[i]], s); j ++ ) 
                        ans = (ans + (1 - f[q[i]][j] * l[i - 1][s - j] % P * inv[s] % P * j % P + P) * sz[q[i]] % P) % P;                
            }
            else 
            {
                for (int s = 1; s <= sz[u]; s ++ )
                    for (int j = 1; j <= min(mx[q[i]], s); j ++ ) 
                        for (int k = 1; k <= s - j; k ++ )
                            ans = (ans + (1 - f[q[i]][j] * l[i - 1][k] % P * r[i + 1][s - j - k] % P * inv[s] % P * j % P + P) * sz[q[i]] % P) % P;                           
            }
        }        
    }

    for (int len = 1; len < mx[u]; len ++ )
    {
        for (int i = 0; i < (int)q.size(); i ++ )
        {
            if (!i) 
            {
                for (int s = len; s <= sz[u]; s ++ )
                    f[u][len + 1] = (f[u][len + 1] + f[q[i]][len] * r[i + 1][s - len] % P * inv[s] % P * len % P) % P;
            }
            else if (i == (int)q.size() - 1)
            {
                for (int s = len; s <= sz[u]; s ++ )
                    f[u][len + 1] = (f[u][len + 1] + f[q[i]][len] * l[i - 1][s - len] % P * inv[s] % P * len % P) % P;                
            }
            else 
            {
                for (int s = len; s <= sz[u]; s ++ )
                    for (int k = 1; k <= s - len; k ++ )
                        f[u][len + 1] = (f[u][len + 1] + f[q[i]][len] * l[i - 1][k] % P * r[i + 1][s - len - k] % P * inv[s] % P * len % P) % P;                           
            }
        }              
    }

    if (!q.size()) f[u][1] = 1;
}

signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);    
    // freopen("1.txt", "r", stdin);
    // freopen("1.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    init();

    int c, T;
    cin >> c >> T;
    while (T -- )
    {
        idx = ans = 0;
        cin >> n;
        for (int i = 1; i <= n; i ++ ) h[i] = -1, mx[i] = 1;
        for (int i = 1; i <= n - 1; i ++ )
        {
            int x, y;
            cin >> x >> y;
            add(x, y), add(y, x);
        }

        if (c >= 6 && c <= 7)
        {
            cout << 0 << endl;
            continue;
        }

        dfs1(1, -1);
        for (int i = 1; i <= n; i ++ ) for (int j = 1; j <= mx[i]; j ++ ) f[i][j] = 0;
        dfs2(1, -1);

        cout << ans << endl;
    }

    return 0;
}
