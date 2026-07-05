#include<bits/stdc++.h>
namespace xcy{
const int MAXN=5005;
typedef long long ll;
const ll MOD=998244353;
#define fi first
#define se second
#define emp emplace
#define emb emplace_back
#define vc std::vector
ll head[MAXN],f[MAXN][MAXN],g[MAXN],h[MAXN],p[MAXN],tmp[MAXN],siz[MAXN],dep[MAXN],vis[MAXN],son[MAXN],iv[MAXN],fv[MAXN][MAXN],cnt,t,n,m,i,j,k,l,ans;
struct Ed{ll pre,to;}ed[MAXN<<1];vc<ll>s[MAXN];

inline void fr(ll &X){X=0;ll A=1;char C=getchar();while(!isdigit(C)&&C!='-')C=getchar();if(C=='-')A=-1,C=getchar();while(isdigit(C))X=X*10+C-'0',C=getchar();X*=A;}
inline void out(const ll X){if(!X)return;out(X/10);putchar(X%10+'0');}
inline void fo(ll X,char C=' '){if(!X)putchar('0');if(X<0)putchar('-'),X=-X;out(X),putchar(C);}
inline ll pw(ll A,ll B=MOD-2){ll Res=1;for(;B;(A*=A)%=MOD,B>>=1)if(B&1)(Res*=A)%=MOD;return Res;}
inline void add(ll F,ll T){ed[++cnt].to=T;ed[cnt].pre=head[F];head[F]=cnt;}
inline void dfs(ll N)
{
    siz[N]=vis[N]=1;dep[N]=0,s[N].clear();ll S=0,Mx;
    for(ll I=head[N],J;I;I=ed[I].pre)if(!vis[J=ed[I].to])
        {dfs(J),s[N].emb(J),siz[N]+=siz[J];
        if(dep[J]>dep[N])dep[N]=dep[J],S=J;}
    if(!s[N].size()){dep[N]=f[N][1]=1;return;}
    if(s[N].size()==1){dep[N]=dep[S]+1;
        for(ll I=1;I<=dep[S];++I)f[N][I+1]=f[S][I];return;}
    memset(g,0,sizeof(g));Mx=dep[N];
    for(ll I=1;I<=dep[N];++I)g[I]=f[S][I];
    for(auto I:s[N])if(I!=S)
    {
        for(ll J=Mx,X;J;g[J]=0,--J)if(g[J])
            for(ll K=1,X=g[J];K<=dep[I];++K)(g[J+K]+=X*f[I][K])%=MOD;
        Mx+=dep[I];
    }
    for(auto I:s[N])
    {
        memcpy(h,g,sizeof(h));memset(p,0,sizeof(p));
        ll Ls=0,V;while(!f[I][Ls])++Ls;V=pw(f[I][Ls]);
        for(ll J=1,X;J<=Mx-dep[I];++J){X=h[J]=h[J+Ls]%MOD*V%MOD;
            for(ll K=Ls;K<=dep[I];++K)h[J+K]+=MOD-X*f[I][K]%MOD,
                (p[K]+=X*fv[K][J+K])%=MOD;}
        ll Res=0;for(ll J=1,X;J<=dep[I];++J)
            X=p[J]*f[I][J]%MOD,Res+=X,f[N][J+1]+=X;
        (ans+=(MOD+1-Res%MOD)*siz[I])%=MOD;
    }
    ++dep[N];for(ll I=1;I<=dep[N];++I)f[N][I]%=MOD;
}

int mian()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(iv[0]=iv[1]=1,i=2;i<=5000;++i)iv[i]=(MOD-MOD/i)*iv[MOD%i]%MOD;
    for(i=1;i<=5000;++i)for(j=1;j<=i;++j)fv[j][i]=j*iv[i]%MOD;
    fr(t);fr(t);while(t--){fr(n);memset(head,0,sizeof(head));cnt=0;
    memset(vis,0,sizeof(vis));memset(f,0,sizeof(f));
    for(i=1;i<n;++i)fr(j),fr(k),add(j,k),add(k,j);
    ans=0;dfs(1);fo(ans,'\n');
    }return 0;
}}
int main(){return xcy::mian();}