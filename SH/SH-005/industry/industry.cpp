#include <bits/stdc++.h>
using namespace std;
int c,n,u,v,m,s,t,ox,oy,r;
vector<int> vec[100010],vh[200010];
namespace A {
    int rt,ans;
    vector<int> vx,vy,vc;
    inline void init() {
        rt=1;
        for (int i=2;i<=n;++i) if (vec[i].size()>1) rt=i;
    }
    inline int rank(int x,int y) {
        if (x==y) return 1;
        if (x==rt) return 2;
        if (y==rt) return 2;
        return 3;
    }
    inline int query() {
        ans=0;
        vx.clear();
        vy.clear();
        vc.clear();
        vc.push_back(s);
        if (s!=t) vc.push_back(t);
        if (s!=t&&s!=rt&&t!=rt) vc.push_back(rt);
        if (ox) vx=vc;
        else vx.push_back(s);
        if (oy) vy=vc;
        else vy.push_back(t);
        for (int i:vx) for (int j:vy) ans+=rank(i,j)<=r;
        return ans;
    }
}
int d[100010],dfn[100010],h[200010],sz[100010],mx1,mx2,fa[100010],anc[100010][20],cnt,lg[100010],rk[200010],rkc,p[200010],pc,bit[200010],ans[200010];
pair<int,int> st[100010][20];
basic_string<int> str[200010];
struct T {
    int v,r,id;
};
vector<T> vq[100010];
struct U {
    int x,w,id;
};
vector<U> vqq1[100010],vqq2[100010];
inline bool cmp(int a,int b) {
    return a>b;
}
inline bool cmp2(int a,int b) {
    return str[a]<str[b];
}
inline void add(int x,int y) {
    for (;x<=rkc;x+=x&-x) bit[x]+=y;
}
inline int sum(int x) {
    int ans=0;
    for (;x;x^=x&-x) ans+=bit[x];
    return ans;
}
void dfs(int u,int pre) {
    d[u]=d[pre]+1;
    sz[u]=1;
    h[u]=1;
    fa[u]=anc[u][0]=pre;
    st[dfn[u]=++cnt][0]={d[pre],pre};
    for (int v:vec[u]) if (v!=pre) dfs(v,u),sz[u]+=sz[v],h[u]=max(h[u],h[v]+1);
}
void dfs2(int u,int pre) {
    mx1=0;
    mx2=0;
    for (int v:vec[u]) if (v!=pre) {
        if (h[v]>mx1) mx2=mx1,mx1=h[v];
        else if (h[v]>mx2) mx2=h[v];
    }
    for (int v:vec[u]) if (v!=pre) {
        if (h[v]==mx1) h[v+n]=max(mx2,h[u+n])+1;
        else h[v+n]=max(mx1,h[u+n])+1;
    }
    for (int v:vec[u]) if (v!=pre) dfs2(v,u);
}
inline void init() {
    dfs(1,0);
    dfs2(1,0);
    for (int i=2;i<=n;++i) vh[h[i]].push_back(i),vh[h[i+n]].push_back(i+n);
    for (int i=2;i<=n;++i) lg[i]=lg[i>>1]+1;
    for (int j=1;(1<<j)<=n;++j) {
        for (int i=1;i+(1<<j)-1<=n;++i) st[i][j]=min(st[i][j-1],st[i+(1<<j-1)][j-1]);
        for (int i=1;i<=n;++i) anc[i][j]=anc[anc[i][j-1]][j-1];
    }
    for (int i=1;i<=n;++i) {
        pc=0;
        for (int j:vh[i]) {
            if (j<=n) {
                for (int k:vec[j]) if (k!=fa[j]) str[j]+=rk[k];
            }
            else for (int k:vec[fa[j-n]]) if (k!=j-n) {
                if (k==fa[fa[j-n]]) str[j]+=rk[fa[j-n]+n];
                else str[j]+=rk[k];
            }
            sort(str[j].begin(),str[j].end(),cmp);
            p[++pc]=j;
        }
        sort(p+1,p+pc+1,cmp2);
        for (int i=1;i<=pc;++i) if (i>1&&str[p[i]]==str[p[i-1]]) rk[p[i]]=rkc;
        else rk[p[i]]=++rkc;
    } 
}
inline int lca(int u,int v) {
    if (u==v) return u;
    u=dfn[u];
    v=dfn[v];
    if (u>v) swap(u,v);
    int x=lg[v-u];
    return min(st[u+1][x],st[v-(1<<x)+1][x]).second;
}
inline int fanc(int u,int x) {
    for (int i=0;i<=16;++i) if (x>>i&1) u=anc[u][i];
    return u;
}
inline int bsearch(int x) {
    int p=0;
    for (int i=17;~i;--i) if ((p|1<<i)<=rkc&&bit[p|1<<i]<=x) x-=bit[p|=1<<i];
    return p;
}
inline int query() {
    if (!ox&&!oy) return 0;
    if (ox&&oy) return d[s]+d[t]-2*d[lca(s,t)]+1;
    return 1;
}
void dfs3(int u,int pre) {
    if (c<=11) {
        for (auto i:vq[u]) if (i.v==u) ans[i.id]=1;
        else if (dfn[u]>dfn[i.v]&&dfn[u]<dfn[i.v]+sz[i.v]) ans[i.id]=n-sum(rk[fanc(u,d[u]-d[i.v]-1)+n])<i.r;
        else ans[i.id]=n-sum(rk[i.v])<i.r;
    }
    else for (auto i:vq[u]) {
        int k=bsearch(n-i.r),rt=lca(u,i.v);
        ans[i.id]=1;
        vqq1[i.v].push_back({k,1,i.id});
        vqq1[rt].push_back({k,-1,i.id});
        vqq2[u].push_back({k,1,i.id});
        vqq2[rt].push_back({k,-1,i.id});
    }
    for (int v:vec[u]) if (v!=pre) {
        add(rk[v],-1);
        add(rk[v+n],1);
        dfs3(v,u);
        add(rk[v],1);
        add(rk[v+n],-1);
    }
}
void dfs4(int u,int pre) {
    if (u>1) add(rk[u],1);
    for (auto i:vqq1[u]) ans[i.id]+=i.w*(sum(rkc)-sum(i.x));
    for (int v:vec[u]) if (v!=pre) dfs4(v,u);
    if (u>1) add(rk[u],-1);
}
void dfs5(int u,int pre) {
    if (u>1) add(rk[u+n],1);
    for (auto i:vqq2[u]) ans[i.id]+=i.w*(sum(rkc)-sum(i.x));
    for (int v:vec[u]) if (v!=pre) dfs5(v,u);
    if (u>1) add(rk[u+n],-1);
}
int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>c>>n;
    for (int i=1;i<n;++i) {
        cin>>u>>v;
        vec[u].push_back(v);
        vec[v].push_back(u);
    }
    if (c==1) A::init();
    else init();
    cin>>m;
    for (int i=1;i<=m;++i) {
        cin>>s>>t>>ox>>oy>>r;
        if (c==1) cout<<A::query()<<'\n';
        else if (c==2) ans[i]=query();
        else vq[s].push_back({t,r,i});
    }
    if (c>1) {
        for (int i=2;i<=n;++i) add(rk[i],1);
        dfs3(1,0);
        if (c>=12) {
            memset(bit+1,0,rkc<<2);
            dfs4(1,0);
            dfs5(1,0);
        }
        for (int i=1;i<=m;++i) cout<<ans[i]<<'\n';
    }
}