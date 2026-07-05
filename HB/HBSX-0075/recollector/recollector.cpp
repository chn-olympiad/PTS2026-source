#include<bits/stdc++.h>
using namespace std;
const int N=5005;
const int MOD=998244353;
typedef long long ll;
ll mypow(ll a,ll b)
{
    if(b==0)return 1;
    ll mi=mypow(a,b>>1);
    mi=mi*mi%MOD;
    if(b&1)mi=mi*a%MOD;
    return mi;
}
struct T
{
    int  ne,to;
}e[2*N];
int he[N],idx,son[N],f[N],fat[N],sz[N],n;
void add(int x,int y)
{
    e[++idx].ne=he[x];
    e[idx].to=y;
    he[x]=idx;
}
ll sum;
void dfs1(int x,int fa)
{
    fat[x]=fa;sz[x]=1;
    for(int i=he[x];i;i=e[i].ne)
    {
        int y=e[i].to;
        if(y==fa)continue;
        dfs1(y,x);
        sz[x]+=sz[y];
    }
}
ll get(int x,int fa)
{
    ll t=1,s=0;f[x]=1;
    for(int i=he[x];i;i=e[i].ne)
    {
        int y=e[i].to;
        if(y==fa)continue;
        t=t*get(y,x)%MOD;
        if(son[x]==y)f[x]=f[y]+1;
        s+=f[y];
    }
    if(son[x])t=t*f[son[x]]%MOD*mypow(s,MOD-2)%MOD;
    return t;
}
ll run(int x,int fa)
{
    ll cnt=0;
    for(int i=he[x];i;i=e[i].ne)
    {
        int y=e[i].to;
        if(y==fa)continue;
        if(son[x]!=y)cnt+=sz[y];
        cnt+=run(y,x);
    }
    return cnt%MOD;
}
void dfs2(int x)
{
    if(x==n+1)
    {
        ll t=get(1,0);
        //cout<<t<<' '<<run(1,0)<<'\n';
        //for(int i=1;i<=n;i++)cout<<son[i]<<' ';
        //cout<<": "<<run(1,0)<<'\n';
        sum+=t*run(1,0)%MOD;
        sum%=MOD;
        return;
    }
    bool flag=0;
    for(int i=he[x];i;i=e[i].ne)
    {
        int y=e[i].to;
        if(y==fat[x])continue;
        son[x]=y;
        dfs2(x+1);
        flag=1;
    }
    if(!flag)dfs2(x+1);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--)
    {
        int flag=1;
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            he[i]=0;
            son[i]=0;
        }
        idx=0;
        for(int i=1;i<n;i++)
        {
            int x,y;
            cin>>x>>y;
            add(x,y);
            add(y,x);
            if(x!=i||y!=i+1)flag=0;
        }
        if(flag)
        {
            cout<<0<<'\n';
            continue;
        }
        sum=0;
        dfs1(1,0);
        dfs2(1);
        cout<<sum<<'\n';
    }
    return 0;
}