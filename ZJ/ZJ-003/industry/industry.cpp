#include <bits/stdc++.h>
using namespace std;
const int N=1e5+10;
const int P=1333331;
typedef long long ll;
const ll Mod=(ll)1e18+3;

int cid;
int n,q;
vector<int> g[N];
int dep[N],f[N],siz[N],son[N],dfn[N],num,rnk[N],top[N];
ll pp[N<<1];
int valin[N],valout[N];
pair<pair<int,int>,pair<pair<int,int>,int> > ask[N];
ll ans[N];

void dfs1(int u,int fa) {
    dep[u]=dep[fa]+1;
    f[u]=fa;
    siz[u]=1;
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs1(v,u);
        if(siz[v]>siz[son[u]]) son[u]=v;
        siz[u]+=siz[v];
    }
}

void dfs2(int u,int tp) {
    dfn[u]=++num,rnk[num]=u;
    top[u]=tp;
    if(son[u]) dfs2(son[u],tp);
    for(int v:g[u]) {
        if(v==f[u] || v==son[u]) continue;
        dfs2(v,v);
    }
}

int LCA(int u,int v) {
    while(top[u]!=top[v]) {
        if(dep[top[u]]<dep[top[v]]) swap(u,v);
        u=f[top[u]];
    }
    if(dep[u]>dep[v]) swap(u,v);
    return u;
}

int UP(int u,int k) {
    while(k) {
        if(dep[u]-dep[top[u]]>=k) return rnk[dfn[u]-k];
        k-=dep[u]-dep[top[u]]+1;
        u=f[top[u]];
    }
    return u;
}

struct Node{
    int lc,rc;
    int cnt;
    ll val;
    #define lc(x) t[x].lc
    #define rc(x) t[x].rc
    #define cnt(x) t[x].cnt
    #define val(x) t[x].val
}t[N*140];

int tot;
int rtin[N],rtout[N];
int rtson[N];

int New() {
    t[++tot]={0,0,0};
    return tot;
}

void pushup(int id) {
    cnt(id)=cnt(lc(id))+cnt(rc(id));
    val(id)=(val(lc(id))+val(rc(id)))%Mod;
}

int change(int id,int L,int R,int pos,int val) {
    int p=New();
    t[p]=t[id];
    if(L==R) {
        cnt(p)+=val;
        val(p)=(val(id)+Mod+(__int128)val*pp[L]%Mod)%Mod;
        return p;
    }
    int mid=L+R>>1;
    if(mid>=pos) lc(p)=change(lc(id),L,mid,pos,val);
    else rc(p)=change(rc(id),mid+1,R,pos,val);
    pushup(p);
    return p;
}

int queryc(int id,int L,int R,int l,int r) {
    if(!id) return cnt(id);
    if(L>=l && R<=r) return cnt(id);
    int mid=L+R>>1;
    int res=0;
    if(mid>=l) res+=queryc(lc(id),L,mid,l,r);
    if(mid+1<=r) res+=queryc(rc(id),mid+1,R,l,r);
    return res;
}

ll queryv(int id,int L,int R,int l,int r) {
    if(!id) return val(id);
    if(L>=l && R<=r) return val(id);
    int mid=L+R>>1;
    ll res=0;
    if(mid>=l) res+=queryv(lc(id),L,mid,l,r);
    if(mid+1<=r) res+=queryv(rc(id),mid+1,R,l,r);
    return res%Mod;
}

int binary(int p,int q,int L,int R) {
    if(L==R) return cnt(p)==cnt(q) && val(p)==val(q)? L+1:L;
    int mid=L+R>>1;
    if(cnt(lc(p))==cnt(lc(q)) && val(lc(p))==val(lc(q))) return binary(rc(p),rc(q),mid+1,R);
    else return binary(lc(p),lc(q),L,mid);
}

#undef lc
#undef rc
#undef cnt
#undef val

struct Val{
    int u,rt;
    bool in;
};

