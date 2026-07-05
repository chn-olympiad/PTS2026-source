#include<bits/stdc++.h>
#define pb push_back
using namespace std;
typedef long long ll;
const ll N=1e5+10,M=2e3+10;
vector<ll> a[N]; ll f[N][17],d[N];
ll g[M][M],w[M][M],ln[M],ff[M],dg[M];
ll m,n,c,x,y,ox,oy,r,l,as;
//60min125678??impossible
struct D{
    ll i;
    bool operator<(const D &o)const{
        for(ll j=1;j<=ln[i]&&j<=ln[o.i];j++)
        if(w[i][j]<w[o.i][j]) return 0;
        else if(w[i][j]>w[o.i][j]) return 1;
        return ln[i]>ln[o.i];
    }
};priority_queue<D> q;
vector<ll> fd(ll x,ll y,ll o,bool ff){
    vector<ll> z;
    if(!o||x==y) z.pb(ff?y:x);
    else{
        z.pb(x),z.pb(y);
        if(x!=l&&y!=l) z.pb(l);
    }
    return z;
}
void dfs(ll u,ll fa){
    f[u][0]=fa,d[u]=d[fa]+1;
    for(ll i=0;i<16;i++)
    f[u][i+1]=f[f[u][i]][i];
    for(auto v:a[u])
    if(v!=fa) dfs(v,u);
}
ll lca(ll x,ll y){
    if(d[x]<d[y]) swap(x,y);
    for(ll i=16;i>=0;i--)
    if(d[f[x][i]]>=d[y]) x=f[x][i];
    if(x==y) return d[x];
    for(ll i=16;i>=0;i--)
    if(f[x][i]!=f[y][i])
    x=f[x][i],y=f[y][i];
    return d[x]-1;
}
void df(ll u,ll fa){
    ff[u]=fa,dg[u]=a[u].size()-(fa>0);
    if(!dg[u]) q.push({u}); ln[u]=0;
    for(auto v:a[u])
    if(v!=fa) df(v,u);//dfs
}
bool cp(ll x,ll y){return x>y;}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%lld%lld",&c,&n);
    for(ll i=1;i<n;i++){
        scanf("%lld%lld",&x,&y);
        a[x].pb(y),a[y].pb(x);
    }
    if(c==1){
        for(ll i=1;i<=n;i++)
        if(a[i].size()==n-1) l=i;
    }else if(c==2) dfs(1,0);
    else{
        for(ll x=1;x<=n;x++){
            df(x,0); ll rk=1; D T={0};
            while(!q.empty()){
                D t=q.top(); q.pop();
                if(t<T) rk++; T=t; ll F=ff[t.i];
                g[x][t.i]=rk,dg[F]--;
                w[F][++ln[F]]=rk;
                if(dg[F]) continue;
                sort(w[F]+1,w[F]+ln[F]+1,cp);
                q.push({F});
            }
            for(ll i=1;i<=n;i++)
            g[x][i]=rk+1-g[x][i];
        }
    }
    scanf("%lld",&m);
    while(m--){//265
        scanf("%lld%lld",&x,&y);
        scanf("%lld%lld",&ox,&oy);
        scanf("%lld",&r),as=0;//l
        if(c==1){
            vector<ll> u=fd(x,y,ox,0);
            vector<ll> v=fd(x,y,oy,1);
            for(auto i:u) for(auto j:v){
                if(i==j) as++;
                else if(i==l) as+=2<=r;
                else if(j==l) as+=2<=r;
                else as+=3<=r;
            }
        }else if(c==2){
            if(ox&&oy)
            as=d[x]+d[y]-2*lca(x,y)+1;
            else if(ox||oy) as=1;
            else as=x==y;
        }else as=g[x][y]<=r;
        printf("%lld\n",as);
    }
    return 0;
}
