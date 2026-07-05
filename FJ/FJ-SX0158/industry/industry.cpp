#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=1e5+10;
const int maxm=1e6+10;
const int mod=998244353;
const int INF=1e18;
int c,n,u,v,m,s,t,ox,oy,r,x,dep[maxn],st[maxn][20];
vector <int> g[maxn],k[20][20];
int rk(int i,int j){return (i==j?1:(i==x?2:(j==x?2:3)));}
void dfs(int x,int fa)
{
    st[x][0]=fa;
    for (int i=1;i<=17;i++) st[x][i]=st[st[x][i-1]][i-1];
    dep[x]=dep[fa]+1;
    for (auto y:g[x]) if (y!=fa) dfs(y,x);
}
int lca(int u,int v)
{
    if (dep[u]<dep[v]) swap(u,v);
    for (int i=17;i>=0;i--) if (dep[st[u][i]]>=dep[v]) u=st[u][i];
    if (u==v) return u;
    for (int i=17;i>=0;i--) if (st[u][i]&&st[v][i]&&st[u][i]!=st[v][i]) u=st[u][i],v=st[v][i];
    return u;
}
int cmp(int r,int a,int b)
{
    if (a==b) return 0;
    for (int i=0;i<min(k[r][a].size(),k[r][b].size());i++)
    {
        int op=cmp(r,k[r][a][i],k[r][b][i]);
        if (op) return op;
    }
    return (k[r][a].size()>k[r][b].size()?1:(k[r][a].size()<k[r][b].size()?-1:0));
}
void dfs2(int r,int x,int fa)
{
    for (auto y:g[x]) if (y!=fa)
    {
        dfs2(r,y,x);
        for (auto i:k[r][y]) k[r][x].push_back(i);
        k[r][x].push_back(y);
    }
    for (int i=0;i<k[r][x].size();i++) for (int j=i+1;j<k[r][x].size();j++) if (cmp(r,k[r][x][i],k[r][x][j])==-1) swap(k[r][x][i],k[r][x][j]);
}
signed main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin >> c >> n;
    for (int i=1;i<n;i++) cin >> u >> v,g[u].push_back(v),g[v].push_back(u);
    for (int i=1;i<=n;i++) if (g[i].size()==n-1) x=i;
    if (c==2) dfs(1,0);
    if (c==5||c==6) for (int i=1;i<=n;i++)
    {
        dfs2(i,i,0);
        for (auto j:k[i][i]) cout << j << " ";
        cout << "\n";
    }
    cin >> m;
    while (m--)
    {
        cin >> s >> t >> ox >> oy >> r;
        if (c==1)
        {
            vector <int> a,b;
            if (ox)
            {
                if (s==t) a.push_back(s);
                else
                {
                    a.push_back(s),a.push_back(t);
                    if (s!=x&&t!=x) a.push_back(x);
                }
            }
            else a.push_back(s);
            if (oy)
            {
                if (s==t) b.push_back(s);
                else
                {
                    b.push_back(s),b.push_back(t);
                    if (s!=x&&t!=x) b.push_back(x);
                }
            }
            else b.push_back(t);
            int ans=0;
            for (auto i:a) for (auto j:b) ans+=rk(i,j)<=r;
            cout << ans << "\n";
            continue;
        }
        if (c==2)
        {
            if (ox+oy==2) cout << dep[s]+dep[t]-dep[lca(s,t)]*2+3 << "\n";
            else if (ox+oy==0) cout << (s==t) << "\n";
            else cout << 1 << "\n";
            continue;
        }
        if (c==5||c==6)
        {
            int x=1;
            for (int i=0;i<k[s][s].size();i++) if (cmp(s,k[s][s][i],t)==1) x++;else break;
            cout << (x<=r) << "\n";
        }
    }
    return 0;
}
/*

1
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2


/*
cd /home/noilinux/FJ-SX0158/industry
g++ industry.cpp -o industry -std=gnu++14 -O2 -static
./industry

*/