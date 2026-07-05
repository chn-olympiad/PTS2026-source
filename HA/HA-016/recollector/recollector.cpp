#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
inline ll read(){
    ll n=0; int f=1;
    char c=getchar();
    while(c<'0'||c>'9') {if(c=='-') f=-1; c=getchar();}
    while(c>='0'&&c<='9') n=(n<<1)+(n<<3)+c-'0',c=getchar();
    return n*f;
}
const int N=5005,mod=998244353;
inline ll qpow(ll base,int b){
    ll res=1;
    while(b){
        if(b&1) res=res*base%mod;
        base=base*base%mod;
        b>>=1;
    }
    return res;
}
int rev[N<<1];
inline void NTT(ull *f,int n,int on){
    for(int i=0;i<n;i++){
        rev[i]=rev[i>>1]>>1|((i&1)*(n>>1));
        if(i<rev[i]) swap(f[i],f[rev[i]]);
    }
    for(int h=2;h<=n;h<<=1){
        ull gn=qpow(3,(mod-1)/h*(on==1 ? 1 : h-1));
        for(int i=0;i<n;i+=h){
            ull g=1;
            for(int j=i;j<i+(h>>1);j++,g=g*gn%mod){
                ull s=f[j],t=f[j+(h>>1)]*g%mod;
                f[j]=s+t;
                f[j+(h>>1)]=s+mod-t;
            }
        }
    }
    for(int i=0;i<n;i++) f[i]%=mod;
    if(on==-1){
        ull inv_=qpow(n,mod-2);
        for(int i=0;i<n;i++) f[i]=f[i]*inv_%mod;
    }
}
ull poly[8192],ta[8192],tb[8192];
inline void conv(ll *A,int la,ll *B,int lb){
    if(1ll*la*lb <= max(la,lb)*40){
        for(int i=0;i<=la+lb;i++) poly[i]=0;
        for(int i=0;i<=la;i++){
            for(int j=0;j<=lb;j++){
                poly[i+j]=(poly[i+j]+A[i]*B[j])%mod;
            }
        }
        return;
    }
    int len=1;
    while(len<=la+lb) len<<=1;
    for(int i=0;i<=la;i++) ta[i]=A[i];
    for(int i=0;i<=lb;i++) tb[i]=B[i];
    NTT(ta,len,1);
    NTT(tb,len,1);
    for(int i=0;i<len;i++) poly[i]=ta[i]*tb[i]%mod,ta[i]=tb[i]=0;
    NTT(poly,len,-1);
}
ll inv[N];
inline void init_inv(int n){
    inv[1]=1;
    for(int i=2;i<=n;i++) inv[i]=inv[mod%i]*(mod-mod/i)%mod;
}
int n;
vector<int> to[N];
int sz[N];
ll ans=0;
ll pf[N][N],ps[N][N];
ll f[N][N];
void dfs1(int u,int fa){
    sz[u]=1;
    for(auto v:to[u]){
        if(v==fa) continue;
        dfs1(v,u);
        sz[u]+=sz[v];
    }
    if(sz[u]==1){
        f[u][1]=1;
        return;
    }
    static int idx[N]; int cnt=0;
    for(auto v:to[u]){
        if(v==fa) continue;
        idx[++cnt]=v;
    }
    pf[0][0]=1;
    for(int x=1,tot=0;x<=cnt;x++){
        int v=idx[x];
        for(int i=0;i<=tot+sz[v];i++) pf[x][i]=0;
        for(int i=0;i<=tot;i++){
            if(!pf[x-1][i]) continue;
            for(int j=0;j<=sz[v];j++){
                pf[x][i+j]=(pf[x][i+j]+pf[x-1][i]*f[v][j])%mod;
            }
        }
        tot+=sz[v];
    }
    ps[cnt+1][0]=1;
    for(int x=cnt,tot=0;x>=0;x--){
        int v=idx[x];
        for(int i=0;i<=tot+sz[v];i++) ps[x][i]=0;
        for(int i=0;i<=tot;i++){
            if(!ps[x+1][i]) continue;
            for(int j=0;j<=sz[v];j++){
                ps[x][i+j]=(ps[x][i+j]+ps[x+1][i]*f[v][j])%mod;
            }
        }
        tot+=sz[v];
    }
    for(int x=1,tot=0;x<=cnt;x++){
        int v=idx[x];
        conv(pf[x-1],tot,ps[x+1],sz[u]-sz[v]-1-tot);
        tot+=sz[v];
        for(int i=0;i<=sz[v];i++){
            if(!f[v][i]) continue;
            ll sum=0;
            for(int j=0;j<=sz[u]-sz[v]-1;j++){
                sum=(sum+inv[i+j]*poly[j])%mod;
            }
            sum=sum*f[v][i]%mod*i%mod;
            f[u][i+1]=(f[u][i+1]+sum)%mod;
            ans=(ans+sum*(sz[u]-sz[v]-1))%mod;
        }
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init_inv(N-1);
    int tc=read(),T=read();
    while(T--){
        n=read();
        for(int i=1;i<=n;i++) to[i].clear();
        memset(f,0,sizeof(f));
        for(int i=1;i<n;i++){
            int u=read(),v=read();
            to[u].push_back(v);
            to[v].push_back(u);
        }
        ans=0;
        dfs1(1,0);
        printf("%lld\n",ans);
    }

    return 0;
}