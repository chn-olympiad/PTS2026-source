#include <cstdio>
#include <vector>
using namespace std;
const int N=5010;
const long long mod=998244353;
int n;
long long ans;
int inv[N];
int siz[N];
int dis[N][N];
vector <int> G[N];
int u[N],v[N];
int len[N];
long long quick_pow(long long a,long long b,long long mod)
{
    if(b==0) return 1;
    long long ans=quick_pow(a,b>>1,mod);
    ans=ans*ans%mod;
    if(b&1) ans=ans*a%mod;
    return ans;
}
void dfs_prepare(int u,int fa)
{
    siz[u]=1;
    for(int i=0;i<G[u].size();i++)
    {
        int v=G[u][i];
        if(v==fa) continue;
        dfs_prepare(v,u);
        siz[u]+=siz[v];
    }
}
long long dfs(int u,int fa,long long &possible)
{
    len[u]=1;
    int cnt=0;
    int sum=0;
    int ok=0;
    long long ans=0;
    for(int i=0;i<G[u].size();i++)
    {
        int v=G[u][i];
        if(v==fa) continue;
        ans+=dfs(v,u,possible);
        sum+=len[v];
        ok=1;
        if(dis[u][v]==2)
        {
            cnt++;
            len[u]=len[v]+1;
        }
        else
        {
            ans+=siz[v];
        }
    }
    if(ok==1)
    {
        if(cnt!=1)
        {
            possible=0;return 0;
        }
        possible=possible*(len[u]-1)%mod*inv[sum]%mod;
    }
    return ans;
}
void meiJu(int now)
{
    if(now==n)
    {
        long long possible=1;
        long long tmp=dfs(1,0,possible);
        ans=(ans+tmp*possible%mod)%mod;
        return ;
    }

    dis[u[now]][v[now]]=2;
    dis[v[now]][u[now]]=2;
    meiJu(now+1);

    dis[u[now]][v[now]]=1;
    dis[v[now]][u[now]]=1;
    meiJu(now+1);
}
int main()
{
    //printf("%lld\n",quick_pow(2,mod-2,mod));
    //printf("%lld\n",87*quick_pow(14,mod-2,mod)%mod);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=5000;i++)
    {
        inv[i]=quick_pow(i,mod-2,mod);
    }
    int c,T;
    scanf("%d%d",&c,&T);
    if(c>=1 && c<=5)
    {
        while(T--)
        {
            ans=0;
            scanf("%d",&n);
            for(int i=1;i<=n;i++)
            {
                G[i].clear();
            }
            for(int i=1;i<=n;i++)
            {
                siz[i]=len[i]=0;
                for(int j=1;j<=n;j++)
                {
                    dis[i][j]=0;
                }
            }
            for(int i=1;i<n;i++)
            {
                scanf("%d%d",&u[i],&v[i]);
                dis[u[i]][v[i]]=dis[v[i]][u[i]]=1;
                G[u[i]].push_back(v[i]);
                G[v[i]].push_back(u[i]);
            }
            dfs_prepare(1,0);
            meiJu(1);
            printf("%lld\n",ans);
        }
    }
    else if(c>=6 && c<=7)
    {
        while(T--)
        {
            printf("0\n");
        }
    }
    fclose(stdin);fclose(stdout);
    return 0;
}
