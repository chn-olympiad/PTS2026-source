#include <bits/stdc++.h>
#define pb push_back
using namespace std;
typedef long long ll;
typedef vector<int> vi;

const int N=5e3+5,Md=998244353;
int n,ans;
vector<int> v[N];
int g[N],sz[N],inv[N],md[N];

void dfs0(int p,int fa) {
    sz[p]=1; md[p]=1;
    for(auto u:v[p]) {
        if(u==fa) continue;
        dfs0(u,p); sz[p]+=sz[u];
        md[p]=max(md[p],md[u]+1);
    }
}

int qpow(int x,int y) {
    int r=1;
    for(;y;y>>=1) {
        if(y&1) r=1ll*r*x%Md;
        x=1ll*x*x%Md;
    }
    return r;
}

int t[N<<2],k,ow[N<<2];
void init() { for(int i=1;i<=k;++i) t[i]=((t[i>>1]>>1)|(i&1?(k>>1):0)); }
void ntt(vi &w,int p) {
    init();
    for(int i=1;i<k;++i) if(t[i]<i) swap(w[i],w[t[i]]);
    for(int d=1;d<k;d<<=1) {
        int g=qpow(3,(Md-1)/d/2),y;
        ow[0]=1; 
        for(int i=1;i<d;++i) ow[i]=1ll*ow[i-1]*g%Md;
        for(int i=0;i<k;i+=(d<<1)) {
            for(int j=0;j<d;++j) {
                y=1ll*w[i+j+d]*ow[j]%Md;
                w[i+j+d]=(w[i+j]-y+Md)%Md;
                w[i+j]=(w[i+j]+y)%Md;
            }
        }
    }
    if(p) {
        reverse(w.begin()+1,w.end());
        int h=qpow(k,Md-2);
        for(int i=0;i<k;++i) w[i]=1ll*w[i]*h%Md;
    }
}

vi mul(vi x,vi y) {
    int o=(int)x.size()+(int)y.size()-1;
    k=1; for(;k<=o;k<<=1) ;
    for(;x.size()<k;x.pb(0)) ;
    for(;y.size()<k;y.pb(0)) ;
    ntt(x,0); ntt(y,0);
    for(int i=0;i<k;++i) x[i]=1ll*x[i]*y[i]%Md;
    ntt(x,-1);
    for(;x.size()>o;x.pop_back()) ;
    return x; 
}

vi dmul(vi x,vi y) {
    int o=(int)x.size()+(int)y.size()-1,tw=(int)x.size()-(int)y.size()+1,b=(int)y.size()-1;
    reverse(y.begin(),y.end());
    k=1; for(;k<=o;k<<=1) ;
    for(;x.size()<k;x.pb(0)) ;
    for(;y.size()<k;y.pb(0)) ;
    ntt(x,0); ntt(y,0);
    for(int i=0;i<k;++i) x[i]=1ll*x[i]*y[i]%Md;
    ntt(x,-1);
    for(int i=b;i<k;++i) x[i-b]=x[i];
    for(;x.size()>tw;x.pop_back()) ;
    return x; 
}

int f[N][N],cc,o[N];
#define ls (d<<1)
#define rs (d<<1)|1
vi F[N<<2],G[N<<2];

void build(int l,int r,int d) {
    if(l==r) { 
        F[d].clear(); F[d].resize(md[o[l]]); 
        for(int i=1;i<=md[o[l]];++i) F[d][i-1]=f[o[l]][i];
        return ;
    }
    int mid=(l+r)>>1;
    build(l,mid,ls); build(mid+1,r,rs);
    if(d!=1 && cc>1) F[d]=mul(F[ls],F[rs]);
}

int P;
void solve(int l,int r,int d) {
    if(l==r) {  
        for(int i=0,w;i<md[o[l]];++i) {
            f[P][i+2]=(f[P][i+2]+(w=1ll*G[d][i]*F[d][i]%Md*(i+1)%Md))%Md;
            ans=(ans+1ll*(sz[P]-1-sz[o[l]])*w)%Md;
        }
        return ;
    }
    int mid=(l+r)>>1;
    G[ls]=dmul(G[d],F[rs]);
    G[rs]=dmul(G[d],F[ls]);
    solve(l,mid,ls); solve(mid+1,r,rs);
}

void dfs1(int p,int fa) {
    if(sz[p]==1) { f[p][1]=1; return ; }
    for(auto u:v[p]) if(u!=fa) dfs1(u,p);
    cc=0; int s=0;
    for(auto u:v[p]) if(u!=fa) o[++cc]=u,s+=md[u];
    if(cc==2) {
        for(int i=1,w,w1,w2;i<=md[o[1]];++i) {
            for(int j=1;j<=md[o[2]];++j) {
                w=inv[i+j];
                f[p][i+1]=(f[p][i+1]+(w1=1ll*i*f[o[1]][i]%Md*f[o[2]][j]%Md*w%Md))%Md;
                f[p][j+1]=(f[p][j+1]+(w2=1ll*j*f[o[1]][i]%Md*f[o[2]][j]%Md*w%Md))%Md;
                ans=(ans+1ll*(sz[p]-1-sz[o[1]])*w1)%Md;
                ans=(ans+1ll*(sz[p]-1-sz[o[2]])*w2)%Md;
            }
        }
        return ;
    }
    build(1,cc,1);
    G[1].resize(s);
    for(int i=0;i<G[1].size();++i) G[1][i]=inv[i+cc];
    P=p; solve(1,cc,1);
}

void wk() {
    scanf("%d",&n);
    inv[1]=1; for(int i=2;i<=n;++i) inv[i]=1ll*inv[Md%i]*(Md-Md/i)%Md;
    for(int i=1;i<=n;++i) v[i].clear();
    for(int i=1,x,y;i<n;++i) scanf("%d%d",&x,&y),v[x].pb(y),v[y].pb(x);
    dfs0(1,0);
    ans=0; memset(f,0,sizeof f); dfs1(1,0);
    printf("%d\n",ans);
}

signed main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    int c,t; scanf("%d%d",&c,&t);

    for(;t--;) wk();

    return 0;
}