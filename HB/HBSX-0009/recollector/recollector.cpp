#include <bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=5010;
const int mod=998244353;
inline int read()
{
    int x=0,f=1;char ch=getchar();
    while(ch<'0' || ch>'9')
    {
        if(ch=='-')f=-f;
        ch=getchar();
    }
    while(ch>='0' && ch<='9')x=x*10+ch-'0',ch=getchar();
    return x*f;
}
inline void write(int x)
{
    if(x>=10)write(x/10);
    putchar(x%10+'0');
}
int cid,tc,n,x,y,f[maxn][maxn],mxd[maxn],hson[maxn],g[maxn],tmp[maxn],inv0[maxn];//inv f[x][0]
int M,ans,dep[maxn],leaf[maxn],ivf[maxn][maxn],siz[maxn],inv[maxn],pre[maxn],suf[maxn];
vector<int> v[maxn];
inline int qpow(int a,int b)
{
    if(a==0)return 0;
    int res=1;
    while(b)
    {
        if(b&1)res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}
inline void dfs1(int x,int fa)
{
    dep[x]=dep[fa]+1;hson[x]=0;mxd[x]=1;siz[x]=1;
    for(auto y:v[x])
    {
        if(y==fa)continue;
        dfs1(y,x);mxd[x]=max(mxd[x],mxd[y]+1);siz[x]+=siz[y];
        if(hson[x]==0 || mxd[y]>mxd[hson[x]])hson[x]=y;
    }
}
inline void ins(int y)//ins son
{
    for(int i=M;i>=0;i--)
    {
        int val=g[i];if(!val)continue;
        g[i]=0;
        for(int j=mxd[y];j>=1;j--)(g[i+j]+=val*f[y][j])%=mod;
    }
}
inline void del(int y)
{
    //reverse back
    for(int i=0;i<=M;i++)tmp[i]=0;
    int ed=-1;
    for(int i=0;i<=M;i++)
    {
        int co=g[i],id=-1;
        for(int j=min(i,mxd[y]);j>=1;j--)
        {
            if(!f[y][j])continue;
            assert(i-j>=0);
            if(i-j<=ed)co=co-tmp[i-j]*f[y][j],co%=mod;
            else
            {
                assert(id==-1);
                id=i-j;tmp[id]=co*ivf[y][j]%mod;
            }
        }
        ed=id;
    }
}
int seq[maxn],tot;//sons
inline void dfs2(int x,int fa)
{
    if(!hson[x]){f[x][1]=ivf[x][1]=1;leaf[x]=1;return;}
    leaf[x]=0;vector<int> sons;int all=0;
    for(auto y:v[x])if(y!=fa)dfs2(y,x),all+=mxd[y];
    for(auto y:v[x])if(y!=fa && y!=hson[x])sons.push_back(y);
    fill(g,g+all+1,0);M=0;g[0]=1;
    for(auto y:sons)ins(y),M+=mxd[y];
    for(int i=1;i<=mxd[hson[x]];i++)
    {
        for(int j=0;j<=all-mxd[hson[x]];j++)
        {
            int co=f[hson[x]][i]*g[j]%mod*i%mod*inv[i+j]%mod;
            //printf("x %lld,i %lld,j %lld,g %lld\n",x,i,j,g[j]);
            ans=(ans-co*siz[hson[x]])%mod;(f[x][i+1]+=co)%=mod;
        }
    }
    ins(hson[x]);M+=mxd[hson[x]];
    for(auto y:sons)//solve light sons
    {
        del(y);//get rem
        for(int i=1;i<=mxd[y];i++)
        {
            for(int j=0;j<=all-mxd[y];j++)
            {
                int co=f[y][i]*tmp[j]%mod*i%mod*inv[i+j]%mod;
                ans=(ans-co*siz[y])%mod;(f[x][i+1]+=co)%=mod;
            }
        }
    }
    pre[0]=suf[mxd[x]+1]=1;
    for(int i=1;i<=mxd[x];i++)pre[i]=pre[i-1]*((f[x][i]==0)?1:f[x][i])%mod;
    for(int i=mxd[x];i>=1;i--)suf[i]=suf[i+1]*((f[x][i]==0)?1:f[x][i])%mod;
    int ss=qpow(pre[mxd[x]],mod-2);
    for(int i=1;i<=mxd[x];i++)
    {
        if(f[x][i]==0)ivf[x][i]=0;
        else ivf[x][i]=ss*pre[i-1]%mod*suf[i+1]%mod;
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=0;i<maxn;i++)inv[i]=qpow(i,mod-2);
    cid=read();tc=read();
    while(tc--)
    {
        n=read();for(int i=1;i<=n;i++)v[i].clear();
        for(int i=1;i<n;i++)x=read(),y=read(),v[x].push_back(y),v[y].push_back(x);
        dfs1(1,0);for(int i=1;i<=n;i++)for(int j=0;j<=mxd[i];j++)f[i][j]=ivf[i][j]=0;
        ans=0;for(int i=1;i<=n;i++)ans=(ans+(dep[i]-1))%mod;
        //printf("preans %lld\n",ans);
        dfs2(1,0);
        printf("%lld\n",(ans%mod+mod)%mod);
    }
    return 0;
}
