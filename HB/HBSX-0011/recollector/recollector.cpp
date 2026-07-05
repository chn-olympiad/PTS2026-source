#include <bits/stdc++.h>
using namespace std;
struct edge
{
    int v,nxt;
}e[120001];
int c,t,n,u,v,chi=0,s[6001],h[6001],f[6001][6001],pf[6001][6001],sf[6001][6001],inv[6001],siz[6001],ps[6001],ss[6001],dep[6001],g[6001],cnt=0,ans=0;
mt19937 rd(time(NULL));
const int mod=998244353;
void add_edge(int u,int v)
{
    e[++cnt].nxt=h[u];
    e[cnt].v=v;
    h[u]=cnt;
}

int power(int a,int p)
{
    int x=a,ans=1;
    while(p)
        {
        if(p&1)ans=1ll*ans*x%mod;
        p>>=1;
        x=1ll*x*x%mod;
        }
    return ans;
}

void dfs(int x,int pr)
{
    for(int i=1;i<=n;i++)f[x][i]=0;
    dep[x]=1;
    for(int i=h[x];i;i=e[i].nxt)
        if(e[i].v!=pr)dfs(e[i].v,x),dep[x]=max(dep[x],dep[e[i].v]+1);
    chi=0;
    for(int i=h[x];i;i=e[i].nxt)
        if(e[i].v!=pr)s[++chi]=e[i].v;
    shuffle(s+1,s+chi+1,rd);
    siz[x]=1;
    for(int i=1;i<=chi;i++)
        {
        if(i==1)for(int j=1;j<=n;j++)pf[i][j]=f[s[i]][j];
        else
            {
            for(int j=1;j<=n;j++)pf[i][j]=0;
            for(int j=1;j<=dep[s[i]];j++)
                for(int k=1;k<=siz[x];k++)
                    pf[i][j+k]=(pf[i][j+k]+1ll*f[s[i]][j]*pf[i-1][k])%mod;
            }
        siz[x]+=siz[s[i]],ps[i]=siz[x];
        }
    siz[x]=1;
    for(int i=chi;i>=1;i--)
        {
        if(i==chi)for(int j=1;j<=n;j++)sf[i][j]=f[s[i]][j];
        else
            {
            for(int j=1;j<=n;j++)sf[i][j]=0;
            for(int j=1;j<=dep[s[i]];j++)
                for(int k=1;k<=siz[x];k++)
                    sf[i][j+k]=(sf[i][j+k]+1ll*f[s[i]][j]*sf[i+1][k])%mod;
            }
        siz[x]+=siz[s[i]],ss[i]=siz[x];
        }
    if(chi==0)f[x][1]=1;
    else if(chi==1)for(int i=2;i<=n;i++)f[x][i]=f[s[1]][i-1];
    else
        {
        for(int i=1;i<=chi;i++)
            {
            if(i==chi)for(int j=1;j<=n;j++)g[j]=pf[i-1][j];
            else if(i==1)for(int j=1;j<=n;j++)g[j]=sf[i+1][j];
            else
                {
                for(int j=1;j<=n;j++)g[j]=0;
                for(int j=1;j<=ps[i-1];j++)
                    for(int k=1;k<=ss[i+1];k++)
                        g[j+k]=(g[j+k]+1ll*pf[i-1][j]*sf[i+1][k])%mod;
                }
            int d=0,lim=1;
            while(g[lim]==0&&lim<=n)lim++;
            for(int j=1;j<=dep[s[i]];j++)
                if(f[s[i]][j])
                    for(int k=lim;k<=ps[i-1]+ss[i+1];k++)
                        {
                        int now=1ll*f[s[i]][j]*g[k]%mod*j%mod*inv[j+k]%mod;
                        d=(d+now)%mod,f[x][j+1]=(f[x][j+1]+now)%mod;
                        }
            ans=(ans+1ll*(mod+1-d)%mod*siz[s[i]])%mod;
            }
        }
}

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=5001;i++)inv[i]=power(i,mod-2);
    scanf("%d%d",&c,&t);
    while(t--)
        {
        scanf("%d",&n);
        for(int i=1;i<=n;i++)h[i]=cnt=0;
        for(int i=1;i<=n-1;i++)scanf("%d%d",&u,&v),add_edge(u,v),add_edge(v,u);
        ans=0,dfs(1,0);
        printf("%d\n",ans);
        }
    return 0;
}
