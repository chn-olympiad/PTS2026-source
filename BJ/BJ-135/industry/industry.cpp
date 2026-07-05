#include<bits/stdc++.h>
#define faster ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
#define int long long
using namespace std;
const int N=1e5+5,M=2005;
struct Edge
{
    int v,nxt;
}edge[2*N];
int _k,head[N],lg2[N];
int testid,du[N],n,m,deep[N],fath[N][20];
vector<int> prd[M];
bool operator==(vector<int> &a,vector<int> &b)
{
    if(a.size()!=b.size())return 0;
    for(int i=0;i<a.size();i++)
    {
        if(!(prd[a[i]]==prd[b[i]]))return 0;
    }
    return 1;
}
bool operator<(vector<int> &a,vector<int> &b)
{
    for(int i=0;i<min(a.size(),b.size());i++)
    {
        if(!(prd[a[i]]==prd[b[i]]))return prd[a[i]]<prd[b[i]];
    }
    return a.size()<b.size();
}
void add(int u,int v)
{
    du[u]++;
    _k++;
    edge[_k].v=v;
    edge[_k].nxt=head[u];
    head[u]=_k;
}
void dfs(int u,int fa)
{
    deep[u]=deep[fa]+1;
    fath[u][0]=fa;
    for(int i=1;i<=18;i++)
    {
        fath[u][i]=fath[fath[u][i-1]][i-1];
    }
    for(int it=head[u];it;it=edge[it].nxt)
    {
        int v=edge[it].v;
        if(v==fa)continue;
        dfs(v,u);
    }
}
int lca(int x,int y)
{
    if(deep[x]<deep[y])swap(x,y);
    while(deep[x]-deep[y])
    {
        x=fath[x][lg2[deep[x]-deep[y]]];
    }
    if(x==y)return x;
    for(int i=18;i>=0;i--)
    {
        if(fath[x][i]!=fath[y][i])
        {
            x=fath[x][i];
            y=fath[y][i];
        }
    }
    return fath[x][0];
}
void indus(int u,int fa)
{
    for(int it=head[u];it;it=edge[it].nxt)
    {
        int v=edge[it].v;
        if(v==fa)continue;
        indus(v,u);
        prd[u].push_back(v);
    }
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    faster;
    cin >> testid;
    cin  >> n;
    int u,v;
    for(int i=2;i<=n;i++)lg2[i]=lg2[i>>1]+1;
    for(int i=1;i<n;i++)
    {
        cin >> u >> v;
        add(u,v);
        add(v,u);
    }
    dfs(1,0);
    int s,t,ox,oy,r;
    cin >> m;
    for(int i=1;i<=m;i++)
    {
        cin >> s >> t>> ox >> oy >> r;
        if(testid==2)
        {
            if(ox==1&&oy==1)
            {
                cout << deep[s]+deep[t]-2*deep[lca(s,t)]+1 <<'\n';
            }
            else if(ox==0&&oy==0)
            {
                cout << bool(s==t) <<'\n';
            }
            else
            {
                cout << 1 <<'\n';
            }
        }
        else if(testid==5||testid==6||testid==7||testid==8)
        {
            int ans=1;
            for(int j=1;j<=n;j++)
            {
                prd[j].clear();
            }
            indus(s,0);
            for(int j=1;j<=n;j++)
            {
                if(j==t)continue;
                if(prd[t]<prd[j])ans++;
            }
            cout << bool(ans<=r) <<'\n';
        }
    }
    return 0;
}