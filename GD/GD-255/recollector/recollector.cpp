#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5005,mod=998244353,inv3=(mod+1)/3;
void mo(int &x){
    x=(x>=mod?x-mod:x);
}
int ksm(int x,int y=mod-2){
    int res=1;
    while(y){
        if(y&1) res=1ll*res*x%mod;
        x=1ll*x*x%mod;
        y>>=1;
    }
    return res;
}
int inv[N];
void init(){
    int n=5000;
    inv[1]=1;
    for(int i=2;i<=n;i++)
        inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
}
int f[N][N],g[N],pre[N][N],suf[N][N];
vector<int>e[N];
ll tmp[N];
void mul(int *f,int *g,int *h,int n,int m){
    for(int i=0;i<=n+m;i++) tmp[i]=0;
    for(int i=0;i<=n;i++)
        for(int j=0;j<=m;j++)
            (tmp[i+j]+=1ll*f[i]*g[j])%=mod;
    for(int i=0;i<=n+m;i++) h[i]=tmp[i];
}
int siz[N],dep[N];
int res;
namespace NTT{
    int tf[N<<2],tg[N<<2],rev[N<<2];
    void Getrev(int n){
        for(int i=1;i<n;i++)
            rev[i]=((rev[i>>1]>>1)|((i&1)*n/2));
    }
    void NTT(int *f,int n,int tp){
        for(int i=0;i<n;i++)
            if(i<rev[i]) swap(f[i],f[rev[i]]);
        for(int len=2;len<=n;len<<=1){
            int mid=(len>>1),w0=ksm(tp==1?3:inv3,(mod-1)/len);
            for(int L=0;L<n;L+=len){
                for(int i=L,w=1,j=L+mid;i<L+mid;i++,j++,w=1ll*w*w0%mod){
                    int x=f[i],y=1ll*f[j]*w%mod;
                    mo(f[i]=x+y),mo(f[j]=x-y+mod);
                }
            }
        }
    }
    int tmp[N<<2];
    void times(int *f,int *g,int *h,int n,int m){
        if(n<=32||m<=32){
            mul(f,g,h,n,m);
            return;
        }
        int lim=1;
        while(lim<=n+m+1) lim<<=1;
        Getrev(lim);
        for(int i=0;i<=n;i++) tf[i]=f[i];
        for(int i=n+1;i<lim;i++) tf[i]=0;
        for(int i=0;i<=m;i++) tg[i]=g[i];
        for(int i=m+1;i<lim;i++) tg[i]=0;
        NTT(tf,lim,1);
        NTT(tg,lim,1);
        for(int i=0;i<lim;i++)
            tf[i]=1ll*tf[i]*tg[i]%mod;
        NTT(tf,lim,-1);
        int inv=ksm(lim);
        for(int i=0;i<=n+m;i++) h[i]=1ll*tf[i]*inv%mod;
    }
}
int h[N];
int pmx[N],smx[N];
void dfs(int u,int fa){
    dep[u]=1,siz[u]=1;
    for(int v:e[u]){
        if(v==fa) continue;
        dfs(v,u);
        dep[u]=max(dep[u],dep[v]+1);
        siz[u]+=siz[v];
    }
    if(siz[u]==1){
        f[u][1]=1;
        return;
    }
    int lst=0,nx=1;
    for(int v:e[u]){
        if(v==fa) continue;
        if(lst==0) pre[v][0]=1;
        else mul(pre[lst],f[lst],pre[v],nx,dep[lst]);
        pmx[v]=nx;
        lst=v,nx+=dep[v];
    }
    reverse(e[u].begin(),e[u].end());
    lst=0,nx=1;
    for(int v:e[u]){
        if(v==fa) continue;
        if(lst==0) suf[v][0]=1;
        else mul(suf[lst],f[lst],suf[v],nx,dep[lst]);
        smx[v]=nx;
        lst=v,nx+=dep[v];
    }
    reverse(e[u].begin(),e[u].end());
    for(int v:e[u]){
        if(v==fa) continue;
        NTT::times(pre[v],suf[v],h,pmx[v],smx[v]);
        for(int x=1;x<=dep[v];x++){
            for(int y=0;y<=pmx[v]+smx[v];y++){
                int cur=(1ll*f[v][x]*h[y]%mod)*(1ll*x*inv[x+y]%mod)%mod;
                mo(f[u][x+1]+=cur);
                res=(res+1ll*cur*siz[v])%mod;
            }
        }
    }
}
void solve(){
    int n;
    cin>>n;
    for(int i=1;i<=n;i++)
        e[i]=e[0];
    for(int i=1;i<=n;i++){
        for(int j=0;j<=n;j++)
            f[i][j]=pre[i][j]=suf[i][j]=0;
        g[i]=0;
    }
    for(int i=1,x,y;i<n;i++){
        scanf("%d%d",&x,&y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    res=0;
    dfs(1,0);
    res=mod-res;
    for(int i=2;i<=n;i++)
        mo(res+=siz[i]);
    cout<<res<<endl;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init();
    int c,t;
    cin>>c>>t;
    for(;t;--t) solve();
}