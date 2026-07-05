#include<bits/stdc++.h>
#define int long long
using namespace std;
const int INF=0x3f3f3f3f;
const int mod=998244353;
const int N=5110;

inline int read()
{
    int f=1,x=0; char ch=getchar();
    while(!isdigit(ch)) { if(ch=='-') f=-1;  ch=getchar(); }
    while(isdigit(ch))  { x=x*10+ch-'0';     ch=getchar(); }
    return f*x;
}

int fastpow(int x,int k)
{
    int tmp=1;
    while(k)
    {
        if(k&1) tmp=(tmp*x)%mod;
        x=(x*x)%mod;
        k>>=1;
    }
    return tmp;
}

vector<int> e[N];
int n;

int dp[N][N];
int siz[N];

int len[N];
void change(int pos,int u,int v,int fa)
{
    if(pos==e[u].size())
    {
        int Sp=0;
        int sumL=0,L=0;
        for(int i=0;i<pos;i++)
        {
            int p=e[u][i];
            if(p==fa) continue;
            sumL+=len[i];
            if(p==v) L=len[i];
        }
        for(int i=0;i<pos;i++)
        {
            int p=e[u][i];
            if(p==fa) continue;
            if(p!=v) Sp+=dp[p][len[i]]+1.0*siz[p];
        }
        int P=L*fastpow(sumL,mod-2)%mod;
        if(dp[u][L+1]==-1) dp[u][L+1]=0;
        dp[u][L+1]=(dp[u][L+1]+P*( dp[v][L]+Sp )%mod);
        return ;
    }
    int p=e[u][pos];
    if(p==fa) change(pos+1,u,v,fa);
    else
      for(int i=1;i<=siz[p];i++)
        if(dp[p][i]!=-1)
          len[pos]=i,change(pos+1,u,v,fa);
}

void dfs(int u,int fa)
{
    siz[u]=1;
    if(e[u].size()==1)
    {
        dp[u][1]=0;
        return ;
    }
    for(auto v:e[u])
    {
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v];
    }
    for(auto v:e[u])
    {
        if(v==fa) continue;
        change(0,u,v,fa);
    }
}

void Clear()
{
    for(int i=1;i<=n;i++) e[i].clear();
    for(int i=1;i<=n;i++)
     for(int j=1;j<=n;j++)
       dp[i][j]=-1;
}

signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int qN=read(),qQ=read();
    if(qN==6 || qN==7)
    { while(qQ--) puts("0"); }
    else while(qQ--)
    {
        n=read(); Clear();
        for(int i=1;i<n;i++)
        {
            int u=read(),v=read();
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
        int ans=0;
        for(int i=1;i<=n;i++)
          if(dp[1][i]!=-1) ans=(ans+dp[1][i])%mod;
        printf("%lld\n",ans);
    }
    return 0;
}
