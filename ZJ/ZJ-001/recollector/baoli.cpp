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
const ll N = 5005, mod = 998244353;
ll pw(ll x,ll y){
    ll ans = 1;
    while (y){
        if (y&1) ans = ans*x %mod;
        x = x*x %mod;
        y >>= 1;
    }
    return ans;
}
ll n;
ll iv[N];
vector<ll> e[N];
ll mx[N];
ll lng,lnh, f[N][N], g[N], h[N], gg[N], hh[N];
ll pv[N];
void merge(ll y){
    ll i,j;
    memset(gg,0,sizeof(gg));
    fr(j,1,mx[y]) if (f[y][j])
        fr(i,0,lng) ( gg[i+j] += g[i]*f[y][j] ) %=mod;
    /*
    // // rfr(i,lng,0){
    //     // fr(j,1,mx[y]) ( g[i+j] += g[i]*f[y][j] ) %=mod;
    //     // ( g[i] = g[i]*f[y][i] ) %=mod;
    // // }
    */
    lng += mx[y];
    fr(i,0,lng) g[i] = gg[i];
}
void del(ll y){
    // printf("\n\ndel %lld\n",y);
    ll i,j,mn=0;
    memset(h,0,sizeof(h));
    while (mn<=mx[y] && !f[y][mn]) mn++;
    if (mn>mx[y]) assert(0);//!!!
    ll bs = pw(f[y][mn],mod-2);
    // printf("mn = %lld\n",mn);
    // printf("bs = inv(%lld) = %lld\n",f[y][mn],bs);
    fr(i,0,lng-mx[y]){
        ll s = g[i+mn];
        // printf("s = %lld\n",s);
        fr(j,mn+1,min(mx[y],i))
            if (f[y][j]) ( s -= f[y][j]*h[i+mn-j] ) %=mod;
        // printf("s = %lld\n",s);
        ( h[i] = (s+mod)*bs ) %=mod;
        // printf("h[%lld] = %lld\n",i,h[i]);
    }
    lnh = lng-mx[y];
}
void dfs(ll x,ll fa){
    ll i,j;
    mx[x] = 1;
    for (auto go:e[x])
        if (go!=fa) dfs(go,x), Max(mx[x],mx[go]+1);
    if (mx[x]==1){
        // printf("%lld : leaf\n",x);
        f[x][1] = 1; return ;
    }
    // for (auto go:e[x])
        // if (go!=fa) merge(go);
    // printf("g %lld : \n",x);
    // fr(i,0,lng)
        // if (g[i]) printf("g[%lld] = %lld\n",i,g[i]);
    for (auto go:e[x]) if (go!=fa){
        memset(g,0,sizeof(g)), lng = 0, g[0] = 1;
        for (auto po:e[x])
            if (po!=fa && po!=go) merge(po);
        ll allp = 0;
        fr(i,0,mx[go]) if (f[go][i]){
            ll sum = 0, res = 0;
            fr(j,0,lng) ( sum += g[j]*iv[i+j] ) %=mod;
            // printf("sum = %lld\n",sum);
            res = f[go][i]*sum %mod * i %mod;
            // printf("go = %lld , i = %lld , res = %lld\n",go,i,res);
            ( allp += res ) %=mod;
            ( f[x][i+1] += res ) %=mod;
        }
        ( pv[go] += allp ) %=mod;
    }
    // printf("\nf %lld : \n",x);
    // fr(i,0,mx[x])
        // if (f[x][i]) printf("f[%lld] = %lld\n",i,f[x][i]);
}
void dfs2(ll x,ll fa){
    for (auto go:e[x])
        if (go!=fa) ( pv[go] += pv[x] )%=mod, dfs2(go,x);
}
void work(){
    ll i,j;
    read(n);
    fr(i,1,n) e[i].clear();
    fr(i,2,n){
        ll x,y;
        read(x), read(y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    memset(f,0,sizeof(f));
    memset(pv,0,sizeof(pv));
    dfs(1,-1);
    fr(i,2,n) pv[i] = mod+1-pv[i];
    // fr(i,1,n) printf("pv[%lld] = %lld\n",i,pv[i]);
    dfs2(1,-1);
    ll ans = 0;
    fr(i,1,n) ( ans += pv[i] ) %=mod;
    printf("%lld\n",ans);
    // fr(i,1,n) printf("%lld ",pv[i]);
    // putchar('\n');
}
int main(){
    freopen("recollector2.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ll i, cid,qt; read(cid), read(qt);
    fr(i,1,5000) iv[i] = pw(i,mod-2);
    while (qt--) work();
    return 0;
}
//g++ baoli.cpp -o b -Wall -O2