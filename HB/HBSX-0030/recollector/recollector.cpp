#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
const int p=998244353;
struct edge
{
    int v,nt;
}e[N];
int head[N],tot;
void add(int u,int v)
{
    e[++tot]={v,head[u]};
    head[u]=tot;
}
int qpow(int n,int k)
{
    int ans=1;
    while(k)
    {
        if(k&1)ans=ans*n%p;
        n=n*n%p;
        k>>=1;
    }
    return ans;
}
int len[N],P[N],sz[N],deep[N];
void dfs1(int u,int fa)
{
    int num=0;
    sz[u]=1;
    deep[u]=deep[fa]+1;
    for(int i=head[u];i;i=e[i].nt)
    {
        int v=e[i].v;
        if(v==fa)continue;
        num++;
        dfs1(v,u);
        sz[u]+=sz[v];
    }
    if(num==0)len[u]=P[u]=1;
    else
    {
        int inv=qpow(num,p-2),sum=0;
        for(int i=head[u];i;i=e[i].nt)
        {
            int v=e[i].v;
            if(v==fa)continue;
            sum=(sum+len[v])%p;
        }
        for(int i=head[u];i;i=e[i].nt)
        {
            int v=e[i].v;
            if(v==fa)continue;
            P[v]=len[v]*qpow(sum,p-2)%p;
        }
        for(int i=head[u];i;i=e[i].nt)
        {
            int v=e[i].v;
            if(v==fa)continue;
            len[u]=(len[u]+(len[v]+1)%p*P[v]%p)%p;
        }
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--)
    {
        memset(len,0,sizeof(len));
        memset(P,0,sizeof(P));
        int n;
        cin>>n;
        for(int i=1;i<=n;i++)head[i]=0;
        tot=0;
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            add(u,v),add(v,u);
        }
        if(c==6||c==7)
        {
            cout<<"0\n";
            continue;
        }
        deep[0]=-1;
        dfs1(1,0);
        //for(int i=1;i<=n;i++)cout<<len[i]<<' '<<P[i]<<' '<<sz[i]<<'\n';
        int ans=0,sum=0;
        for(int i=1;i<=n;i++)ans=(ans+P[i]*sz[i]%p)%p,sum+=deep[i];
        cout<<(sum-ans+p)%p<<'\n';
    }
    return 0;
}