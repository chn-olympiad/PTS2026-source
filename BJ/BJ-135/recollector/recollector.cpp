#include<bits/stdc++.h>
#define faster ios::sync_with_stdio(0),cin.tie(0),cout.tie(0) 
#define int long long
using namespace std;
const int N=5e3+5,mod=998244353;
struct Edge
{
    int v,nxt;
}edge[2*N];
int _k,head[N];
int T,c,dp[N][N],pf[N][N],sz[N],n,deep[N];
int p[2][N],f[2][N],pre_f[N][N],pre_p[N][N],p_sum[N],f_sum[N],pre_sz[N],iv[N];
void add(int u,int v)
{
    _k++;
    edge[_k].v=v;
    edge[_k].nxt=head[u];
    head[u]=_k;
}
void clear()
{
    for(int i=1;i<=n;i++)head[i]=0;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)dp[i][j]=pf[i][j]=0;
    _k=0;
}
int fp(int x,int k)
{
    int ret=1;
    while(k)
    {
        if(k&1)ret=ret*x%mod;
        x=x*x%mod;
        k>>=1;
    }
    return ret;
}
int inv(int x)
{
    return fp(x,mod-2);
}
void init(int pos,int mx)
{
    for(int i=0;i<=mx;i++)f[pos][i]=p[pos][i]=0;
}
void dfs(int u,int fa)
{
    int cnt=0;
    vector<int> sons;
    sz[u]=0;deep[u]=1;
    sons.push_back(0);
    for(int it=head[u];it;it=edge[it].nxt)
    {
        int v=edge[it].v;
        if(v==fa)continue;
        dfs(v,u);
        deep[u]=max(deep[v]+1,deep[u]);
        cnt++;
        sons.push_back(v);
    }
    if(cnt==0)
    {
        dp[u][1]=0;
        pf[u][1]=1;
    }
    else
    {
        int now=1,pre=0;
        init(1,sz[u]);init(0,sz[u]);
        p[now][0]=1;
        pre_sz[0]=0;
        pre_p[0][0]=1;pre_f[0][0]=0;
        for(int i=1;i<=cnt;i++)
        {
            int v=sons[i];
            swap(now,pre);
            sz[u]+=sz[v];
            init(now,sz[u]);
            for(int j=1;j<=deep[v];j++)
            {
                for(int k=0;k<=pre_sz[i-1];k++)
                {
                    p[now][j+k]+=p[pre][k]*pf[v][j];
                    p[now][j+k]%=mod;
                    f[now][j+k]+=f[pre][k]*pf[v][j]+dp[v][j]*p[pre][k];
                    f[now][j+k]%=mod;
                }
            }
            pre_sz[i]=sz[u];
            for(int j=0;j<=sz[u];j++)
            {
                pre_f[i][j]=f[now][j];
                pre_p[i][j]=p[now][j];
            }
        }
        init(1,sz[u]);init(0,sz[u]);
        sz[u]=0;
        p[now][0]=1;
        for(int i=cnt;i>=1;i--)
        {
            int v=sons[i];
            int tot_sz=pre_sz[i-1]+sz[u];
            for(int j=0;j<=tot_sz;j++)p_sum[j]=f_sum[j]=0;
            for(int j=0;j<=pre_sz[i-1];j++)
            {
                for(int k=0;k<=sz[u];k++)
                {
                    p_sum[j+k]+=pre_p[i-1][j]*p[now][k];
                    p_sum[j+k]%=mod;
                    f_sum[j+k]+=pre_p[i-1][j]*f[now][k]+pre_f[i-1][j]*p[now][k];
                    f_sum[j+k]%=mod;
                }
            }
            for(int sum=0;sum<=tot_sz;sum++)
            {
                for(int len=1;len<=deep[v];len++)
                {
                    int p0=len*iv[len+sum]%mod,p1=pf[v][len]*p0%mod,p2=p1*p_sum[sum]%mod;
                    pf[u][len+1]+=p2;
                    dp[u][len+1]+=p1*f_sum[sum]+(p0*dp[v][len]+p1*tot_sz)%mod*p_sum[sum];
                    dp[u][len+1]%=mod;
                }
            }

            swap(now,pre);
            sz[u]+=sz[v];
            init(now,sz[u]);
            for(int j=1;j<=deep[v];j++)
            {
                for(int k=0;k<=sz[u]-sz[v];k++)
                {
                    p[now][j+k]+=p[pre][k]*pf[v][j];
                    p[now][j+k]%=mod;
                    f[now][j+k]+=f[pre][k]*pf[v][j]+dp[v][j]*p[pre][k];
                    f[now][j+k]%=mod;
                }
            }
        }
        for(int i=1;i<=deep[u];i++)
        {
            pf[u][i]%=mod;
        }
    }
    sz[u]++;
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    faster;
    cin >> c >> T;
    while(T--)
    {
        cin >> n;
        int u,v;
        for(int i=1;i<=n;i++)iv[i]=inv(i);
        for(int i=1;i<n;i++)
        {
            cin >> u >> v;
            add(u,v);
            add(v,u);
        }
        dfs(1,0);
        int ans=0;
        for(int i=1;i<=n;i++)
        {
            ans=(ans+dp[1][i])%mod;
        }
        cout << ans <<'\n';
        clear();
    }
    return 0;
}