#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;

//main
vector <int> G[N];
vector <int> G2[N];
int vis[N],tx[N],ty[N],op[2005][2005],op2[2005][2005],tf[N],tdp[N],wdp[N],tsn[N],qmx[N],hmx[N],f[2005][2005];
int id,n,m,rt;
int txs,tys;
int slva(int u,int v,int r)
{
    if(u == rt) return (u == v ? 1<=r:2<=r);
    return (u == v ? 1<=r : (v == rt ? 2<=r:3<=r) );
}
int gtana(int r)
{
    int s = 0;
    for(int i = 1;i<=txs;i++)   for(int j = 1;j<=tys;j++)   s += slva(tx[i],ty[j],r);
    return s;
}
void initdfs(int u,int f)
{
    tdp[u] = tdp[f]+1;
    G2[u].clear();
    for(int v:G[u])
    {
        if(v == f)
            continue;
        G2[u].push_back(v);
        initdfs(v,u);
    }
}
void dfs(int u,int f)
{
    int mx = 0;
    for(int v:G[u])
    {
        if(v == f)
            continue;
        dfs(v,u);
        if(tdp[v] > mx)
            mx = tdp[v],tsn[u] = v;
    }
    tdp[u] = mx+1;
}
void dfs2(int u,int f)
{
    qmx[0] = 0;
    int ts = 0;
    for(int v:G[u])
    {
        if(v == f)
            continue;
        ts++;
        qmx[ts] = max(qmx[ts-1],tdp[v]);
    }
    hmx[ts+1] = 0;
    for(int i = (int)(G[u].size())-1;i>=0;i--)
    {
        if(G[u][i] == f)
            continue;
        hmx[ts] = max(hmx[ts+1],tdp[G[u][i]]);
        ts--;
    }
    for(int v:G[u])
    {
        if(v == f)
            continue;
        ts++;
        wdp[v] = max({wdp[u],qmx[ts-1]+1,hmx[ts+1]+1})+1;
        if(wdp[v] > tdp[v]) tsn[v] = u;
    }
    for(int v:G[u])
    {
        if(v == f)
            continue;
        dfs2(v,u);
    }
}
//

//divide a tree into chains
int dfn[N],ddf[N],dp[N],sz[N],sn[N],ft[N],tp[N];
int tod;
void dtc(int u,int f)
{
    ft[u] = f;
    dp[u] = dp[f]+1;
    sz[u] = 1;
    int mx = 0;
    for(int v:G[u])
    {
        if(v == f)
            continue;
        dtc(v,u);
        sz[u] += sz[v];
        if(sz[v] > mx)
            mx = sz[v],sn[u] = v;
    }
}
void dtc2(int u,int f,int lup)
{
    dfn[++tod] = u,ddf[u] = tod;
    tp[u] = lup;
    if(sn[u])   dtc2(sn[u],u,lup);
    for(int v:G[u])
    {
        if(v == f || v == sn[u])
            continue;
        dtc2(v,u,v);
    }
}
int LCA(int u,int v)
{
    while(tp[u] != tp[v])
    {
        if(dp[tp[u]] > dp[tp[v]])   u = ft[tp[u]];
        else    v = ft[tp[v]];
    }
    return (dp[u] > dp[v] ? v:u);
}
int ds(int u,int v)
{
    return dp[u]+dp[v]-2*dp[LCA(u,v)]+1;
}
//

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin >> id;
    if(id == 1)
    {
        cin >> n;
        int u,v;
        for(int i = 1;i<n;i++)
        {
            cin >> u >> v;
            vis[u]++,vis[v]++;
        }
        for(int i = 1;i<=n;i++) if(vis[i] > 1)  rt = i;
        cin >> m;
        int t,t2,r;
        // cout << rt <<" ";
        while(m--)
        {
            cin >> u >> v >> t >> t2 >> r;
            int s = 0;
            txs = tys = 0;
            tx[++txs] = u,ty[++tys] = v;
            if(t)
            {
                if(u == rt)
                {
                    if(u != v)  tx[++txs] = v;
                }
                else
                {
                    if(u != v)  tx[++txs] = rt;
                    if(v != rt) tx[++txs] = v;
                }
            }
            if(t2)
            {
                if(v == rt)
                {
                    if(u != v)  ty[++tys] = u;
                }
                else
                {
                    if(u != v)  ty[++tys] = rt;
                    if(u != rt) ty[++tys] = u;
                }
            }
            cout << gtana(r) <<"\n";
        }
        return 0;
    }
    if(id == 2)
    {
        cin >> n;
        int u,v;
        for(int i = 1;i<n;i++)
        {
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dtc(1,0);
        dtc2(1,0,1);
        int t,t2,r;
        cin >> m;
        while(m--)
        {
            cin >> u >> v >> t >> t2 >> r;
            if(t && t2) cout << ds(u,v) <<"\n";
            else    cout << ((t|t2) ? 1:u == v) <<"\n";
        }
        return 0;
    }
    if(id >= 3 && id <= 4)
    {
        cin >> n;
        int u,v;
        for(int i = 1;i<n;i++)
        {
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs(1,0);
        wdp[1] = 0;
        dfs2(1,0);
        int t,t2,r;
        cin >> m;
        while(m--)
        {
            cin >> u >> v >> t >> t2 >> r;
            if(u == v || v == tsn[u])   cout << 1 <<"\n";
            else cout << 0 <<"\n";
        }
        return 0;
    }
    cin >> n;
    int u,v;
    for(int i = 1;i<n;i++)
    {
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for(int i = 1;i<=n;i++)
    {
        initdfs(i,0);
        for(int j = 1;j<=n;j++) tf[j] = j,op2[j][j] = 1;
        sort(tf+1,tf+n+1,
        [&](int x,int y)
        {
            return tdp[x] > tdp[y];
        });
        for(int j = 1;j<=n;j++)
        {
            u = tf[j];
            sort(G2[u].begin(),G2[u].end(),
            [&](int x,int y)
            {
                return !op[x][y];
            });
            for(int k = 1;k<j;k++)
            {
                v = tf[k];
                int t = 1;
                for(int ii = 0;ii<min(G2[u].size(),G2[v].size());ii++)
                {
                    if(op[G2[u][ii]][G2[v][ii]])
                    {
                        t = 0;
                        break;
                    }
                    else if(op2[G2[u][ii]][G2[v][ii]])  continue;
                    else
                    {
                        t = 2;
                        break;
                    }
                }
                if(t == 1)  t = (G2[u].size() == G2[v].size() ? 1:(!(G2[u].size() < G2[v].size()))*2);
                if(!t)  op[u][v] = 1,op[v][u] = 0,op2[u][v] = op2[v][u] = 0;
                else if(t == 1) op[u][v] = op[v][u] = 0,op2[u][v] = op2[v][u] = 1;
                else    op[u][v] = 0,op[v][u] = 1,op2[u][v] = op2[v][u] = 0;
            }
        }
        sort(tf+1,tf+n+1,
        [&](int x,int y)
        {
            return !op[x][y];
        });
        int ts = 0;
        for(int j = 1;j<=n;j++)
        {
            if(j == 1 || !op2[tf[j]][tf[j-1]])  ts++;
            f[i][tf[j]] = ts;
        }
        // for(int j = 1;j<=n;j++)
        //     for(int k = 1;k<=n;k++)
        //         cout << op[j][k] <<" \n"[k == n];
        // cout <<"\n";
    }
    int t,t2,r;
    cin >> m;
    while(m--)
    {
        cin >> u >> v >> t >> t2 >> r;
        cout << (f[u][v] <= r) <<"\n";
    }
    return 0;
}