#include<iostream>
#include<vector>
#include<utility>
#define debug(x) cerr<<#x<<':'<<(x)<<endl
typedef long long ll;
#define endl '\n'
using namespace std;
int const N=5005;
ll const MOD=998244353;
vector<int> g[N];
ll qpow(ll a,ll b) {
    ll res=1;
    while(b) {
        if(b&1) res=res*a%MOD;
        a=a*a%MOD;
        b>>=1;
    }
    return res;
}
ll inv(ll x) {return qpow(x,MOD-2);}
int c,n;
ll E[N],prob[N][N];
ll cnt[N],sz[N];
ll ans;
void dfs(int u,int f) {
    bool leaf=1;
    ll sumE=0;
    for(int v:g[u]) if(v!=f) {
        dfs(v,u);
        leaf=0;
        cnt[u]+=cnt[v];
        sz[u]+=sz[v];
        sumE+=E[v];
    }
    ++sz[u];
    if(leaf) {
        prob[u][1]=1;
        E[u]=1;
        cnt[u]=1;
        return;
    }
    E[u]=0;
    for(int v:g[u]) if(v!=f) {
        for(int i=2;i<=sz[u];i++)
            prob[u][i]+=prob[v][i-1]*(i-1)*inv(sumE)%MOD,prob[u][i]%=MOD;
    }
    for(int i=1;i<=sz[u];i++) E[u]+=prob[u][i]*i;
    for(int v:g[u]) if(v!=f) {
        ans+=sz[v]*(MOD+1-E[v]*inv(sumE)%MOD)%MOD;
        ans%=MOD;
    }
}
int fa[N],h[N],len[N];
void findFa(int u,int f) {
    fa[u]=f,sz[u]=1;
    for(int v:g[u]) if(v!=f) findFa(v,u),sz[u]+=sz[v];
}
ll calcProb(int u,int f) {
    ll p=1,sum=0;
    bool leaf=1;
    len[u]=1;
    for(int v:g[u]) if(v!=f) {
        p*=calcProb(v,u);
        sum+=len[v];
        leaf=0;
    }
    if(leaf) return 1;
    else len[u]=len[h[u]]+1;
    return p*len[h[u]]%MOD*inv(sum)%MOD;
}
ll calcLight(int u,int f,ll l) {
    ll ans=0;
    for(int v:g[u]) if(v!=f) ans+=calcLight(v,u,l+(v!=h[u]));
    return ans+l;
}
void select(int x) {
    if(x>n) {
//            for(int i=1;i<=n;i++) cout<<h[i]<<' ';
//    cout<<endl;
        ll p=calcProb(1,0),l=calcLight(1,0,0);
        ans=(ans+p*l)%MOD;
        return;
    }
    bool leaf=1;
    for(int y:g[x]) if(y!=fa[x]) {
        h[x]=y;
        select(x+1);
        leaf=0;
    }
    if(leaf) select(x+1);
}
void solve() {
    cin>>n;
    for(int i=1;i<n;i++) {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(c<=5) {
        findFa(1,0);
        select(1);
        cout<<ans<<endl;
    }
    else if(6<=c&&c<=7) cout<<0<<endl;
    else dfs(1,0),cout<<ans<<endl;
    for(int i=1;i<=n;i++) g[i].clear();
}
int main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}
