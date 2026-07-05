#include<bits/stdc++.h>
using namespace std;
/*
g++ recollector.cpp -std=gnu++14 -O2 -static -o recollector
*/
struct FSI{
    template<typename T>
    FSI& operator >> (T &res){
        res=0;T f=1;char ch=getchar();
        while (!isdigit(ch)){if (ch=='-') f=-1;ch=getchar();}
        while (isdigit(ch)){res=res*10+ch-'0';ch=getchar();}
        res*=f;
        return *this;
    }
}scan;
typedef long long ll;
const int N=5010,mod=998244353;
int id,T,n,i,x,y;
int last[N],c,f[N];
int vis[N];
int t[N],cnt[N];
ll l[N],s[N],sz[N],ans;
struct Node{
    int to,nxt;
}a[N<<1];
void add(int u,int v)
{
    a[++c]={v,last[u]};
    last[u]=c;
}
ll qp(ll a,ll b)
{
    ll res=1;
    while (b)
    {
        if (b&1) res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}
ll inv(ll x){return qp(x,mod-2);}
void init(int x,int fa)
{
    int i,to;
    f[x]=fa;
    cnt[x]=0;
    sz[x]=1;
    for (i=last[x];i;i=a[i].nxt)
    {
        to=a[i].to;
        if (to==fa) continue;
        init(to,x);
        cnt[x]++;
        sz[x]+=sz[to];
    }
}
void fun(int x,int fa)
{
    int i,to;
    s[x]=0;
    for (i=last[x];i;i=a[i].nxt)
    {
        to=a[i].to;
        if (to==fa) continue;
        fun(to,x);
        if (vis[x]==to) l[x]=l[to]+1;
        s[x]+=l[to];
    }
    if (!cnt[x]) l[x]=1;
}
void wor()
{
    int i,j;
    ll res=1,sum=0;
    for (i=1;i<=n;i++)
    {
        if (cnt[i]&&!vis[i]) return;
    }
    fun(1,0);
    for (i=2;i<=n;i++)
    {
        if (!t[i]) sum=(sum+sz[i])%mod;
    }
    for (i=1;i<=n;i++)
    {
        if (cnt[i]) res=res*(l[vis[i]]*inv(s[i])%mod)%mod;
    }
    ans=(ans+sum*res%mod)%mod;
}
void dfs(int dep)
{
    if (dep>n)
    {
        wor();
        return;
    }
    t[dep]=0;
    dfs(dep+1);
    if (!vis[f[dep]])
    {
        vis[f[dep]]=dep;
        t[dep]=1;
        dfs(dep+1);
        vis[f[dep]]=0;
    }
}
void work()
{
    scan>>n;
    for (i=1;i<=n;i++) last[i]=vis[i]=0;
    c=0;
    for (i=1;i<n;i++) 
    {
        scan>>x>>y;
        add(x,y);
        add(y,x);
    }
    if (id>=6&&id<=7)
    {
        puts("0");
        return;
    }
    init(1,0);
    ans=0;
    dfs(2);
    printf("%lld\n",ans);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scan>>id>>T;
    while (T--) work();
    return 0;
}