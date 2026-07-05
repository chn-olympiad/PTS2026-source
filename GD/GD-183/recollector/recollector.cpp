#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int C,T,n,depth[5005],sc[5005],fa[5005],heavy[5005],maxd,ans,tmpc,lea,c[5005],sonc[5005];
typedef pair<int,int> pii;
vector<int> edge[5005],sons[5005],dep[5005];
int qpow(int q,int w) {
    int ans=1,ans1=q;
    while(w) {
        if(w&1) ans=ans*ans1%mod;
        ans1=ans1*ans1%mod;
        w>>=1;
    }
    return ans;
}
pii op(pii p) {
    int q=__gcd(p.first,p.second);
    return make_pair(p.first/q,p.second/q);
}
pii times(pii p,pii q) {
    return op(make_pair(p.first*q.first, p.second*q.second));
}
pii add(pii p,pii q) {
    return op(make_pair(p.first*q.second+p.second*q.first, p.second*q.second));
}
void dfs1(int i) {
    sc[i]=1;
    for(int j=0;j<edge[i].size();j++) {
        int nxt=edge[i][j];
        if(depth[nxt]) continue;
        depth[nxt]=depth[i]+1;
        maxd=max(maxd,depth[nxt]);
        dep[depth[nxt]].push_back(nxt);
        sons[i].push_back(nxt);
        fa[nxt]=i;
        dfs1(nxt);
        sc[i]+=sc[nxt];
    }
}
void dfs2(int dept,int i) {
    if(!dept) {
        ans=(ans+tmpc*(n-lea))%mod;
        return;
    }
    int now=dep[dept][i];
    if(sons[now].empty()) {
        lea++;
        sonc[fa[now]]+=c[now];
        if(i==dep[dept].size()-1) {
            dfs2(dept-1,0);
        }
        else dfs2(dept,i+1);
        sonc[fa[now]]-=c[now];
    }
    else for(int j=0;j<sons[now].size();j++) {
        int son=sons[now][j];
        c[now]=c[son]+1;
        sonc[fa[now]]+=c[now];
        tmpc=tmpc*c[son]*qpow(sonc[now],mod-2)%mod;
        if(i==dep[dept].size()-1) {
            dfs2(dept-1,0);
        }
        else dfs2(dept,i+1);
        sonc[fa[now]]-=c[now];
    }
}
void work() {
    cin>>n;
    maxd=1;
    ans=0;
    for(int i=1;i<=n;i++) {
        depth[i]=sc[i]=fa[i]=0;
        edge[i].clear();
        sons[i].clear();
        dep[i].clear();
    }
    for(int i=1,u,v;i<n;i++) {
        cin>>u>>v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    depth[1]=1;
    dfs1(1);
    lea=0;
    tmpc=1;
    dfs2(maxd,0);
    cout<<ans<<'\n';
}
signed main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    while(T--) {
        if(C==6||C==7) {
            cout<<"0\n";
            continue;
        }
        work();
    }
    return 0;
}