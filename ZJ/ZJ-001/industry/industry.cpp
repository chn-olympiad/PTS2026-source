#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll inf = 1e18;
#define Max(x,y) x = max(x,y)
#define Min(x,y) x = min(x,y)
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
template<typename T>inline void read(T &n){
    T w = 1; n = 0; char ch = getchar();
    while (!isdigit(ch) && ch!=EOF){
        if (ch=='-') w = -1;
        ch = getchar();
    }
    while (isdigit(ch) && ch!=EOF){
        n = n*10 + ch-'0';
        ch = getchar();
    }
    n *= w;
}
const ll N = 100005;
ll cid,n,m;
vector<ll> e[N];
ll ft[N], fa[21][N], mxd[N];
vector<ll> pos[N];
struct infor{
    ll pid,ls,nw;
}pp[N];
ll cnt,rk[N];
vector<ll> f[N];
ll tms = 0, dfn[N], rh[N], dep[N];
void dfs(ll x,ll fa){
    ft[x] = fa, mxd[x] = 1;
    for (auto go:e[x]) if (go!=fa)
        dfs(go,x), Max(mxd[x],mxd[go]+1);
}
struct SPE{
    void solve(){
        printf("-1\n");
        return ;
    }
}spe;
bool cmp(ll x,ll y){ return x>y; }
bool cmp2(ll x,ll y){
    ll i, len = min(f[x].size(),f[y].size());
    fr(i,0,len-1)
        if (f[x][i]!=f[y][i]) return f[x][i]<f[y][i];
    return (ll)(f[x].size()) < (ll)(f[y].size());
}
bool cmp3(ll x,ll y){ return f[x].size()>f[y].size(); }
bool cmp4(infor x,infor y){
    if (x.nw!=y.nw) return x.nw>y.nw;
    return x.ls<y.ls;
}
bool same(ll x,ll y){
    ll i, len = f[x].size();
    if (f[x].size()!=f[y].size()) return false;
    fr(i,0,len-1)
        if (f[x][i]!=f[y][i]) return false;
    return true;
}
void solve_srt(ll id){
    if (pos[id].empty()) return ;
    sort(pos[id].begin(),pos[id].end(),cmp3);
    // for (auto p:pos[id]) printf("%lld ",p);
    // putchar('\n');
    ll i,j,len=pos[id].size(),mxl=f[pos[id][0]].size();
    fr(i,0,len-1) pp[i].pid = pos[id][i], pp[i].ls = 1, pp[i].nw = 0;
    rfr(i,mxl,1){
        ll rh = -1;
        fr(j,0,len-1){
            if (f[pp[j].pid].size()<i) break;
            rh = j;
            pp[j].ls = j, pp[j].nw = f[pp[j].pid][i-1];
        }
        sort(pp+0,pp+rh+1,cmp4);
        fr(j,1,rh){
            if (pp[j-1].nw<pp[j].nw) assert(0);
            if (pp[j-1].nw==pp[j].nw && pp[j-1].ls>pp[j].ls) assert(0);
        }
    }
    reverse(pp+0,pp+len);
    fr(i,0,len-1) pos[id][i] = pp[i].pid;
    fr(i,1,len-1)
        if (cmp2(pos[id][i],pos[id][i-1])) assert(0);//!!!
}
void solve(ll s){
    ll i,j;
    fr(i,1,n) pos[i].clear();
    fr(i,1,n) f[i].clear();
    dfs(s,0);
    fr(i,1,n) pos[mxd[i]].push_back(i);
    cnt = pos[1].size();
    for (auto p:pos[1]) rk[p] = cnt;
    fr(i,2,n) if (!pos[i].empty()){
        for (auto p:pos[i]){
            for (auto go:e[p]) if (go!=ft[p])
                f[p].push_back(rk[go]);
            sort(f[p].begin(),f[p].end(),cmp);
        }
        solve_srt(i);
        // sort(pos[i].begin(),pos[i].end(),cmp2);
        ll ls = -1;
        for (int j=0; j<pos[i].size(); ){
            int k;
            for (k=j+1; k<pos[i].size(); k++)
                if (!same(pos[i][j],pos[i][k])) break;
            cnt += k-j;
            for (int u=j; u<k; u++) rk[pos[i][u]] = cnt;
            j = k;
        }
    }
}
void work(){
    ll i,j;
    ll s,t,ox,oy,r;
    read(s), read(t), read(ox), read(oy), read(r);
    if (ox|oy){ spe.solve(); return ; }
    solve(s);
    ll ans = 0;
    if (n-rk[t]+1<=r) ans++;
    printf("%lld\n",ans);
}
struct Find_RT{
    ll ft[N];
    ll mxdis,tpos;
    void src(ll x,ll fa,ll dis){
        ft[x] = fa;
        // printf("%lld : %lld\n",x,dis);
        if (dis>mxdis) mxdis = dis, tpos = x;
        for (auto go:e[x])
            if (go!=fa) src(go,x,dis+1);
    }
    ll find_rt(){
        ll x,y;
        mxdis = tpos = 0, src(1,0,0);
        x = tpos;
        mxdis = tpos = 0, src(x,0,0);
        y = tpos;
        ll dis = mxdis/2, rt = y;
        while (dis--) rt = ft[rt];
        // printf("\n\n\n\n");
        // for (auto go:e[rt])
        //     printf("\n"), src(go,rt,1);
        return rt;
    }
}fnd_rt;
void dfs2(ll x,ll fa){
    ft[x] = fa, dfn[x] = ++tms;
    for (auto go:e[x])
        if (go!=fa) dep[go]=dep[x]+1, dfs2(go,x);
    rh[x] = tms;
}
bool check_in(ll x,ll y){
    return dfn[x]<=dfn[y] && rh[x]>=rh[y];
}
ll qry(ll x,ll y,ll r){
    // if (mxd[y]<mxd[x]) return n-v+1 <= r;
    if (check_in(y,x)){
        ll v = dep[x]-dep[y]+1;
        return v<=r;
    }
    ll v = rk[y];
    ll i, p = x;
    if (rk[p]<=rk[y]) v--;
    rfr(i,17,0)
        if (fa[i][p] && rk[fa[i][p]]<=rk[y]) v -= 1ll<<i, p = fa[i][p];
    // while (!check_in(p,y)){
    //     // printf("p = %lld , y = %lld : (%lld,%lld) , (%lld,%lld)\n",p,y,mxd[p],rk[p],mxd[y],rk[y]);
    //     // if (mxd[p]<mxd[y]) v--;
    //     // if (mxd[p]==mxd[y] && rk[p]<=rk[y]) v--;
    //     if (rk[p]<=rk[y]) v--;
    //     p = ft[p];
    // }
    // printf("%lld %lld\n",n-v+1,r);
    // solve(x);
    // printf("%lld %lld\n",n-rk[y]+1,r);
    return n-v+1 <= r;
}
ll lca(ll x,ll y){
    ll i;
    if (dep[x]<dep[y]) swap(x,y);
    ll d = dep[x]-dep[y];
    rfr(i,17,0)
        if (d>>i&1) x = fa[i][x];
    if (x==y) return x;
    rfr(i,17,0)
        if (fa[i][x]!=fa[i][y]) x = fa[i][x], y = fa[i][y];
    return fa[0][x];
}
ll calc_dis(ll x,ll y){
    ll t = lca(x,y);
    return dep[x]+dep[y]-2*dep[t]+1;
}
void Qry(){
    ll s,t,ox,oy,r;
    read(s), read(t), read(ox), read(oy), read(r);
    if (r==1){
        if (ox&oy){
            printf("%lld\n",calc_dis(s,t));
            return ;
        }
        if (ox|oy){
            printf("1\n");
            return ;
        }
        if (s==t) printf("1\n");
        else printf("0\n");
        return ;
    }
    if (oy){ spe.solve(); return ; }
    if (!ox && !oy){
        if (qry(s,t,r)) printf("1\n");
        else printf("0\n");
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ll i,j;
    read(cid);
    read(n);
    fr(i,2,n){
        ll x,y;
        read(x), read(y);
        e[x].push_back(y), e[y].push_back(x);
    }
    ll rt = fnd_rt.find_rt();
    // printf("rt = %lld\n",rt);
    solve(rt);
    tms = 0, dfs2(rt,0);
    fr(i,1,n) fa[0][i] = ft[i];
    fr(i,1,17) fr(j,1,n) fa[i][j] = fa[i-1][fa[i-1][j]];
    ll qt; read(qt);
    while (qt--) Qry();
}
//g++ industry.cpp -o a -std=gnu++14 -O2 -static