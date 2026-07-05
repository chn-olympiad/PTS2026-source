#include<bits/stdc++.h>
#define int long long 
const int N=100000;
using namespace std;
int c,n,m,s,t,flag,maxx,flag1,R;
vector <int > q[N+5],p[N+5];
set <int > pq[N+5];
int pa[N+5][25];
int dep[N+5],dis[N+5],rk[N+5],st[N+5],f[N+5];
void dfs(int x,int fa)
{
    f[x]=fa;dep[x]=0;
    for(int i=0;i<q[x].size();i++)
    {
        int y=q[x][i];
        if(y==fa) continue;
        dfs(y,x);
        dep[x]=max(dep[x],dep[y]+1);
    }maxx=max(maxx,dep[x]);
    p[dep[x]].push_back(x);
}
void dfs1(int x,int fa)
{
    f[x]=fa;pa[x][0]=fa;dis[x]=dis[fa]+1;
    for(int i=1;i<=20;i++)
        pa[x][i]=pa[pa[x][i-1]][i-1];
    for(int i=0;i<q[x].size();i++)
    {
        int y=q[x][i];
        if(y==fa) continue;
        dfs1(y,x);
    }
}
int LCA(int x,int y)
{
    if(dis[x]>dis[y]) swap(x,y);
    for(int i=20;i>=0;i--)
        if(dis[pa[y][i]]>=dis[x])
            y=pa[y][i];
    if(x==y) return x;
    for(int i=20;i>=0;i--)
        if(pa[x][i]!=pa[y][i])
            x=pa[x][i],y=pa[y][i];
    return pa[x][0];
}
int cmp(int x,int y)
{
    if(x==y) return 0;
    for(auto it=pq[x].begin(),it1=pq[y].begin();it!=pq[x].end()&&it1!=pq[y].end();it=next(it),it1=next(it1))
    {
        if(*it>*it1) return 1;
        if(*it<*it1) return 0;
    }
    return pq[x].size()>pq[y].size();
}
void clear()
{
    for(int i=1;i<=n;i++)
        pq[i].clear();
}
void solve()
{
    int fk=0;
    for(int i=1;i<=n;i++) if(q[i].size()==n-1) fk=i;
    for(int i=1;i<=m;i++)
    {
        cin>>s>>t>>flag>>flag1>>R;int tp=0,num=0,lca=LCA(s,t),pres=s,pret=t;
        while(s!=lca) st[++tp]=s,s=f[s];
        while(t!=lca) st[++tp]=t,t=f[t];st[++tp]=lca;s=pres,t=pret;
        for(int l=1;l<=tp;l++)
            for(int r=1;r<=tp;r++)
            {
                int x=st[l],y=st[r];
                if((!flag)&&x!=s) continue;
                if((!flag1)&&y!=t) continue ;
                if(R==1) num+=(x==y);
                else if(R==2) if(x==fk) num++;
                              else num+=(y==fk)+(y==x);
                else num++;
            }
        cout<<num<<"\n";
    }
}
void solve1()
{
    for(int i=1;i<=m;i++)
    {
        cin>>s>>t>>flag>>flag1>>R;
        if(!flag&&!flag1) cout<<(s==t)<<"\n";
        else if(!flag||!flag1) cout<<"1\n";
        else {int lca=LCA(s,t);cout<<dis[s]+dis[t]-dis[lca]*2+1<<"\n";} 
    }
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        int x,y;
        cin>>x>>y;
        q[x].push_back(y);
        q[y].push_back(x);
    }cin>>m;dfs1(1,1);
    if(c==1) {solve();return 0;}
    if(c==2) {solve1();return 0;}
    for(int i=1;i<=m;i++)
    {
        maxx=0;int num=n,flagg=0,ans=0;
        cin>>s>>t>>flag>>flag1>>R;
        dfs(s,0);
        for(int j=0;j<=maxx;j++)
        {
            num-=p[j].size();int tp=0;
            for(int x=0;x<p[j].size();x++)
            {
                if(flagg) break;
                st[++tp]=p[j][x];
            }
            for(int i=1;i<=tp;i++)
            {
                if(flagg) break;
                int u=1;
                for(int j=1;j<=tp;j++) u+=cmp(st[i],st[j]);
                rk[st[i]]=num+u;u=f[st[i]];
                if(st[i]==t)
                {
                    flagg=1;
                    ans=(rk[st[i]]<=R);
                    break;
                }
                while(u) pq[u].insert(-rk[st[i]]),u=f[u];
            }p[j].clear();
        }cout<<ans<<"\n";clear();
    }
}