#include<bits/stdc++.h>
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x)
const int maxn=5000+10;
const int mod=998244353;
// bool st;
int n,f[maxn][maxn],iv[maxn],pre[maxn][maxn],suf[maxn][maxn],t[maxn],p[2][maxn],tmp[2][maxn],res,sz[maxn],d[maxn];
vector<int> g[maxn],now;
void add(int &x,int y){
    x+=y;
    if(x>=mod) x-=mod;
}
int quickpow(int x,int y){
    int p=1;
    for(int i=y;i;i>>=1) p=1ll*p*((i&1)?x:1)%mod,x=1ll*x*x%mod;
    return p;
}
int inv(int x){
    return quickpow(x,mod-2);
}
void prework(){
    for(int i=1;i<=5000;i++) iv[i]=inv(i);
}
void dfs(int u,int fa){
    sz[u]=1,d[u]=1;
    int cnt=0;
    vector<int> s;
    for(int v:g[u]){
        if(v==fa) continue;
        cnt++,dfs(v,u),s.pb(v),d[u]=max(d[u],d[v]+1),sz[u]+=sz[v];
    }
    if(s.empty()) return f[u][1]=1,void();
    add(res,sz[u]-1);
    for(int i=0;i<=n;i++) p[0][i]=p[1][0]=0;
    int now=0;
    pre[0][0]=1;
    for(int i=0;i<cnt;i++){
        int v=s[i];
        for(int j=0;j<=now+sz[v];j++) t[j]=0;
        for(int j=0;j<=now;j++){
            for(int k=0;k<=sz[v];k++) add(t[j+k],1ll*pre[i][j]*f[v][k]%mod);
        }
        now+=sz[v];
        for(int j=0;j<=now;j++) pre[i+1][j]=t[j];
    }
    // cerr<<"pre:"<<endl;
    // for(int i=1;i<=cnt;i++,cerr<<endl){
    //     for(int j=0;j<=n;j++) cerr<<pre[i][j]<<" ";
    // }
    now=0;
    for(int i=0;i<=n;i++) suf[cnt+1][i]=(i==0);
    for(int i=cnt-1;~i;i--){
        int v=s[i];
        for(int j=0;j<=now+sz[v];j++) t[j]=0;
        for(int j=0;j<=now;j++){
            for(int k=0;k<=sz[v];k++) add(t[j+k],1ll*suf[i+2][j]*f[v][k]%mod);
        }
        now+=sz[v];
        for(int j=0;j<=now;j++) suf[i+1][j]=t[j];
    }
    // cerr<<"suf:"<<endl;
    // for(int i=1;i<=cnt;i++,cerr<<endl){
    //     for(int j=0;j<=n;j++) cerr<<suf[i][j]<<" ";
    // }
    int presz=0,sufsz=sz[u]-1;
    for(int i=1;i<=cnt;i++){
        int v=s[i-1];
        sufsz-=sz[v];
        for(int j=0;j<=presz+sufsz;j++) t[j]=0;
        for(int j=0;j<=presz;j++){
            for(int k=0;k<=sufsz;k++) add(t[j+k],1ll*pre[i-1][j]*suf[i+1][k]%mod);
        }
        for(int j=1;j<=sz[v];j++){
            for(int k=0;k<=presz+sufsz;k++) add(f[u][j+1],1ll*j*iv[j+k]%mod*f[v][j]%mod*t[k]%mod);
        }
        presz+=sz[v];
    }
    // cerr<<u<<":"<<endl;
    // for(int i=1;i<=n;i++) cerr<<f[u][i]<<" ";
    // cerr<<endl;
    p[0][0]=1,now=0;
    for(int v:s){
        for(int i=0;i<=now+sz[v];i++) tmp[0][i]=tmp[1][i]=0;
        for(int i=0;i<=now;i++){
            for(int j=0;j<=sz[v];j++){
                add(tmp[0][i+j],1ll*p[0][i]*f[v][j]%mod);
                add(tmp[1][i+j],1ll*sz[v]*j%mod*f[v][j]%mod*p[0][i]%mod);
                add(tmp[1][i+j],1ll*p[1][i]*f[v][j]%mod);
            }
        }
        now+=sz[v];
        for(int i=0;i<=now;i++) p[0][i]=tmp[0][i],p[1][i]=tmp[1][i];
    }
    for(int i=0;i<=now;i++) add(res,mod-1ll*iv[i]*p[1][i]%mod);
}
// bool ed;
void solve(){
    cin>>n,res=0;
    for(int i=1,u,v;i<n;i++) cin>>u>>v,g[u].pb(v),g[v].pb(u);
    dfs(1,1),cout<<res<<endl;
    for(int i=1;i<=n;i++) g[i].clear();
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) f[i][j]=0;
}
int main(){
    FileIO("recollector");
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int o=0,t=1;
    cin>>o>>t,prework();
    while(t--) solve();
    // cerr<<abs(&st-&ed)/1024.0/1024.0<<"MB"<<endl;
    return 0;
}
/*
g++ -std=c++14 -O2 recollector.cpp -o recollector
./recollector
*/