bool operator!=(Val x,Val y) {
    return queryc(x.rt,1,n*2,1,n*2)!=queryc(y.rt,1,n*2,1,n*2) || queryv(x.rt,1,n*2,1,n*2)!=queryv(y.rt,1,n*2,1,n*2);
}

bool operator<(Val x,Val y) {
    int lcp=binary(x.rt,y.rt,1,n*2);
    if(lcp>n*2) return 0;
    return queryc(x.rt,1,n*2,lcp,lcp)>queryc(y.rt,1,n*2,lcp,lcp);
}

priority_queue<Val> pq;
int deg[N];

int getrtin(int u) {
    if(rtin[u]) return rtin[u];
    rtin[u]=rtson[u];
    if(!rtin[u]) rtin[u]=New();
    return rtin[u];
}

int getrtout(int u) {
    if(rtout[u]) return rtout[u];
    rtout[u]=rtson[f[u]];
    if(deg[f[u]]==0) rtout[u]=change(rtout[u],1,n*2,valin[u],-1);
    if(f[f[u]]) rtout[u]=change(rtout[u],1,n*2,valout[f[u]],1);
    if(!rtout[u]) rtout[u]=New();
    return rtout[u];
}

void updin(int u) {
    if(deg[u]) return ;
    if(rtin[u]) return ;
    pq.push({u,getrtin(u),1});
}

void updout(int u) {
    if(!f[u]) return ;
    if(deg[f[u]]>1 || (deg[f[u]]==1 && rtin[u])) return ;
    if(f[f[u]] && !rtout[f[u]]) return ;
    if(rtout[u]) return ;
    pq.push({u,getrtout(u),0});
}

void getin(int u) {
    if(f[u]) {
        deg[f[u]]--;
        rtson[f[u]]=change(rtson[f[u]],1,n*2,valin[u],1);
        if(deg[f[u]]==0) {
            updin(f[u]);
            if(!f[f[u]] || rtout[f[u]]) {
                for(int v:g[f[u]]) if(v!=f[f[u]]) updout(v);
            }
        }
        else if(deg[f[u]]==1) {
            if(!f[f[u]] || rtout[f[u]]) {
                for(int v:g[f[u]]) if(v!=f[f[u]] && !rtin[v]) updout(v);
            }
        }
    }
}

void getout(int u) {
    if(deg[u]==0) {
        for(int v:g[u]) if(v!=f[u]) updout(v);
    }
    else if(deg[u]==1) {
        for(int v:g[u]) if(v!=f[u] && !rtin[v]) updout(v);
    }
}

struct BIT{
    int n;
    int t[N<<1];

    void clear(int nn) {
        n=nn;
        for(int i=0;i<=n;i++) t[i]=0;
    }

    int lowbit(int x) {
        return x&-x;
    }

    void change(int pos,int val) {
        for(;pos<=n;pos+=lowbit(pos)) t[pos]+=val;
    }

    int sum(int pos) {
        int res=0;
        for(;pos;pos-=lowbit(pos)) res+=t[pos];
        return res;
    }

    int query(int l,int r) {
        return sum(r)-sum(l-1);
    }

    int kth(int k) {
        k--;
        int res=0;
        for(int i=17;i>=0;i--) if(res+(1<<i)<=n && t[res+(1<<i)]<=k) res+=1<<i,k-=t[res];
        return res+1;
    }
};

namespace Sub1{
    bool chk() {
        for(int i=1;i<=n;i++) if(g[i].size()==n-1) return 1;
        return 0;
    }

