#include <bits/stdc++.h>
#define CO const
#define PB push_back
using namespace std;
using CI=CO int;
using LL=long long;using CL=CO LL;
constexpr int N=5005,mod=998244353;
#define FOR(i,l,r) for(int i=(l);i<=(r);++i)
#define FER(i,r,l) for(int i=(r);i>=(l);--i)
LL inv[N];
int n;
vector<int>v[N];
int sz[N];
LL f[N][N],q[N][N],p[N][N],g[N];
LL ans;
void mer(LL a[],CL b[],CL c[]){
    a[0]=b[0]+c[0];
    FOR(i,1,a[0])a[i]=0;
    FOR(i,1,b[0])if(b[i])FOR(j,1,c[0])if(c[j])(a[i+j]+=b[i]*c[j])%=mod;
}
void dfs(CI x,CI fa){
    vector<int>w;
    sz[x]=1;
    f[x][0]=0;
    for(CI y:v[x])if(y!=fa)dfs(y,x),w.PB(y),sz[x]+=sz[y],f[x][0]=max(f[x][0],f[y][0]+1);
    FOR(i,1,f[x][0])f[x][i]=0;
    #define W w[i-1]
    int m=w.size();
    q[0][0]=q[0][1]=p[m+1][0]=p[m+1][1]=1;
    FOR(i,1,m)mer(q[i],q[i-1],f[W]);
    FER(i,m,1)mer(p[i],p[i+1],f[W]);
    FOR(i,1,m){
        mer(g,q[i-1],p[i+1]);
        FOR(j,1,f[W][0])if(f[W][j])FOR(k,0,g[0]-2)if(g[k+2]){
            LL qu=f[W][j]*g[k+2]%mod*j%mod*inv[j+k]%mod;
            (ans+=(mod-qu)*sz[W])%=mod;
            (f[x][j+1]+=qu)%=mod;
        }
        (ans+=sz[W])%=mod;
    }
    if(sz[x]==1)f[x][0]=f[x][1]=1;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;
    FOR(i,2,N-1)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
    int T;
    cin>>T>>T;
    while(T--){
        cin>>n;
        FOR(i,1,n)v[i].clear();
        ans=0;
        FOR(i,1,n-1){
            int x,y;cin>>x>>y;
            v[x].PB(y),v[y].PB(x);
        }
        dfs(1,0);
        cout<<ans<<'\n';
    }
    return 0;
}
