#include<bits/stdc++.h>
namespace xcy{
typedef int ll;
typedef std::pair<ll,ll> sp;
const int MAXN=100005;
#define fi first
#define se second
#define emp emplace
#define emb emplace_back
#define ppb pop_back
#define vc std::vector
ll head[MAXN],cnt,c,n,m,i,j,k,l,o1,o2,x,y,r,ans;
struct Ed{ll pre,to;}ed[MAXN<<1];std::bitset<MAXN>vis;

inline void fr(ll &X){X=0;ll A=1;char C=getchar();while(!isdigit(C)&&C!='-')C=getchar();if(C=='-')A=-1,C=getchar();while(isdigit(C))X=X*10+C-'0',C=getchar();}
inline void out(const ll X){if(!X)return;out(X/10);putchar(X%10+'0');}
inline void fo(ll X,char C=' '){if(!X)putchar('0');if(X<0)putchar('-'),X=-X;out(X);putchar(C);}
inline void add(ll F,ll T){ed[++cnt].to=T;ed[cnt].pre=head[F];head[F]=cnt;}
namespace Sub1{ll rd[MAXN],rt;std::vector<ll>v1,v2;
inline ll check(ll X,ll Y,ll R)
{
    if(X==rt)return (X==Y||R>=2);
    if(X==Y)return 1;if(Y==rt&&R>=2)return 1;return R>=3;
}
int main()
{
    fr(n);for(i=1;i<n;++i)fr(j),fr(k),
        add(j,k),add(k,j),++rd[j],++rd[k];
    for(i=rt=1;i<=n;++i)if(rd[i]>1)rt=i;
    fr(m);while(m--){fr(x),fr(y),fr(o1),fr(o2),fr(r);
    v1.clear(),v2.clear();ans=0;
    if(!o1||x==y)v1.emb(x);else{v1.emb(x),v1.emb(y);if(x!=rt&&y!=rt)v1.emb(rt);}
    if(!o2||x==y)v2.emb(y);else{v2.emb(x),v2.emb(y);if(x!=rt&&y!=rt)v2.emb(rt);}
    for(auto I:v1)for(auto J:v2)ans+=check(I,J,r);fo(ans,'\n');
    }return 0;
}}
namespace Sub2{ll dep[MAXN],fa[MAXN];
inline void dfs(ll N)
{
    vis[N]=1;for(ll I=head[N],J;I;I=ed[I].pre)
        if(!vis[J=ed[I].to])fa[J]=N,dep[J]=dep[N]+1,dfs(J);
}
inline ll dis(ll A,ll B)
{
    ll Res=dep[A]+dep[B];while(A!=B)
        if(dep[A]>dep[B])A=fa[A];else B=fa[B];
    return Res-2*dep[A]+1;
}
int main()
{
    fr(n);for(i=1;i<n;++i)fr(j),fr(k),add(j,k),add(k,j);
    dfs(1);fr(m);while(m--){fr(x),fr(y),fr(o1),fr(o2),fr(r);
        if(!o1&&!o2)fo((x==y),'\n');else if(!o1||!o2)fo(1,'\n');
        else fo(dis(x,y),'\n');
    }return 0;
}}
namespace Sub3{ll dep[2005],rk[2005],res[2005][2005],cnt;
std::vector<ll>w[2005],v[2005],g[2005],id;
inline void dfs(ll N)
{
    vis[N]=1,dep[N]=0;for(ll I=head[N],J;I;I=ed[I].pre)
        if(!vis[J=ed[I].to])dfs(J),
            g[N].emb(J),dep[N]=std::max(dep[N],dep[J]);
    v[++dep[N]].emb(N);
}
inline void solve(ll N)
{
    for(ll I=1;I<=n;++I)vis[I]=0,w[I].clear(),v[I].clear(),g[I].clear();
    dfs(N);cnt=0;for(ll I=1;I<=n;++I)
    {
        for(auto V:v[I]){for(auto J:g[V])w[V].emb(rk[J]);
            std::sort(w[V].begin(),w[V].end(),std::greater<ll>());}
        std::sort(v[I].begin(),v[I].end(),[&](ll A,ll B){return w[A]<w[B];});
        for(ll J=0;J<v[I].size();++J)
            if(J&&w[v[I][J]]==w[v[I][J-1]])rk[v[I][J]]=cnt;
            else rk[v[I][J]]=++cnt;
    }
    for(ll I=1;I<=n;++I)v[I].clear();for(ll I=1;I<=n;++I)v[rk[I]].emb(I);
    cnt=1;for(ll I=n,X;I;--I){X=cnt;for(auto J:v[I])res[N][J]=X,++cnt;}
    //for(ll I=1;I<=n;++I)fo(res[N][I]);putchar('\n');
}
int main()
{
    fr(n);for(i=1;i<n;++i)fr(j),fr(k),add(j,k),add(k,j);
    for(i=1;i<=n;++i)solve(i);
    fr(m);while(m--){fr(x),fr(y),fr(o1),fr(o2),fr(r);
        fo((res[x][y]<=r),'\n');
    }return 0;
}}

int mian()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    fr(c);if(c==1)return Sub1::main();if(c==2)return Sub2::main();
    return Sub3::main();
}}
int main(){return xcy::mian();}