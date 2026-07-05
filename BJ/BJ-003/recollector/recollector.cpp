/*
轻子树大小平方和是 $O(n^2)$ 的。
于是先求轻子树乘积算重子树贡献，再乘上重子树后一个个轻子树的除
*/
#include<bits/stdc++.h>
using namespace std;
namespace Mortis{
using u64=uint64_t;
constexpr u64 Mod=998244353;
u64 qpw(u64 x,u64 y){
    u64 res=1;
    for(;y;y>>=1,(x*=x)%=Mod)if(y&1)(res*=x)%=Mod;
    return res;
}
u64 inv[5001];
void init(){
    inv[1]=1;
    for(int i=2;i<=5000;++i)inv[i]=inv[Mod%i]*(Mod-Mod/i)%Mod;
}
vector<int>edge[5001];
u64 f[5001][5001];
int sz[5001],son[5001],ht[5001];
void dfs1(int u){
    sz[u]=1,son[u]=0,ht[u]=0;
    for(const auto&v:edge[u]){
        edge[v].erase(find(edge[v].begin(),edge[v].end(),u)),dfs1(v);
        ht[u]=max(ht[u],ht[v]),sz[u]+=sz[v];
        if(sz[v]>sz[son[u]])son[u]=v;
    }++ht[u];
}
u64 res;
u64 tmp[5001],a[5001],b[5001];
void dfs2(int u){
    if(!son[u]){
        f[u][1]=1;
        return;
    }
    for(const auto&v:edge[u])dfs2(v);
    fill(tmp,tmp+sz[u]+1,0);
    tmp[0]=1;int s=0;
    for(const auto&v:edge[u])
        if(v!=son[u]){
            for(int i=s;i>=0;--i){
                for(int j=1;j<=ht[v];++j)
                    (tmp[i+j]+=tmp[i]*f[v][j])%=Mod;
                tmp[i]=0;
            }
            s+=ht[v];
        }
    u64 p=0;
    for(int i=s;i>=0;--i){
        for(int j=1;j<=ht[son[u]];++j){
            u64 t=tmp[i]*f[son[u]][j]%Mod;
            u64 tt=t*j%Mod*inv[i+j]%Mod;
            f[u][j+1]+=tt,f[u][j+1]=min(f[u][j+1],f[u][j+1]-Mod);
            p+=tt;
            tmp[i+j]+=t,tmp[i+j]=min(tmp[i+j],tmp[i+j]-Mod);
        }tmp[i]=0;
    }p%=Mod,p=Mod+1-p,(res+=p*sz[son[u]])%=Mod;s+=ht[son[u]];
    for(const auto&v:edge[u])
        if(v!=son[u]){
            int l=ht[v];
            for(;!f[v][l];--l);//考虑到系数和为 1，不可能每一项都是 0
            u64 in=qpw(f[v][l],Mod-2);
            copy(tmp,tmp+s+1,a),fill(b,b+s+1,0);
            for(int i=s;i>=l;--i){
                b[i-l]=a[i]*in%Mod;u64 t=Mod-b[i-l];
                for(int j=0;j<=l;++j)(a[i-j]+=t*f[v][l-j])%=Mod;
            }
            // for(int i=0;i<=s;++i)assert(a[i]==0);
            p=0;
            for(int i=0;i<=s-ht[v];++i)
                for(int j=1;j<=ht[v];++j){
                    u64 t=b[i]*f[v][j]%Mod*j%Mod*inv[i+j]%Mod;
                    f[u][j+1]+=t,f[u][j+1]=min(f[u][j+1],f[u][j+1]-Mod);
                    p+=t;
                }
            p%=Mod,p=Mod+1-p,(res+=p*sz[v])%=Mod;
        }
    /*
    p=0;
    for(int i=1;i<=ht[u];++i)p+=f[u][i];
    p%=Mod,assert(p==1);
    */
}
void main(){
    int n;
    scanf("%d",&n);
    for(int i=1,u,v;i<n;++i)scanf("%d%d",&u,&v),edge[u].push_back(v),edge[v].push_back(u);
    dfs1(1);
    res=0,dfs2(1);
    printf("%d\n",(int)res);
    for(int i=1;i<=n;++i)fill(f[i]+1,f[i]+ht[i]+1,0);
    fill(edge+1,edge+n+1,vector<int>());
}
}
int main(){
    freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
    Mortis::init();
    int t;
    for(scanf("%*d%d",&t);t--;Mortis::main());
    return 0;
}