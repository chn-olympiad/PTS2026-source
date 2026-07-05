#include<iostream>
#include<algorithm>
#include<vector>
#define int long long
using namespace std;
int c,t,n;
const int nr=5010,mod=998244353;
vector<int>v[nr];
int inv[nr],sz[nr];
int f[nr][nr],g[nr][nr],g2[nr],maxn[nr],minn[nr],sum,ans;
int power(int x,int y=mod-2)
{
    int mul=1;
    while(y)
    {
        if(y&1)mul=mul*x%mod;
        x=x*x%mod,y>>=1;
    }
    return mul;
}
void dfs(int x,int last)
{
    int s=0,mins=0;
    g[x][0]=1,sz[x]=1;
    int cnt=0;
    for(auto y:v[x])
        if(y!=last)
        {
            cnt++;
            dfs(y,x);
            for(int i=s;i>=0;i--)
            {
                for(int j=1;j<=maxn[y]-minn[y];j++)
                    (g[x][i+j]+=g[x][i]*f[y][j])%=mod;
                g[x][i]=g[x][i]*f[y][0]%mod;
            }
            sz[x]+=sz[y];
            s+=maxn[y]-minn[y];
            mins+=minn[y];
            maxn[x]=max(maxn[x],maxn[y]+1);
            minn[x]=min(minn[x],minn[y]+1);
        }
    if(x!=1)sum+=sz[x];
    if(!cnt)f[x][0]=1,maxn[x]=minn[x]=1;
    for(auto y:v[x])
        if(y!=last)
        {
            int ninv=power(f[y][0]);
            for(int i=0;i<=s;i++)g2[i]=g[x][i];
            for(int i=0;i<=s-(maxn[y]-minn[y]);i++)
            {
                g2[i]=g2[i]*ninv%mod;
                for(int j=1;j<=maxn[y]-minn[y];j++)
                {
                    g2[i+j]-=g2[i]*f[y][j]%mod;
                    if(g2[i+j]<0)g2[i+j]+=mod;
                }
            }
            for(int i=0;i<=maxn[y]-minn[y];i++)
            {
                int now=f[y][i]*(i+minn[y])%mod;
                for(int j=0;j<=s-(maxn[y]-minn[y]);j++)
                {
                    int np=now*g2[j]%mod*inv[i+j+mins]%mod;
                    f[x][i+minn[y]-minn[x]+1]+=np;
                    if(f[x][i+minn[y]-minn[x]+1]>=mod)f[x][i+minn[y]-minn[x]+1]-=mod;
                    (ans+=np*sz[y])%=mod;
                }
            }
        }
    /*cout<<x<<": \n";
    cout<<maxn[x]<<", "<<minn[x]<<'\n';
    for(int i=0;i<=maxn[x]-minn[x];i++)cout<<f[x][i]<<" ";cout<<'\n';*/
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--)
    {
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            v[i].clear();
            inv[i]=power(i);
        }
        for(int i=1;i<n;i++)
        {
            int x,y;
            cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        for(int i=1;i<=n;i++)
        {
            maxn[i]=0,minn[i]=1e9;
            for(int j=0;j<=n;j++)f[i][j]=g[i][j]=0;
        }
        ans=sum=0;
        dfs(1,0);
        ans=sum-ans;
        if(ans<0)ans+=mod;
        cout<<ans<<'\n';
    }
    return 0;
}
