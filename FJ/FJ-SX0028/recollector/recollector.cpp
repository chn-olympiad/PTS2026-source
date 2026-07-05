#include<bits/stdc++.h>
using namespace std;
constexpr int N=5005,mod=998244353;
#define T(x,y) x=(x+(y))%mod
#define S(x,y) (1ll*(x)*(y)%mod)
int power(int x,int y)
{
    int res=1;
    for(;y;y>>=1,x=S(x,x))
        if(y&1) res=S(res,x);
    return res;
}
int T,n,siz[N],f[N][N],g[N][N],g_[N][N],ng[N],S[N],S_[N],res,inv[N];
vector<int> e[N];
void insert(int u,int v){e[u].emplace_back(v);e[v].emplace_back(u);}
void dfs(int u,int fa)
{
    int Siz=e[u].size()-(fa?1:0);
    if(!Siz)
    {
        siz[u]=1;
        f[u][1]=1;
        return;
    }
    siz[u]=1;
    for(auto v:e[u])
        if(v!=fa) dfs(v,u),siz[u]+=siz[v];
    for(int i=1;i<=Siz;i++)
        memset(g[i],0,sizeof(int)*(siz[u]+1)),
        memset(g_[i],0,sizeof(int)*(siz[u]+1));
    reverse(e[u].begin(),e[u].end());
    S_[0]=0;g_[0][0]=1;
    int k=0;
    for(auto v:e[u])
        if(v!=fa)
        {
            for(int i=S_[k];i>=0;i--)
                for(int j=1;j<=siz[v];j++)
                    T(g_[k+1][i+j],S(g_[k][i],f[v][j]));
            k++;S_[k]=S_[k-1]+siz[v];
        }
    reverse(e[u].begin(),e[u].end());
    S[0]=0;g[0][0]=1;
    k=0;
    for(auto v:e[u])
        if(v!=fa)
        {
            for(int i=S[k];i>=0;i--)
                for(int j=1;j<=siz[v];j++)
                    T(g[k+1][i+j],S(g[k][i],f[v][j]));
            k++;S[k]=S[k-1]+siz[v];
        }
    k=0;
    for(auto v:e[u])
        if(v!=fa)
        {
            memset(ng,0,sizeof(int)*(S[k]+S_[Siz-k-1]+1));
            for(int i=0;i<=S[k];i++)
                for(int j=0;j<=S_[Siz-k-1];j++)
                    T(ng[i+j],S(g[k][i],g_[Siz-k-1][j]));
            int now=0;
            for(int i=1;i<=siz[v];i++)
                for(int j=0;j<=S[k]+S_[Siz-k-1];j++)
                {
                    int tmp=S(S(i,f[v][i]),S(ng[j],inv[i+j]));
                    T(f[u][i+1],tmp);T(now,tmp);
                }
            T(res,S((1-now+mod)%mod,siz[v]));
            k++;
        }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=5000;i++) inv[i]=power(i,mod-2);
    scanf("%*d%d",&T);
    for(;T--;)
    {
        scanf("%d",&n);
        for(int i=1,u,v;i<n;i++) scanf("%d%d",&u,&v),insert(u,v);
        res=0;dfs(1,0);
        printf("%d\n",res);
        // for(int i=1;i<=n;cout<<endl,i++)
        //     for(int j=1;j<=n;j++)
        //         cout<<f[i][j]<<' ';
        for(int i=1;i<=n;i++) e[i].clear();
        memset(f,0,sizeof(f));
    }
    return 0;
}