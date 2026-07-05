#include<bits/stdc++.h>
#define be a[u].begin(),a[u].end()
using namespace std;
typedef long long ll;
const ll N=5e3+10,p=998244353;
ll h[N],f[N][N],s[N],l[N],n,x,y,w,c,t;
vector<ll> a[N];
inline void e(ll &x,ll y){x=(x+y%p+p)%p;}
inline void g(ll &x,ll y){x=x*y%p;}
void dfs(ll u,ll fa){
    if(fa) a[u].erase(find(be,fa));
    s[u]=f[u][0]=1,l[u]=0; ll L=0;
    if(a[u].empty())
    {l[u]=1,f[u][1]=1; return;}
    for(auto v:a[u]){
        dfs(v,u);
        for(ll i=l[u]+1;i<=l[u]+l[v];i++)
        f[u][i]=0;
        for(ll i=l[u];i>=0;i--){
            for(ll j=1;j<=l[v];j++)
            e(f[u][i+j],f[u][i]*f[v][j]);
            f[u][i]=0;
        }
        s[u]+=s[v],l[u]+=l[v];
        L=max(L,l[v]+1);
    }
    for(ll i=1;i<=l[u];i++)
    f[y][i]=f[u][i];
    for(ll i=1;i<=L;i++) f[u][i]=0;
    for(auto v:a[u]){
        for(ll i=1;i<=l[u];i++)
        f[0][i]=f[y][i];
        for(ll i=l[u]-l[v];i>=0;i--){
            f[x][i]=f[0][i+l[v]];
            ll d=f[v][l[v]],b=p-2;
            while(b){
                if(b&1) g(f[x][i],d);
                g(d,d),b>>=1;
            }
            for(ll j=1;j<=l[v];j++)
            e(f[0][i+j],-f[x][i]*f[v][j]);
        }
        for(ll i=1;i<=l[v];i++)
        for(ll j=0;j<=l[u]-l[v];j++){
            ll t=f[v][i]*f[x][j]%p;
            g(t,i*h[i+j]%p),e(f[u][i+1],t);
            e(w,t*(s[u]-s[v]-1));
        }
    }
    l[u]=L;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%lld%lld",&c,&t),h[1]=1;
    for(ll i=2;i<N;i++)
    h[i]=p-p/i*h[p%i]%p;
    while(t--){
        scanf("%lld",&n),w=0;
        for(ll i=1;i<=n;i++) a[i].clear();
        for(ll i=1;i<n;i++){
            scanf("%lld%lld",&x,&y);
            a[x].push_back(y);
            a[y].push_back(x);
        }
        x=n+1,y=n+2,dfs(1,0);
        printf("%lld\n",w);
    }
    return 0;
}
