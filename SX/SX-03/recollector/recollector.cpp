#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;
const int N=5005,mod=998244353;
vector <int> ve[N];
int n,fa[N],ans,siz[N],f[N][N],len[N],g[N],h[N],w[N];
int fac[N],infac[N],inv[N];
int ksm(int a,int b){
    int res=1;
    while(b){
        if(b&1) res=1ll*res*a%mod;
        b>>=1,a=1ll*a*a%mod;
    }
    return res;
}
void add(int &a,int b){
    a+=b;
    if(a>=mod) a-=mod;
}
int ad(int a,int b){
    a+=b;
    if(a>=mod) a-=mod;
    return a;
}
void init(int u,int fat){
    fa[u]=fat,siz[u]=1,len[u]=1;
    for(auto v:ve[u]){
        if(v==fat) continue;
        init(v,u);
        siz[u]+=siz[v];
        len[u]=max(len[u],len[v]+1);
    }
}
void dfs(int u){
    if(ve[u].size()==1&&u!=1) return f[u][1]=1,void();
    vector <int> c;
    c.pb(0);
    for(auto v:ve[u]){
        if(v==fa[u]) continue;
        dfs(v);
        c.pb(v);
    }
    int cnt=int(c.size())-1,sl=0;
    g[0]=1;
    for(int k=1;k<=cnt;k++){
        int v=c[k];
        for(int j=0;j<=sl;j++) h[j]=g[j];
        for(int j=0;j<=sl+len[v];j++) g[j]=0;
        for(int i=1;i<=len[v];i++) for(int j=0;j<=sl;j++) add(g[i+j],1ll*f[v][i]*h[j]%mod);
        sl+=len[v];
    }
    for(int k=1;k<=cnt;k++){
        int v=c[k];
        for(int j=0;j<=sl;j++) h[j]=g[j],w[j]=0;
        int p=ksm(f[v][len[v]],mod-2);
        for(int i=sl;i>=len[v];i--){
            for(int j=1;j<len[v];j++) add(h[i],mod-1ll*f[v][j]*w[i-j]%mod);
            w[i-len[v]]=1ll*h[i]*p%mod;
        }
        for(int i=1;i<=len[v];i++){
            for(int j=0;j<=sl-len[v];j++){
                int val=1ll*f[v][i]*w[j]%mod*i%mod*inv[i+j]%mod;
                add(f[u][i+1],val);
                add(ans,1ll*val*(siz[u]-siz[v]-1)%mod);
            }
        }
    }
}
void solve(){
    cin>>n,ans=0;
    memset(f,0,sizeof f);
    for(int i=1;i<=n;i++) ve[i].clear();
    fac[0]=infac[0]=1;
    for(int i=1;i<=n;i++) fac[i]=1ll*fac[i-1]*i%mod;
    infac[n]=ksm(fac[n],mod-2);
    for(int i=n-1;i>=1;i--) infac[i]=1ll*infac[i+1]*(i+1)%mod;
    for(int i=1;i<=n;i++) inv[i]=1ll*infac[i]*fac[i-1]%mod;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        ve[u].pb(v);
        ve[v].pb(u);
    }
    init(1,0);
    dfs(1);
    // for(int u=1;u<=n;u++){
    //     for(int i=1;i<=n;i++) cout<<f[u][i]<<' ';
    //     cout<<endl;
    // }
    cout<<ans<<endl;
}
signed main(){
    File("recollector");
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,T=1;
    cin>>c>>T;
    while(T--) solve();
    return 0;
}
/*
ulimit -v 1024000
ulimit -s 1024000
g++ -std=c++14 -O2 -static -Wall -Wextra -Wshadow recollector.cpp -o recollector
time ./recollector
diff -ZB recollector.out recollector.ans
./recollector <recollector2.in >recollector2.out
diff -ZB recollector2.out recollector2.ans
./recollector <recollector3.in >recollector3.out
diff -ZB recollector3.out recollector3.ans
./recollector <recollector4.in >recollector4.out
diff -ZB recollector4.out recollector4.ans
./recollector <recollector5.in >recollector5.out
diff -ZB recollector5.out recollector5.ans
./recollector <recollector6.in >recollector6.out
diff -ZB recollector6.out recollector6.ans
./recollector <recollector7.in >recollector7.out
diff -ZB recollector7.out recollector7.ans
time ./recollector <recollector7.in >recollector7.out

*/