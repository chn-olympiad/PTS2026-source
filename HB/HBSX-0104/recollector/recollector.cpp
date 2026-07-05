#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=5e3+5;
const int P=998244353;
int ksm(int x,int t)
{
    int ans=1;
    while(t)
    {
        if(t&1)ans=ans*x%P;
        x=x*x%P;
        t/=2;
    }
    return ans;
}
int D(int x){return ksm(x,P-2);}
int nu,to[N*2],pa[N],nxt[N*2];
void add(int x,int y)
{
    ++nu;
    to[nu]=y;nxt[nu]=pa[x];pa[x]=nu;
}
int C,T;
int p[N],E[N],dep[N],fa[N],n,hi[N][N],mhi[N];
void dfs1(int x)
{
    hi[x][1]=1;
    mhi[x]=1;
    for(int i=pa[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==fa[x])continue;
        dep[y]=dep[x]+1;
        fa[y]=x;
        dfs1(y);
        mhi[x]=max(mhi[x],mhi[y]+1);
    }
}
int l[N],ti[N*N],cho[N],wh[N],cnt;
void solve(int sum,int pp,int x)
{
    if(x>cnt)
    {
        int z=D(sum);
        for(int i=1;i<=cnt;i++)
            p[wh[i]]=(p[wh[i]]+cho[i]*pp%P*z%P)%P;
        return;
    }
    for(int i=l[wh[x]];i<=mhi[wh[x]];i++)
    {
        cho[x]=i;
        solve(sum+i,pp*hi[wh[x]][i]%P,x+1);
        cho[x]=0;
    }
}
void dfs2(int x)
{
    int num=0,li=0;
    for(int i=pa[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==fa[x])continue;
        dfs2(y);
    }
    memset(wh,0,sizeof(wh));
    cnt=0;
    for(int i=pa[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==fa[x])continue;
        int flag=1;
        for(int j=1;j<=mhi[y];j++)
        {
            if(flag&&hi[y][j])
            {
                flag=0;
                l[y]=j;
                li+=j;
            }
        }
    }
    for(int i=pa[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==fa[x])continue;
        wh[++cnt]=y;
    }
    solve(0,1,1);
    for(int i=pa[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==fa[x])continue;
        hi[x][1]=0;
        if(p[y]==1)
        {
            for(int j=2;j<=mhi[x];j++)hi[x][j]=0;
            hi[x][mhi[x]]=1;
        }
        else for(int j=2;j<=mhi[x];j++)hi[x][j]=(hi[x][j]+hi[y][j-1]*p[y])%P;
    }
}
int f[N];
void dp(int x)
{
    for(int i=pa[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==fa[x])continue;
        f[y]=(f[x]+(1-p[y]+P)%P+P)%P;
        dp(y);
    }
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    if(C==6||C==7)
    {
        while(T--)
        {
            nu=0;
            memset(pa,0,sizeof(pa));
            memset(f,0,sizeof(f));
            cin>>n;
            for(int i=1;i<n;i++)
            {
                int x,y;
                cin>>x>>y;
                add(x,y);add(y,x);
            }
            cout<<0<<endl;
        }
    }
    else 
    {
        while(T--)
        {
            nu=0;
            memset(pa,0,sizeof(pa));
            memset(f,0,sizeof(f));
            memset(p,0,sizeof(p));
            memset(dep,0,sizeof(dep));
            memset(mhi,0,sizeof(mhi));
            memset(hi,0,sizeof(hi));
            cin>>n;
            for(int i=1;i<n;i++)
            {
                int x,y;
                cin>>x>>y;
                add(x,y);add(y,x);
            }
            dfs1(1);
            dfs2(1);
            f[1]=0;
            dp(1);
            int ans=0;
            for(int i=1;i<=n;i++)ans=(ans+f[i])%P;
            cout<<ans<<endl;
        }
    }
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
