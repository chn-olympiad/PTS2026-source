#include<bits/stdc++.h>
using namespace std;
typedef vector<int> vi;
const int N=5005,p=998244353;
int c,t,ma[N],de[N],iv[N],n,sz[N],si[N];vi vc[N],f[N],g[N],l,an[N],h[N],w;
int qp(int x,int y){int z=1;for(;y;y>>=1,x=1ll*x*x%p)if(y&1)z=1ll*z*x%p;return z;}
inline vi ti(const vi &u,const vi &v){
    int U=u.size(),V=v.size();w.clear();w.resize(U+V-1);
    for(int i=0;i<U;++i)for(int j=0;j<V;++j)w[i+j]=(w[i+j]+1ll*u[i]*v[j])%p;
    return w;
}
inline vi dv(const vi &u,const vi &v){
    int U=u.size(),V=v.size();w.clear();w.resize(U+1-V);int o=qp(v[V-1],p-2);
    for(int i=U-1;i>=V-1;--i){
        int sm=u[i];
        for(int j=0;j<V-1;++j)if(i-j<U+1-V)sm=(sm+p-1ll*v[j]*w[i-j]%p)%p;
        w[i-V+1]=1ll*sm*o%p;
    }
    return w;
}
inline vi pl(const vi &u,const vi &v){
    int U=u.size();w.clear();w.resize(U);
    for(int i=0;i<U;++i)w[i]=(u[i]+v[i])%p;
    return w;
}
inline vi mu(const vi &u,const vi &v){
    int U=u.size();w.clear();w.resize(U);
    for(int i=0;i<U;++i)w[i]=(u[i]+p-v[i])%p;
    return w;
}
void dfs(int x,int fa){
    de[x]=de[fa]+1;ma[x]=1;g[x]={1};h[x]={0};sz[x]=0;si[x]=1;
    for(auto y:vc[x])if(y!=fa){
        dfs(y,x);sz[x]+=ma[y];si[x]+=si[y];ma[x]=max(ma[x],ma[y]+1);
        h[x]=pl(ti(g[x],an[y]),ti(h[x],f[y]));g[x]=ti(g[x],f[y]);
    }
    if(!sz[x]){f[x]={0,1};an[x]={0,0};return;}
    f[x].clear();f[x].resize(ma[x]+1);
    an[x].clear();an[x].resize(ma[x]+1);
    for(auto y:vc[x])if(y!=fa){
        l=dv(g[x],f[y]);vi s=mu(h[x],ti(l,an[y]));s=dv(s,f[y]);
        for(int i=1;i<=ma[y];++i)for(int j=0;j<=sz[x]-ma[y];++j){
            int o=1ll*i*iv[i+j]%p;
            f[x][i+1]=(f[x][i+1]+1ll*l[j]*f[y][i]%p*o)%p,
            an[x][i+1]=(an[x][i+1]+(1ll*an[y][i]*l[j]+1ll*l[j]*f[y][i]%p*(si[x]-1-si[y])+1ll*s[j]*f[y][i])%p*o)%p;
        }
    }
    //for(int i=1;i<=ma[x];++i)printf("%lld %lld %lld %lld\n",x,i,f[x][i],an[x][i]);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(cin>>c>>t;t--;){
        cin>>n;for(int i=1;i<=n;++i)vc[i].clear();
        for(int i=1,x,y;i<n;++i)cin>>x>>y,vc[x].push_back(y),vc[y].push_back(x);
        iv[0]=iv[1]=1;for(int i=2;i<=n;++i)iv[i]=1ll*iv[p%i]*(p-p/i)%p;
        dfs(1,0);int sm=0;
        for(int i=0;i<=ma[1];++i)sm=(sm+an[1][i])%p;
        printf("%d\n",sm);
    }
    return 0;
}