#include<bits/stdc++.h>
using namespace std;
const int mod=998'244'353;
struct modint{
    int v;
    modint(int v=0):v(v){}
    modint operator+(const modint o)const{
        int t=v+o.v;
        if(t>=mod) t-=mod;
        return t;
    }
    modint operator-(const modint o)const{
        int t=v-o.v;
        if(t<0) t+=mod;
        return t;
    }
    modint operator*(const modint o)const{
        return 1ll*v*o.v%mod;
    }
};
modint qpow(modint a,int b){
    modint ans=1;
    while(b){
        if(b&1) ans=ans*a;
        a=a*a;
        b>>=1;
    }
    return ans;
}
const int N=5e3;
modint fac[N+2],inv[N+2];
void prework(){
    fac[0]=1;
    for(int i=1;i<=N;i++){
        fac[i]=fac[i-1]*i;
    }
    inv[N]=qpow(fac[N],mod-2);
    for(int i=N;i>=1;i--){
        inv[i-1]=inv[i]*i;
    }
    for(int i=1;i<=N;i++){
        inv[i]=inv[i]*fac[i-1];
    }
}
int n;
modint ans;
vector<int> e[N+2];
modint f[N+2][N+2];
modint g1[N+2],h1[N+2],g2[N+2],h2[N+2],g3[N+2],h3[N+2];
int siz[N+2],dep[N+2];
void dfs(int u,int fa){
    siz[u]=1;
    dep[u]=1;
    for(int v:e[u]) if(v!=fa){
        dfs(v,u);
        siz[u]+=siz[v];
        dep[u]=max(dep[u],dep[v]+1);
        ans=ans+siz[v];
    }
    for(int k=0;k<dep[u];k++){
        g1[0]=1;
        int now=1;
        for(int v:e[u]) if(v!=fa){
            for(int i=1;i<=dep[v];i++){
                for(int j=0;j<=now;j++){
                    h1[i+j]=h1[i+j]+g1[j]*f[v][i];
                    h2[i+j]=h2[i+j]+g2[j]*f[v][i]+(i==k?g1[j]*f[v][i]:0);
                    h3[i+j]=h3[i+j]+g3[j]*f[v][i]+(i==k?g1[j]*f[v][i]*siz[v]:0);
                }
            }
            now+=dep[v];
            for(int i=0;i<=now;i++){
                g1[i]=h1[i];
                h1[i]=0;
                g2[i]=h2[i];
                h2[i]=0;
                g3[i]=h3[i];
                h3[i]=0;
            }
        }
        for(int i=0;i<=now;i++){
            f[u][k+1]=f[u][k+1]+g2[i]*k*inv[i];
            ans=ans-g3[i]*k*inv[i];
            g1[i]=g2[i]=g3[i]=0;
        }
    }
    if(siz[u]==1){
        f[u][1]=1;
    }
    // cerr<<u<<endl;
    // for(int i=1;i<=siz[u];i++){
    //     cerr<<i<<" "<<f[u][i].v<<endl;
    // }
    // cerr<<ans.v<<endl;
}
void init(){
    ans=0;
    for(int i=1;i<=n;i++){
        e[i].clear();
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            f[i][j]=0;
        }
    }
}
void solve(){
    cin>>n;
    init();
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    dfs(1,0);
    cout<<ans.v<<"\n";
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    prework();
    cin.tie(0)->sync_with_stdio(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        solve();
    }
    return 0;
}