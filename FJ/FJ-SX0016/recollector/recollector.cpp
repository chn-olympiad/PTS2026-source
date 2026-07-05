#include <bits/stdc++.h>
#define ll long long
#define pb push_back
#define R read()
#define fi first
#define se second
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
inline int read(){
    int x=0,fl=1; char c=getchar();
    while(c<'0'||c>'9') (c=='-'?fl=-1:1),c=getchar();
    while(c>='0'&&c<='9') x=x*10+c-'0',c=getchar();
    return x*fl;
}
const int inf=0x3f3f3f3f,N=5005;
const ll INF=0x3f3f3f3f3f3f3f3f,M=998244353;
int C,n,sz[N],md[N];
vector<int> v[N];
ll inv[N];
inline void add(ll &x,ll y){ (x+=y)>=M?(x-=M):0; }
inline ll mod(ll x){ return (x>=M)?(x-M):x; }
ll power(ll x,int y){
    ll res=1;
    while(y){
        if(y&1) res*=x,res%=M;
        x*=x,x%=M,y>>=1;
    }
    return res;
}
struct dp{
    ll p,s;
    friend dp operator+ (const dp a,const dp b)
    { return {mod(a.p+b.p),mod(a.s+b.s)}; }
    friend dp operator& (const dp a,const ll b)
    { return {a.p,(a.s+b*a.p)%M}; }
    friend dp operator- (const dp a,const dp b)
    { return {mod(a.p-b.p+M),mod(a.s-b.s+M)}; }
    friend dp operator* (const dp a,const dp b)
    { return {a.p*b.p%M,(a.p*b.s+b.p*a.s)%M}; }
    friend dp operator/ (const dp a,const dp b){
        ll iv=power(b.p,M-2);
        return {a.p*iv%M,(a.s-a.p*iv%M*b.s+M*M)%M*iv%M};
    }
    friend dp operator* (const dp a,const ll b)
    { return {a.p*b%M,a.s*b%M}; }
    dp operator+= (const dp a){ return (*this)=(*this)+a; }
    dp operator-= (const dp a){ return (*this)=(*this)-a; }
}h[N],g[N],t[N],f[N][N];
void dfs(int x,int fa){
    vector<int> u;
    for(int y:v[x]){
        if(y==fa) continue;
        dfs(y,x),u.pb(y);
    }
    sz[x]=1,md[x]=0;
    // debug("* %d: ",x);
    // for(int i=0;i<=n;i++) debug("%lld,%lld ",h[i].p,h[i].s); debug("\n");
    h[0]={1,0};
    for(int y:v[x]){
        if(y==fa) continue;
        md[x]=max(md[x],md[y]);
        for(int j=sz[x];~j;j--)
            for(int k=0;k<=md[y];k++)
                g[j+k]+=h[j]*f[y][k];
        sz[x]+=sz[y];
        for(int j=0;j<=sz[x];j++)
            h[j]=g[j],g[j]={0,0};
        // debug("* %d %d: ",x,y);
        // for(int i=0;i<=n;i++) debug("%lld,%lld ",h[i].p,h[i].s); debug("\n");
    }
    md[x]++;
    int sum=0;
    for(int y:u) sum+=md[y];
    if(sz[x]==1){
        f[x][1]={1,0};
        return;
    }
    // debug("* %d: ",x);
    // for(int i=0;i<=sum;i++) debug("%lld,%lld ",h[i].p,h[i].s); debug("\n");
    copy(h,h+sum+1,t);
    for(int y:v[x]){
        if(y==fa) continue;
        copy(t,t+sum+1,h);
        dp iv=(dp){1,0}/f[y][md[y]];
        for(int j=sum;j>=md[y];j--){
            g[j-md[y]]=h[j]*iv;
            for(int k=0;k<=md[y];k++)
                h[j-md[y]+k]-=g[j-md[y]]*f[y][k];
            // debug("%d %d: ",x,y);
            // for(int i=0;i<=sum;i++) debug("%lld,%lld ",g[i].p,g[i].s); debug("\n");
        }
        // debug("%d %d: ",x,y);
        // for(int i=0;i<=sum;i++) debug("%lld,%lld ",g[i].p,g[i].s); debug("\n");
        for(int k=0;k<=md[y];k++){
            for(int j=0;j<=sum-md[y];j++){
                // debug("+++ %d %d %lld %lld %lld\n",j,k,g[j].p,f[y][k].p,k*inv[k+j]%M);
                f[x][k]+=g[j]*f[y][k]*(k*inv[k+j]%M)&(sz[x]-sz[y]-1);
            }
        }
        // debug("= %d: ",x);
        // for(int i=0;i<=sum+1;i++) debug("%lld,%lld ",f[x][i].p,f[x][i].s);
        // debug("\n");
    }
    fill(g,g+sum+2,(dp){0,0});
    fill(h,h+sum+2,(dp){0,0});
    ll su=0;
    for(int i=sum+1;i;i--) f[x][i]=f[x][i-1];
    // debug("== %d: ",x);
    // for(int i=0;i<=sum+1;i++) debug("%lld,%lld ",f[x][i].p,f[x][i].s),su+=f[x][i].p;
    // assert(su%M==1);
    // debug("\n");
}
void solve(){
    for(int i=1;i<=n;i++) v[i].clear();
    for(int i=1;i<=n;i++) fill(f[i],f[i]+n+1,(dp){0,0});
    n=R;
    for(int i=1,x,y;i<n;i++)
        x=R,y=R,v[x].pb(y),v[y].pb(x);
    dfs(1,0);
    ll ans=0;
    for(int i=0;i<=n;i++) ans+=f[1][i].s;
    printf("%lld\n",ans%M);
}
void init(int n){
    for(int i=1;i<=n;i++)
        inv[i]=power(i,M-2);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init(N-2);
    C=R;
    for(int T=R;T--;solve());
    cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
    return 0;
}