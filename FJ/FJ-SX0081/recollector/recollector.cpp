#include<bits/stdc++.h>
#define int long long

using namespace std;

const int N = 1e4 + 5,
mod = 998244353;
int n,f[N],ans,g[N];
int sum[N];
int tot,he[N];
int ve[N],ne[N];
void add(int u,int v)
{
    ve[++tot] = v;
    ne[tot] = he[u];
    he[u] = tot;
}
int qp(int a,int k)
{
    int res = 1;
    while(k)
    {
        if(k & 1) res = res * a % mod;
        a = a * a % mod;
        k >>= 1;
    }
    return res;
}
void clear()
{
    for(int i = 1; i <= n; i++) 
        he[i] = 0;
    for(int i = 1; i <= tot; i++)
        ne[i] = ve[i] = 0;
    tot = 0;
}

void add1(int &a,int b)
{
    a = (a + b) % mod;
}

void dfs(int u,int fa)
{
    //int sum = 0;
    f[u] = 1;
    for(int i = he[u]; i; i = ne[i])
    {
        int v = ve[i];
        if(v == fa) continue;
        dfs(v,u);
        add1(sum[u],f[v]);
    }
    int q = qp(sum[u],mod - 2);
    //if(u == 1) cout << sum << "\n";
    for(int i = he[u]; i; i = ne[i])
    {
        int v = ve[i];
        if(v == fa) continue;
        add1(f[u],f[v] * f[v] % mod * q % mod);
        //if(u == 1)
        //    cout << f[v] * q % mod << "\n";
        //add1(g[v],1 - q + mod);
        //add1(g[u],g[v]);
    }
    //add1(ans,g[u]);
}
void dfs1(int u,int fa)
{
    int q = qp(sum[u],mod - 2);
    for(int i = he[u]; i; i = ne[i])
    {
        int v = ve[i];
        if(v == fa) continue;
        add1(g[v],(sum[u] - f[v] + mod) % mod * q % mod * (g[u] + 1) % mod);
        add1(g[v],g[u] * f[v] % mod * q % mod);
        dfs1(v,u);
    }
    add1(ans,g[u]);
}

void solve()
{
    cin >> n;
    for(int i = 1; i < n; i++)
    {
        int u,v;
        cin >> u >> v;
        add(u,v); add(v,u);
    } dfs(1,0); dfs1(1,0);
    // for(int i = 1; i <= n; i++)
    //     cout << g[i] << " ";
    // for(int i = 1; i <= n; i++)
    //     cout << i << " " << f[i] << "\n";
    //cout << "\n";
    cout << ans << "\n";
    clear();
}

signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    int id,T;
    cin >> id >> T;
    while(T--) solve();
    //cout << qp(2,mod - 2) << "\n";
    //cout << qp(3,mod - 2) << "\n";
    //cout << 2 * qp(3,mod - 2) % mod << "\n";
    //cout << 8 * qp(3,mod - 2) % mod << "\n";
    //cout << 2 + qp(2,mod - 2) << "\n";
    //cout << (1 + 25 * qp(18,mod - 2) % mod + 8 * qp(9,mod - 2) % mod) % mod << "\n";
}