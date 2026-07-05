#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+10;
const int mod=998244353;
int c,t,n,dp[N][N],s[N],inv[N],p[N],g[21][N],f[N],len[21],nw;
vector<int>edge[N],vec[N],us[N*4];
int qpow(int a,int b)
{
    int s=1,base=a;
    while(b!=0)
    {
        if(b&1==1)
        {
            s*=base;
            s%=mod;
        }
        base*=base;
        base%=mod;
        b>>=1;
    }
    return s;
}
int lson(int l,int r)
{
    return (l+r)/2;
}
int rson(int l,int r)
{
    return (l+r)/2+1;
}
void add(int l,int r,int x,int l1,int r1,int val)
{
    if(l1>r1)
    return;
    if(l>=l1&&r<=r1)
    {
        us[x].push_back(val);
        return;
    }
    if(lson(l,r)>=l1)
    add(l,lson(l,r),x*2,l1,r1,val);
    if(rson(l,r)<=r1)
    add(rson(l,r),r,x*2+1,l1,r1,val);
    return;
}
void merge(int l,int r,int x,int deep)
{
    len[deep]=len[deep-1];
    for(int i=0;i<=len[deep];i++)
    {
        g[deep][i]=g[deep-1][i];
    }
    for(int j=0;j<us[x].size();j++)
    {
        int to=us[x][j];
        for(int k=0;k<=len[deep];k++)
        {
            f[k]=g[deep][k];
        }
        for(int k=0;k<=len[deep]+s[to];k++)
        {
            g[deep][k]=0;
        }
        for(int k=0;k<=len[deep];k++)
        {
            for(int l=0;l<=s[to];l++)
            {
                g[deep][k+l]+=f[k]*dp[to][l]%mod;
                g[deep][k+l]%=mod;
            }
        }
        len[deep]+=s[to];
    }
    if(l==r)
    {
        int to=vec[nw][l];
        p[to]=1;
        for(int j=1;j<=s[to];j++)
        {
            for(int k=0;k<=s[nw]-s[to];k++)
            {
                int c=g[deep][k]*dp[to][j]%mod*j%mod*inv[k+j]%mod;
                dp[nw][j+1]+=c;
                dp[nw][j+1]%=mod;
                p[to]-=c;
                p[to]%=mod;
            }
        }
        return;
    }
    merge(l,lson(l,r),x*2,deep+1);
    merge(rson(l,r),r,x*2+1,deep+1);
    return;
}
void dfs(int x,int fa)
{
    s[x]=1;
    vec[x].clear();
    for(int i=0;i<edge[x].size();i++)
    {
        int to=edge[x][i];
        if(to==fa)
        continue;
        dfs(to,x);
        vec[x].push_back(to);
        s[x]+=s[to];
    }
    if(s[x]==1)
    {
        dp[x][1]=1;
        return;
    }
    int upp=(int)vec[x].size()-1;
    for(int i=0;i<upp*4+10;i++)
    {
        us[i].clear();
    }
    for(int i=0;i<vec[x].size();i++)
    {
        add(0,upp,1,0,i-1,vec[x][i]);
        add(0,upp,1,i+1,upp,vec[x][i]);
    }
    len[0]=1;
    g[0][0]=1;
    nw=x;
    merge(0,upp,1,1);
    return;
}
void dfs2(int x,int fa)
{
    for(int i=0;i<edge[x].size();i++)
    {
        int to=edge[x][i];
        if(to==fa)
        continue;
        p[to]+=p[x];
        p[to]%=mod;
        dfs2(to,x);
    }
    return;
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        memset(dp,0,sizeof(dp));
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            inv[i]=qpow(i,mod-2);
        }
        for(int i=1;i<=n;i++)
        {
            edge[i].clear();
        }
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            edge[u].push_back(v);
            edge[v].push_back(u);
        } 
        dfs(1,0);
        dfs2(1,0);
        int s=0;
        for(int i=1;i<=n;i++)
        {
            s+=p[i];
            s%=mod;
        }
        s+=mod;
        s%=mod;
        cout<<s<<'\n';
    }
    return 0;
}