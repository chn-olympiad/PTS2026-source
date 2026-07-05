#include<bits/stdc++.h>
#define N 100010
using namespace std;
int c;
int n,m;
vector<int>G[N];
int dep[N],siz[N],tsiz[N];
void dfs(int u,int f)
{
    siz[u]=1;
    dep[u]=dep[f]+1;
    for(int i=0;i<G[u].size();i++)
    {
        int v=G[u][i];
        if(v==f) continue;
        dfs(v,u);
        siz[u]+=siz[v];
    }
}
struct A
{
    int s,t,Ox,Oy,r;
    int id;
    friend bool operator < (const A &a,const A &b)
    {
        return a.s<b.s;
    }
}Q[N];
bool exist[N];
int Ans[N];
bool cmp(int x,int y){return x>y;}
int f(int b)
{
    int tmp=lower_bound(tsiz+1,tsiz+1+n,siz[b])-tsiz;
    return tmp;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;
    cin>>n;
    for(int i=1;i<=n-1;i++)
    {
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    cin>>m;
    for(int i=1;i<=m;i++)
    {
        cin>>Q[i].s>>Q[i].t>>Q[i].Ox>>Q[i].Oy>>Q[i].r;
        Q[i].id=i;
        exist[Q[i].s]=true;
    }
    sort(Q+1,Q+1+m);
    int cnt=1;
    for(int i=1;i<=n;i++)
    {
        if(exist[i])
        {
            memset(dep,0,sizeof(dep));
            memset(siz,0,sizeof(siz));
            dfs(i,0);
            for(int i=1;i<=n;i++) tsiz[i]=siz[i];
            sort(tsiz+1,tsiz+1+n,cmp);
            while(Q[cnt].s==i)
            {
                if(f(Q[cnt].t)<=Q[cnt].r) Ans[Q[cnt].id]=1;
                else Ans[Q[cnt].id]=0;
                cnt++;
            }
        }
    }
    for(int i=1;i<=m;i++)
        cout<<Ans[i]<<"\n";
    return 0;
}
