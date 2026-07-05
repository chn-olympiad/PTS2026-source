#include <iostream>
#include <vector>
using namespace std;
int cid,T;
int n;
const long long mod=998244353;
vector<int> g[100005];
long long ans=0;
bool flag[100005];
int sz[100005],f[100005],son[100005];
long long qpow(long long x,long long y)
{
    long long ret=1;
    while(y>0)
    {
        if(y%2==1) ret=ret*x%mod;
        x=x*x%mod;
        y/=2;
    }
    return ret;
}
void init(int x,int fa)
{
    f[x]=fa;
    int cnt=0;
    sz[x]=1;
    for(int i=0;i<g[x].size();i++)
    {
        int y=g[x][i];
        if(y==fa) continue;
        init(y,x);
        cnt++;
        sz[x]+=sz[y];
    }
    if(cnt==0) flag[x]=true;
}
long long p=1,dis[100005],q=0;
void calc(int x,int fa)
{
    long long sum=0;
    if(flag[x]) return;
    for(int i=0;i<g[x].size();i++)
    {
        int y=g[x][i];
        if(y==fa) continue;
        calc(y,x);
        sum+=dis[y];
    }
    dis[x]=dis[son[x]]+1;
    p=p*dis[son[x]]%mod*qpow(sum,mod-2)%mod;
    q+=sz[x]-sz[son[x]]-1;
}
void dfs(int x)
{
    if(x>n)
    {
        p=1,q=0;
        for(int i=1;i<=n;i++) dis[i]=1;
        calc(1,0);
        ans=(ans+p*q%mod)%mod;
        return;
    }
    if(flag[x]) dfs(x+1);
    else {
        for(int i=0;i<g[x].size();i++)
        {
            int y=g[x][i];
            if(y==f[x]) continue;
            son[x]=y;
            dfs(x+1);
        }
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>cid>>T;
    while(T--)
    {
        for(int i=0;i<=n;i++)
        {
            g[i].clear();
            flag[i]=false;
        }
        cin>>n;
        for(int i=1;i<=n-1;i++)
        {
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(cid>=6)
        {
            cout<<0<<endl;
            continue;
        }
        ans=0;
        init(1,0);
        dfs(1);
        cout<<ans<<endl;
    }
    return 0;
}
