#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
const int N=5e3+10,mod=998244353,yg=3;
vector<int>e[N],son[N];
int dp[N][N],dep[N],sum[N],ans[N],dp1[N],r[N][N],w[N],ni[N];
int p[N*4],q[N*4];
struct node
{
    int len;
    vector<int>v;
};
vector<node>n1,n2;
inline void change(int x[],int n)
{
    for(int i=1,j=n>>1;i<n-1;i++)
    {
        if(j<i)swap(x[i],x[j]);
        int k=n>>1;
        while(j>=k)
        {
            j-=k;
            k>>=1;
        }
        j+=k;
    }
}
inline int ksm(int x,int y)
{
    int res=1;
    while(y)
    {
        if(y&1)res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
inline void NTT(int x[],int n,int I)
{
    change(x,n);
    for(int len=2;len<=n;len<<=1)
    {
        int base=ksm(yg,(mod-1)/len);
        if(I)base=ksm(base,mod-2);
        for(int j=0;j<n;j+=len)
        {
            int now=1;
            for(int l=j,r=j+(len>>1);r<j+len;l++,r++)
            {
                int val=now*x[r]%mod;
                x[r]=(x[l]-val+mod)%mod;
                x[l]=(x[l]+val+mod)%mod;
                now=now*base%mod;
            }
        }
    }
    if(I)
    {
        int ni=ksm(n,mod-2);
        for(int i=0;i<n;i++)x[i]=x[i]*ni%mod;
    }
}
inline node mul(const node &x,const node &y)
{
    int n=1<<__lg(x.len+y.len-1)+1;
    for(int i=0;i<n;i++)p[i]=q[i]=0;
    for(int i=0;i<x.len;i++)p[i]=x.v[i];
    for(int i=0;i<y.len;i++)q[i]=y.v[i];
    NTT(p,n,0);
    NTT(q,n,0);
    for(int i=0;i<n;i++)p[i]=p[i]*q[i]%mod;
    NTT(p,n,1);
    node res;
    res.len=x.len+y.len-1;
    for(int i=0;i<res.len;i++)res.v.push_back(p[i]);
    return res;
}
inline void dfs1(int u,int fa,int val)
{
    ans[u]=(ans[u]-val+mod)%mod;
    for(int v:e[u])
    {
        if(v==fa)continue;
        dfs1(v,u,val);
    }
}
inline void dfs(int u,int fa,int tot)
{
    dep[u]=0;
    ans[u]=(ans[u]+tot)%mod;
    for(int v:e[u])
    {
        if(v==fa)continue;
        dfs(v,u,tot+1);
        dep[u]=max(dep[u],dep[v]);
        son[u].push_back(v);
    }
    dep[u]++;
    if(son[u].size()==0)
    {
        dp[u][1]=1;
        return;
    }
    dp[u][0]=1;
    sum[u]=0;
    n1.clear(),n2.clear();
    node s;
    s.len=1;
    s.v.push_back(1);
    n1.push_back(s);
    for(int v:son[u])
    {
        for(int i=0;i<=dep[v]+sum[u];i++)dp1[i]=0;
        for(int i=0;i<=sum[u];i++)
        {
            for(int j=0;j<=dep[v];j++)
            {
                dp1[i+j]=(dp1[i+j]+dp[u][i]*dp[v][j])%mod;
            }
        }
        sum[u]+=dep[v];
        for(int i=0;i<=sum[u];i++)dp[u][i]=dp1[i];
        node x;
        x.len=sum[u]+1;
        for(int i=0;i<=sum[u];i++)x.v.push_back(dp[u][i]);
        n1.push_back(x);
    }
    for(int i=0;i<=sum[u];i++)dp[u][i]=0;
    dp[u][0]=1;
    sum[u]=0;
    n2.push_back(s);
    reverse(son[u].begin(),son[u].end());
    for(int v:son[u])
    {
        for(int i=0;i<=dep[v]+sum[u];i++)dp1[i]=0;
        for(int i=0;i<=sum[u];i++)
        {
            for(int j=0;j<=dep[v];j++)
            {
                dp1[i+j]=(dp1[i+j]+dp[u][i]*dp[v][j])%mod;
            }
        }
        sum[u]+=dep[v];
        for(int i=0;i<=sum[u];i++)dp[u][i]=dp1[i];
        node x;
        x.len=sum[u]+1;
        for(int i=0;i<=sum[u];i++)x.v.push_back(dp[u][i]);
        n2.push_back(x);
    }
    reverse(son[u].begin(),son[u].end());
    reverse(n2.begin(),n2.end());
    int p=sum[u];
    for(int i=0;i<son[u].size();i++)
    {
        int v=son[u][i];
        node f=mul(n1[i],n2[i+1]);
        sum[u]=p-dep[v];
        for(int i=0;i<=sum[u]+dep[v]+1;i++)dp1[i]=0;
        for(int i=0;i<f.len;i++)dp[u][i]=f.v[i];
        for(int i=0;i<=sum[u];i++)
        {
            for(int j=0;j<=dep[v];j++)
            {
                dp1[j+1]=(dp1[j+1]+dp[v][j]*dp[u][i]%mod*ni[i+j]%mod*j)%mod;
            }
        }
        sum[u]+=dep[v]+1;
        int cnt=0;
        for(int i=0;i<=sum[u];i++)dp[u][i]=dp1[i];
        for(int i=0;i<=sum[u];i++)r[u][i]=(r[u][i]+dp[u][i])%mod;
        for(int i=0;i<=sum[u];i++)cnt=(cnt+dp[u][i])%mod,dp[u][i]=0;
        dfs1(v,u,cnt);
    }
    sum[u]=p+1;
    for(int i=1;i<=sum[u];i++)dp[u][i]=r[u][i];
}
inline void run()
{
    memset(dp,0,sizeof(dp));
    memset(r,0,sizeof(r));
    int n;
    cin>>n;
    for(int i=1;i<=n;i++)e[i].clear(),son[i].clear(),ans[i]=sum[i]=dep[i]=0;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,1,0);
    int sum=0;
    for(int i=1;i<=n;i++)sum+=ans[i];
    cout<<sum%mod<<endl;
}
void init()
{
    for(int i=1;i<=5000;i++)ni[i]=ksm(i,mod-2);
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(NULL);cout.tie(NULL);
    init();
    int c,t;
    cin>>c>>t;
    while(t--)run();
    return 0;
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