    void solve() {
        int rt=-1;
        for(int i=1;i<=n;i++) if(g[i].size()==n-1) rt=i;
        for(int i=1;i<=q;i++) {
            int u=ask[i].second.first.first,v=ask[i].second.first.second;
            if(ask[i].first.first==0) {
                if(ask[i].first.second==0) {
                    if(u==v) ans[i]=1;
                    else if(u==rt) ans[i]=ask[i].second.second>1;
                    else if(v==rt) ans[i]=ask[i].second.second>1;
                    else ans[i]=ask[i].second.second>2;
                }
                else {
                    ans[i]=1;
                    if(u==rt) ans[i]+=ask[i].second.second>1;
                    else if(v==rt) ans[i]+=ask[i].second.second>1;
                    else ans[i]+=(ask[i].second.second>1)+(ask[i].second.second>2);
                }
            }
            else {
                if(ask[i].first.second==0) {
                    ans[i]=1;
                    if(u==rt) ans[i]+=ask[i].second.second>1;
                    else if(v==rt) ans[i]+=ask[i].second.second>1;
                    else ans[i]+=(ask[i].second.second>1)+(ask[i].second.second>2);
                }
                else {
                    ans[i]=0;
                    if(u==rt) ans[i]+=(ask[i].second.second>1)*2+2;
                    else if(v==rt) ans[i]+=(ask[i].second.second>1)*2+2;
                    else ans[i]+=(ask[i].second.second>1)*4+(ask[i].second.second>2)*2+3;
                }
            }
        }
    }
}

namespace Sub2{
    bool chk() {
        for(int i=1;i<=q;i++) if(ask[i].second.second!=1) return 0;
        return 1;
    }

    void solve() {
        for(int i=1;i<=q;i++) {
            int u=ask[i].second.first.first,v=ask[i].second.first.second;
            if(ask[i].first.first==0) {
                if(ask[i].first.second==0) ans[i]=u==v;
                else ans[i]=1;
            }
            else {
                if(ask[i].first.second==0) ans[i]=1;
                else ans[i]=dep[u]+dep[v]-2*dep[LCA(u,v)]+1;
            }
        }
    }
}

namespace Subx0{
    int lim[N];
    vector<pair<int,int> > inql[N];
    vector<int> insin[N<<1],insout[N<<1],inq[N<<1];
    BIT bit,bitin,bitout;

    void dfs(int u,int fa) {
        bit.change(valin[u],-1);
        for(auto i:inql[u]) lim[i.second]=bit.kth(i.first);
        for(int v:g[u]) {
            if(v==fa) continue;
            bit.change(valout[v],1);
            dfs(v,u);
            bit.change(valout[v],-1);
        }
        bit.change(valin[u],1);
    }

    int query(int u,int v,BIT &bit) {
        int res=0;
        while(top[u]!=top[v]) {
            if(dep[top[u]]<dep[top[v]]) swap(u,v);
            res+=bit.query(dfn[top[u]],dfn[u]);
            u=f[top[u]];
        }
        if(dep[u]>dep[v]) swap(u,v);
        res+=bit.query(dfn[u],dfn[v]);
        return res;
    }

    void solve() {
        for(int i=1;i<=q;i++) if(ask[i].first.first==0) {
            inql[ask[i].second.first.first].push_back({ask[i].second.second-1,i});
        }
        bit.clear(n*2);
        for(int i=1;i<=n;i++) bit.change(valin[i],1);
        dfs(1,0);
        for(int i=1;i<=q;i++) if(ask[i].first.first==0) {
            int u=ask[i].second.first.first,v=ask[i].second.first.second;
            if(ask[i].first.second==0) {
                if(u==v) ans[i]=1;
                else if(LCA(u,v)==v) ans[i]=valout[UP(u,dep[u]-dep[v]-1)]<=lim[i];
                else ans[i]=valin[v]<=lim[i];
            }
            else {
                ans[i]=1;
                inq[lim[i]].push_back(i);
            }
        }
        for(int i=1;i<=n;i++) {
            insin[valin[i]].push_back(i);
            if(i>1) insout[valout[i]].push_back(i);
        }
        bitin.clear(n*2);
        bitout.clear(n*2);
        for(int i=1;i<=n*2;i++) {
            for(int j:insin[i]) bitin.change(dfn[j],1);
            for(int j:insout[i]) bitout.change(dfn[j],1);
            for(int id:inq[i]) {
                int u=ask[id].second.first.first,v=ask[id].second.first.second;
                int lca=LCA(u,v);
                if(lca!=v) ans[id]+=query(v,UP(v,dep[v]-dep[lca]-1),bitin);
                if(lca!=u) ans[id]+=query(u,UP(u,dep[u]-dep[lca]-1),bitout);
            }
        }
    }
}

