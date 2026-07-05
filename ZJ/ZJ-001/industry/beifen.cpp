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
const ll N = 2005;
ll cid,n,m;
vector<ll> e[N];
ll ft[N], mxd[N];
vector<ll> pos[N];
ll cnt,rk[N];
vector<ll> f[N];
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
bool same(ll x,ll y){
    ll i, len = f[x].size();
    if (f[x].size()!=f[y].size()) return false;
    fr(i,0,len-1)
        if (f[x][i]!=f[y][i]) return false;
    return true;
}
void work(){
    ll i,j;
    ll s,t,ox,oy,r;
    read(s), read(t), read(ox), read(oy), read(r);
    if (ox|oy){ spe.solve(); return ; }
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
        sort(pos[i].begin(),pos[i].end(),cmp2);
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
    // fr(i,1,n) printf("rk[%lld] = %lld\n",i,rk[i]);
    ll ans = 0;
    if (n-rk[t]+1<=r) ans++;
    printf("%lld\n",ans);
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
    ll qt; read(qt);
    while (qt--) work();
}
//g++ industry.cpp -o a -std=gnu++14 -O2 -static