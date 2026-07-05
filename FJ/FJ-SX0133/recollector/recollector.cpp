#include <bits/stdc++.h>
using namespace std;

const int N = 505;
const int mod = 998244353;

ifstream fin("recollector.in",ios_base::in);
ofstream fout("recollector.out",ios_base::out);
int c,T;
int n;
vector<int> to[N];
void addedge(int u,int v)
{
    to[u].push_back(v);
    to[v].push_back(u);
    return;
}
long long ans[N];
long long f[N][N],g[N];
long long ny[N * 2];
void init()
{
    for(int i = 1; i <= n; i++)
        to[i].clear();
    memset(f,0,sizeof(f));
    memset(g,0,sizeof(g));
    memset(ans,0,sizeof(ans));
    return;
}
int siz[N];
void dfs3(int u,int fa)
{
    siz[u] = 1;
    for(int p : to[u])
    {
        if(p != fa)
            dfs3(p,u);
        siz[u] += siz[p];
    }

    return;
}
long long px[N][N],tmp[N][N];
void dfs1(int u,int fa)
{
    bool flag = 0;


    for(int p : to[u])
    {
        if(p == fa)
            continue;
        flag = 1;
        dfs1(p,u);
    }
    if(!flag)
        f[u][1] = 1;


    for(int p : to[u])
    {
        memset(px[u],0,sizeof(px[u]));
        px[u][0] = 1;
        if(p == fa)
            continue;
        for(int q : to[u])
        {
            if(q == fa || q == p)
                continue;
            memset(tmp[u],0,sizeof(tmp[u]));
            for(int i = 0; i <= siz[u]; i++)
                for(int j = 0; j <= siz[u]; j++)
                {
                    tmp[u][i + j] += (px[u][i] * f[q][j]) % mod;
                    tmp[u][i + j] %= mod;
                }
            memcpy(px[u],tmp[u],sizeof(tmp[u]));
        }
        for(int i = 1; i <= siz[u]; i++)
            for(int j = 0; j <= siz[u]; j++)
            {
                f[u][i + 1] += (((((f[p][i] * px[u][j]) % mod) * i) % mod) * ny[i + j]) % mod;
                g[p] += (((((f[p][i] * px[u][j]) % mod) * i) % mod) * ny[i + j]) % mod;
                f[u][i + 1] %= mod;
                g[p] %= mod;
            }
    }
    return;
}

void dfs2(int u,int fa)
{
    ans[u] = (ans[fa] + mod + (1 - g[u])) % mod;
    for(int p : to[u])
    {
        if(p == fa)
            continue;
        dfs2(p,u);
    }
    return;
}
void solve()
{
    dfs3(1,0);
    dfs1(1,0);
    /*for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
            cout << f[i][j] << ' ';
        cout << '\n';
    }
    for(int j = 1; j <= n; j++)
        cout << g[j] << ' ';
    cout << endl;*/
    g[1] = 1;
    dfs2(1,0);
    /*for(int j = 1; j <= n; j++)
        cout << ans[j] << ' ';
    cout << endl;*/
    long long res = 0;
    for(int i = 1; i <= n; i++)
    {
        res += ans[i];
        res %= mod;
    }

    fout << res << '\n';
    return;
}


int main()
{

    ios::sync_with_stdio(0);
    fin.tie(0);
    fout.tie(0);
    ny[1] = 1;
    for(int i = 2; i < N * 2; i++)
    {
        ny[i] = -ny[mod % i] * (mod / i);
        ny[i] += (-ny[i] / mod + 1) * mod;
    }

    fin >> c >> T;
    for(int i = 1; i <= T; i++)
    {

        fin >> n;
        for(int j = 1; j <= n - 1; j++)
        {
            int u,v;
            fin >> u >> v;
            addedge(u,v);
        }
        solve();
        init();
    }
    fin.close();
    fout.close();
    return 0;
}