namespace Subx1{
    int rt[N];

    void dfs(int u,int fa) {
        rt[u]=change(rt[u],1,n*2,valin[u],-1);
        for(int v:g[u]) {
            if(v==fa) continue;
            rt[v]=change(rt[v],1,n*2,valout[v],1);
            dfs(v,u);
        }
    }

    int mv(int u,int v,int k) {
        int lca=LCA(u,v);
        if(dep[u]-dep[lca]>=k) return UP(u,k);
        else return UP(v,dep[u]+dep[v]-2*dep[lca]+1-k);
    }

    int calclim(int rt,int r) {
        int L=1,R=n*2,mid,res=0;
        while(L<=R) {
            mid=L+R>>1;
            if(queryc(rt,1,n*2,1,mid)<r) res=mid+1,L=mid+1;
            else R=mid-1;
        }
        return res;
    }

    void solve() {
        tot=0;
        rt[1]=New();
        for(int i=1;i<=n;i++) rt[1]=change(rt[1],1,n*2,valin[i],1);
        dfs(1,0);
        for(int i=1;i<=q;i++) if(ask[i].first.first==1) {
            int u=ask[i].second.first.first,v=ask[i].second.first.second;
            if(ask[i].first.second==0) {
                int dis=dep[u]+dep[v]-2*dep[LCA(u,v)]+1;
                int L=1,R=dis,mid,res=0;
                while(L<=R) {
                    mid=L+R>>1;
                    int x=mv(u,v,mid);
                    int lim=calclim(rt[x],ask[i].second.second);
                    int lca=LCA(x,v);
                    bool ff=0;
                    if(lca==v) ff=valout[UP(x,dep[x]-dep[v]-1)]<=lim;
                    else ff=valin[v]<=lim;
                    if(ff) res=mid,L=mid+1;
                    else R=mid-1; 
                }
                ans[i]=res;
            }
            else {
            }
        }
    }
}

int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&cid,&n);
    for(int i=1;i<n;i++) {
        int u,v;
        scanf("%d%d",&u,&v);
        g[u].push_back(v),g[v].push_back(u);
    }
    dfs1(1,0);
    dfs2(1,1);
    pp[0]=1;
    for(int i=1;i<=n*2;i++) pp[i]=(__int128)pp[i-1]*P%Mod;
    for(int i=1;i<=n;i++) {
        deg[i]=g[i].size()-(f[i]>0);
        updin(i),updout(i);
    }
    Val lst={0,0,0};
    int num=n*2+1;
    while(!pq.empty()) {
        int u=pq.top().u,rt=pq.top().rt;
        bool in=pq.top().in;
        if(num==n*2+1 || pq.top()!=lst) num--;
        lst=pq.top();
        pq.pop();
        if(in) {
            valin[u]=num;
            getin(u);
        }
        else {
            valout[u]=num;
            getout(u);
        }
    }
    scanf("%d",&q);
    for(int i=1;i<=q;i++) {
        int u,v,ox,oy,r;
        scanf("%d%d%d%d%d",&u,&v,&ox,&oy,&r);
        if(u==v) ox=oy=0;
        ask[i]={{ox,oy},{{u,v},r}};
    }
    if(Sub1::chk()) Sub1::solve();
    else if(Sub2::chk()) Sub2::solve();
    else {
        Subx0::solve();
        Subx1::solve();
    }
    for(int i=1;i<=q;i++) printf("%lld\n",ans[i]);
    return 0;
}
