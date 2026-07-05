#include<bits/stdc++.h>
using namespace std;int read();
typedef long long ll;
const int N=5005,mod=998244353;
int n,col[N],mxd[N],fa[N];ll inv[N];
ll res,g[N],h[N];int f[N][N];
vector<int> v[N];
void dfs(int t){
    mxd[t]=1,col[t]=1;
    vector<int> V;
    for(auto i:v[t]){
        if(fa[t]==i) continue;
        V.emplace_back(i);
        fa[i]=t;dfs(i);
        col[t]+=col[i];
        mxd[t]=max(mxd[t],1+mxd[i]);
    }v[t]=V;V.clear();
}
ll qpow(ll x,ll y){
    ll z=1;while(y){
        if(y&1) z=z*x%mod;
        x=x*x%mod,y>>=1;
    }return z;
}
void solve(int t){
    if(!v[t].size()){
        f[t][1]=1;return;}
    for(auto i:v[t]){
        solve(i);}
    int nw=0;g[0]=1;
    for(int i=1;i<=n;i++) g[i]=0;
    for(auto i:v[t]){
        for(int j=nw;j>=0;j--){
            ll w=g[j];g[j]=0;
            for(int k=1;k<=mxd[i];k++){
                g[j+k]=(g[j+k]+w*f[i][k])%mod;}
        }nw+=mxd[i];
    }
    for(auto i:v[t]){
        for(int j=0;j<=nw;j++) h[j]=g[j];
        int m=mxd[i];nw-=m;
        ll ml=qpow(f[i][m],mod-2);
        for(int j=nw;j>=0;j--){
            ll w=h[j+m]*ml%mod;
            for(int k=1;k<=m;k++){
                ll lw=w*f[i][k]%mod;
                h[j+k]=(h[j+k]+mod-lw)%mod;
                //cout<<j<<' '<<k<<' '<<lw<<'\n';
                lw=lw*(1ll*k*inv[j+k]%mod)%mod;
                f[t][k+1]=(f[t][k+1]+lw)%mod;
                res=(res+lw*col[i])%mod;
            }
        }
        nw+=m;
    }
    /*cout<<t<<":\n";
    for(int i=1;i<=mxd[t];i++)
        cout<<f[t][i]<<' ';
    cout<<'\n';
    cout<<res<<'\n';*/
}
void init(int o){
    inv[0]=inv[1]=1;
    for(int i=2;i<=o;i++){
        inv[i]=inv[i-(mod%i)]*(mod/i+1)%mod;}
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init(N-2);read();
    int T=read();while(T--){
        n=read();res=0;
        for(int i=0;i<=n;i++){
            v[i].clear();
            col[i]=mxd[i]=fa[i]=g[i]=h[i]=0;
            for(int j=1;j<=n;j++)
                f[i][j]=0;
        }
        for(int i=1;i<n;i++){
            int x=read();int y=read();
            v[x].emplace_back(y);
            v[y].emplace_back(x);
        }dfs(1);solve(1);
        ll tot=0;
        for(int i=2;i<=n;i++) tot=(tot+col[i])%mod;
        res=(tot+mod-res)%mod;
        printf("%lld\n",res);
    }
    return 0;
}
int read(){
    int Ca=0;char Cr=' ';
    while(Cr<'0' || Cr>'9'){Cr=getchar();}
    while(Cr>='0' && Cr<='9'){Ca=Ca*10+(Cr-'0');Cr=getchar();}
    return Ca;
}
