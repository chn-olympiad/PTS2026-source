#include<cstdio>
#include<vector>
using namespace std;
#define LL long long
const int N=510,mod=998244353;
int id,T,n,sz[N],mx[N];
LL ans,f[N][N][2],h[N][N][2];
int g[N][N][N][2];
int e[N*2],last[N],nxt[N*2],em;
LL mi(LL x,int y)
{
    if(!y) return 1;
    if(!(y&1)) return mi(x*x%mod,y/2);
    return x*mi(x*x%mod,y/2)%mod;
}
void in(int x,int y)
{
    e[++em]=y;
    nxt[em]=last[x];
    last[x]=em;
}
void dfs(int x,int fa)
{
    sz[x]=1,mx[x]=0;
    vector<int>tmp;
    tmp.clear(),g[x][0][0][0]=1,g[x][0][0][1]=0;
    bool bz=0;
    for(int k=last[x];k;k=nxt[k])
    {
        if(e[k]!=fa)
        {
        	bz=1;
            dfs(e[k],x),ans+=sz[e[k]];
            tmp.push_back(e[k]);
            for(int j=1;j<=mx[e[k]];j++)
            {
            	if(!f[e[k]][j][0]) continue;
                for(int i=0;i<=sz[x];i++)
                {
                    for(int l=0;l<=mx[x];l++)
                    {
                        LL s0=1ll*g[x][i][l][0]*f[e[k]][j][0]%mod,s1=1ll*g[x][i][l][0]*f[e[k]][j][1]%mod+1ll*g[x][i][l][1]*f[e[k]][j][0]%mod;
                        h[i+j][l][0]+=s0;
                        h[i+j][l][1]+=s1;
                    }
                    LL s0=1ll*g[x][i][0][0]*f[e[k]][j][0]%mod,s1=1ll*g[x][i][0][0]*f[e[k]][j][1]%mod+1ll*g[x][i][0][1]*f[e[k]][j][0]%mod;
                    LL ss0=s0*j%mod,ss1=(s0*j%mod*sz[e[k]]+s1*j)%mod;
                    h[i+j][j][0]+=ss0;
                    h[i+j][j][1]+=ss1;
                }
            }
            sz[x]+=sz[e[k]],mx[x]=max(mx[x],mx[e[k]]);
            for(int i=0;i<=sz[x];i++)
            {
                for(int j=0;j<=mx[x];j++) g[x][i][j][0]=h[i][j][0]%mod,g[x][i][j][1]=h[i][j][1]%mod,h[i][j][0]=h[i][j][1]=0;
            }
        }
    }
	mx[x]++;
    if(!bz)
    {
    	f[x][1][0]=1,f[x][1][1]=0;
    	return;
	}
    for(int i=0;i<=sz[x];i++)
    {
        int sum=mi(i,mod-2);
        for(int j=1;j<=mx[x];j++)
		{
			(f[x][j+1][0]+=1ll*g[x][i][j][0]*sum%mod)%=mod,(f[x][j+1][1]+=1ll*g[x][i][j][1]*sum%mod)%=mod;
			g[x][i][j][0]=g[x][i][j][1]=0;
		}
		g[x][i][0][0]=g[x][i][0][1]=0;
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&id,&T);
    while(T--)
    {
        for(int i=1;i<=n;i++) last[i]=0;
        for(int i=1;i<=em;i++) e[i]=nxt[i]=0;
        em=0;
        scanf("%d",&n);
        for(int i=1;i<n;i++)
        {
            int xx,yy;
            scanf("%d%d",&xx,&yy);
            in(xx,yy),in(yy,xx);
        }
        ans=0;
        dfs(1,1);
        for(int i=0;i<=n;i++) ans-=f[1][i][1];
        for(int i=1;i<=n;i++) for(int j=0;j<=mx[i];j++) f[i][j][0]=f[i][j][1]=0;
        ans=(ans%mod+mod)%mod;
        printf("%lld\n",ans);
    }
}
