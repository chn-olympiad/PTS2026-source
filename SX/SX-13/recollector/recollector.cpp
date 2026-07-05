#include <bits/stdc++.h>
using namespace std;
using ll=long long;
const ll MOD = 998244353;
const int N = 5050;
ll gcd(ll x,ll y){return x%y?gcd(y,x%y):y;}
struct dist {
    ll up=0,down=1;
    void update() {
        int base=gcd(up,down);
        up/=base;
        down/=base;
    }
    dist operator* (dist other) {
        dist res=dist{up*other.up,down*other.down};
        res.update();
        return res;
    }
    dist operator+ (dist other) {
        dist res={up*other.down+down*other.up,down*other.down};
        res.update();
        return res;
    }
    ll getMOD() {
        for(int i=0;i<=MOD;i+=16) {
            if(i*down%MOD==up) return i;
            if((i+1)*down%MOD==up) return (i+1);
            if((i+2)*down%MOD==up) return (i+2);
            if((i+3)*down%MOD==up) return (i+3);
            if((i+4)*down%MOD==up) return (i+4);
            if((i+5)*down%MOD==up) return (i+5);
            if((i+6)*down%MOD==up) return (i+6);
            if((i+7)*down%MOD==up) return (i+7);
            if((i+8)*down%MOD==up) return (i+8);
            if((i+9)*down%MOD==up) return (i+9);
            if((i+10)*down%MOD==up) return (i+10);
            if((i+11)*down%MOD==up) return (i+11);
            if((i+12)*down%MOD==up) return (i+12);
            if((i+13)*down%MOD==up) return (i+13);
            if((i+14)*down%MOD==up) return (i+14);
            if((i+15)*down%MOD==up) return (i+15);
        }
    }
}ans;
int c,t;
std::vector<int> vt[N];
int siz[N],len[N],son[N],father[N];
bool f[N];
int n;
void dfs1(int u,int fa) {
    ++siz[u];
    for(auto v : vt[u]) {
        if(v==fa) continue;
        father[v]=u;
        dfs1(v,u);
        siz[u]+=siz[v];
    }
}
dist p;
void dfs3(int u,int fa) {//calc p
    len[u]=1;
    int sum=0;
    for(auto v : vt[u]) {
        if(v==fa) continue;
        dfs3(v,u);
    }
    len[u]+=len[son[u]];
    for(auto v : vt[u]) {
        if(v==fa) continue;
        sum+=len[v];
    }
    if(son[u]) {
        p=p*dist{len[son[u]],sum};
    }
}
int dfs4(int u,int fa) {//get answer
    int res=0;
    res+=siz[u]-siz[son[u]]-1;
    for(auto v : vt[u]) {
        if(v==fa) continue;
        res+=dfs4(v,u);
    }
    return res;
}
void dfs2(int u) {
    if(u==n+1) {
        p={1,1};
        dfs3(1,0);
        ans=ans+p*dist{dfs4(1,0),1};
    }
    for(auto v : vt[u]) {
        if(v==father[u]) continue;
        son[u]=v;
        dfs2(u+1);
    }
    if(vt[u].size()==1) dfs2(u+1);
}
void solve() {//no forget to init
    scanf("%d",&n);
    for(int i=1;i<n;i++) {
        int u,v;
        scanf("%d%d",&u,&v);
        vt[u].push_back(v);
        vt[v].push_back(u);
    }
    dfs1(1,0);
    dfs2(1);
    printf("%lld\n",ans.getMOD());
    for(int i=0;i<=n;i++) {
        vt[i].clear();
        siz[i]=son[i]=len[i]=father[i]=0;
        ans=dist{0,1};
    }

}
int main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&t);
    for(int i=1;i<=t;i++) {
        solve();
    }
    return 0;
}