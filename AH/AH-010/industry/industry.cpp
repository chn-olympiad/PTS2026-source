#include <bits/stdc++.h>
#define pb push_back
using namespace std;
typedef long long ll;

const int N=1e5+5;
int C;
int n,q;
vector<int> v[N];

namespace sub1 {
    void solve() {
        int x;
        for(int i=1;i<=n;++i) if((int)v[i].size()==n-1) x=i;
        scanf("%d",&q);
        for(int i=1,s,t,ox,oy,r;i<=q;++i) {
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            vector<int> aa,bb;
            if(ox==0) aa=(vector<int>){s}; 
            else {
                if(s!=x && t!=x) {
                    if(s==t) aa=vector<int>{s};
                    else aa=vector<int>{s,x,t};
                }
                else {
                    aa=vector<int>{x};
                    for(auto u:{s,t}) if(u!=x) aa.pb(u);
                }
            }
            if(oy==0) bb=(vector<int>){t}; 
            else {
                if(s!=x && t!=x) {
                    if(s==t) bb=vector<int>{s};
                    else bb=vector<int>{s,x,t};
                }
                else {
                    bb=vector<int>{x};
                    for(auto u:{s,t}) if(u!=x) bb.pb(u);
                }
            }
            int ans=0;
            for(auto u:aa) for(auto uu:bb) {
                int rk;
                if(u==x) rk=(uu==x?1:2);
                else rk=(uu==u?1:(uu==x?2:3));
                ans+=(rk<=r);
            }
            printf("%d\n",ans);
        }
    }
};

namespace sub2 {
    int sz[N],sn[N],top[N],d[N],fw[N];
    
    void dfs0(int p,int fa) {
        sz[p]=1; fw[p]=fa;
        for(auto u:v[p]) {
            if(u==fa) continue;
            d[u]=d[p]+1;
            dfs0(u,p);
            sz[p]+=sz[u];
            if(sz[u]>sz[sn[p]]) sn[p]=u;
        }
    }

    void dfs1(int p,int fa,int t) {
        top[p]=t;
        for(auto u:v[p]) {
            if(u==fa) continue;
            dfs1(u,p,sn[p]==u?t:u);
        }
    }

    int lca(int x,int y) {
        for(;top[x]!=top[y];) {
            if(d[top[x]]>d[top[y]]) x=fw[top[x]]; else y=fw[top[y]];
        }
        return (d[x]<d[y]?x:y);
    }

    void solve() {
        dfs0(1,0); dfs1(1,0,1);
        scanf("%d",&q);
        for(int i=1,s,t,ox,oy,r;i<=q;++i) {
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox && oy) printf("%d\n",d[s]+d[t]-d[lca(s,t)]*2+1);
            else printf("%d\n",(ox||oy||s==t));
        }
    }   
};

namespace sub3 {
    const int M=2e3+5;
    int rk[M][M],d[M],fw[M],kk[M],sz[M];
    typedef vector<int> vi;
    typedef pair<vi,int> pr;
    priority_queue<pr,vector<pr>,greater<pr> > qq;

    vi g[M]; bool ok[M];
    void dfs(int p,int fa) {
        ok[p]=true; fw[p]=fa;
        for(auto u:v[p]) {
            if(u==fa) continue;
            dfs(u,p); ok[p]=false; ++d[p];
        }
    }

    void rot(int p) {
        for(int i=1;i<=n;++i) g[i].clear();
        fw[p]=0; dfs(p,0); vi la=vi(); int o=1,h=1;
        for(int i=1;i<=n;++i) if(!d[i]) qq.push((pr){g[i],i});
        for(;!qq.empty();) {
            auto it=qq.top(); qq.pop();
            int ps=it.second; 
            if(it.first!=la) o=h; ++h;
            kk[it.second]=o; la=it.first;
            if(!fw[ps]) break;
            --d[fw[ps]]; 
            g[fw[ps]].pb(o);
            if(!d[fw[ps]]) {
                int oo=fw[ps];
                sort(g[oo].rbegin(),g[oo].rend());
                qq.push((pr){g[oo],oo});
            }
        }
        memset(sz,0,sizeof sz);
        for(int i=1;i<=n;++i) ++sz[kk[i]];
        for(int i=1;i<=n;++i) kk[i]=kk[i]+sz[kk[i]]-1;
        for(int i=1;i<=n;++i) rk[p][i]=n-kk[i]+1;
    }

    void solve() {
        for(int i=1;i<=n;++i) rot(i);
        scanf("%d",&q);
        for(int i=1,s,t,ox,oy,r;i<=q;++i) {
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            printf("%d\n",rk[s][t]<=r);
        }
    }
};

namespace sub4 {
    void solve() {
        
    }
};

void wk() {
    scanf("%d",&n);
    for(int i=1,x,y;i<n;++i) {
        scanf("%d%d",&x,&y);
        v[x].pb(y); v[y].pb(x);
    }
    if(C==1) { sub1::solve(); return ; }
    if(C==2) { sub2::solve(); return ; }
    if(5<=C && C<=8) { sub3::solve(); return ; }
    if(C<=11) { sub4::solve(); return ; }
}

signed main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    scanf("%d",&C);

    wk();

    return 0;
}

// bye.