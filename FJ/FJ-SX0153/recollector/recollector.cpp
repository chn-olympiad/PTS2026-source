#include<bits/stdc++.h>
using namespace std;
#define ll long long 
const ll mod=998244353;
ll ni[5005];
ll mi(ll a,ll b)
{
    ll ans=1;
    for(;b;b>>=1)
    {
        if(b&1) ans=ans*a%mod;
        a=a*a%mod;
    }
    return ans;
}
int n;
vector<int> v[5005];
int dep[5005],siz[5005];
ll f[5005][5005];
ll p[5005],ans[5005];
ll g[5005],tmp[5005];
ll out;
void dfs(int x,int fa)
{
    dep[x]=0;
    int sum=0;
    siz[x]=1;
    for(int y:v[x]) if(y!=fa) dfs(y,x),dep[x]=max(dep[x],dep[y]+1),sum+=dep[y]+1,siz[x]+=siz[y];
    if(dep[x]==0)
    {
        f[x][0]=1;
        return;
    }
    for(int i=0;i<=dep[x];i++) f[x][i]=0;
    for(int i=0;i<=sum;i++) ans[i]=0,p[i]=0;
    p[0]=1;
    int now=0;
    for(int y:v[x]) if(y!=fa)
    {
        for(int i=now;i>=0;i--)
        {
            for(int j=0;j<=dep[y];j++)
            {
                p[i+j+1]=(p[i+j+1]+p[i]*f[y][j])%mod;
                // g[i+j+1]=(g[i+j+1]+f[y][j]*(g[i]+p[i]*(j+1)%mod*(j+1)%mod));
                ans[i+j+1]=(ans[i+j+1]+f[y][j]*(ans[i]+p[i]*(j+1)%mod*(siz[x]-siz[y]-1)%mod))%mod;
            }
            p[i]=0;
            // g[i]=0;
            ans[i]=0;
        }
        now+=dep[y]+1;
    }
    // cout << x << ':' << endl;
    // for(int i=0;i<=now;i++) cout << ans[i] << ' ';
    // cout << endl;
    // for(int i=0;i<=now;i++) cout << p[i] << ' ';
    // cout << endl;
    for(int i=0;i<=now;i++) out=(out+ans[i]*ni[i])%mod;
    for(int y:v[x]) if(y!=fa)
    {
        // cout << " " << y << '!';
        for(int i=0;i<=now-dep[y]-1;i++) g[i]=0;
        int k=0;
        while(f[y][k]==0) k++;
        // cout << " " << k << endl;
        for(int i=k+1;i<=now-dep[y]-1+k+1;i++) tmp[i]=p[i];
        // cout << " ";
        // for(int i=k+1;i<=now-dep[y]-1+k+1;i++) cout << tmp[i] << ' ';
        // cout << endl;
        ll inv=mi(f[y][k],mod-2);
        for(int i=0;i<=now-dep[y]-1;i++)
        {
            g[i]=tmp[i+k+1]*inv%mod;
            for(int j=k;j<=dep[y] && i+j+1<=now-dep[y]-1+k+1;j++) tmp[i+j+1]=(tmp[i+j+1]+mod-g[i]*f[y][j]%mod)%mod;
        }
        // cout << " ";
        // for(int i=0;i<=now-dep[y]-1;i++) cout << g[i] << ' ';
        // cout << endl;
        for(int i=k;i<=dep[y];i++)
        {
            for(int j=0;j<=now-dep[y]-1;j++) f[x][i+1]=(f[x][i+1]+f[y][i]*g[j]%mod*(i+1)%mod*ni[i+1+j])%mod;
        }
    }
    // for(int i=0;i<=dep[x];i++) cout << f[x][i] << ' ';
    // cout << endl;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    // cout << "djfdsjf" << endl;
    for(int i=1;i<=5000;i++) ni[i]=mi(i,mod-2);
    int tp,T; 
    scanf("%d%d",&tp,&T);
    while(T--)
    {
        out=0;
        scanf("%d",&n);
        for(int i=1;i<=n;i++) v[i].clear();
        for(int i=1;i<n;i++)
        {
            int x,y;
            scanf("%d%d",&x,&y);
            v[x].push_back(y);
            v[y].push_back(x);
        }
        dfs(1,0);
        // for(int i=1;i<=n;i++) cout << dep[i] << ' ' << siz[i] << endl;
        printf("%lld\n",out);
    }
    return 0;
}