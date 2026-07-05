#include<bits/stdc++.h>
#define ll long long
#define p 998244353ll
#define N 5009
using namespace std;
bool Mbe;
ll f[N][N],ans;
ll h[N],hh[N];
ll inv[N];
int n;
basic_string<int> g[N];
ll qpow(ll x,ll y){
    ll z=1;while(y){
        if(y&1)z=z*x%p;
        x=x*x%p;y>>=1;
    }return z;
}
int sz[N],dep[N];
void dfs(int u,int fa){
    sz[u]=1;int len=0;dep[u]=0;
    f[u][0]=1;int cnt=0;
    for(int v:g[u]){
        if(v==fa)continue;
        ++cnt;
        dfs(v,u);sz[u]+=sz[v];
        dep[u]=max(dep[u],dep[v]);
        memcpy(h,f[u],sizeof(ll)*(len+1));
        memset(f[u],0,sizeof(ll)*(len+dep[v]+1));
        for(int i=0;i<=len;i++){
            for(int j=1;j<=dep[v];j++){
                f[u][i+j]+=h[i]*f[v][j]%p;
            }
        }
        len+=dep[v];
        for(int i=0;i<=len;i++)f[u][i]%=p;
    }
    dep[u]++;
    if(!cnt){
        f[u][0]=0;
        f[u][1]=1;
        return;
    }
    memcpy(h,f[u],sizeof(ll)*(len+1));
    memset(f[u],0,sizeof(ll)*(dep[u]+1));
    for(int v:g[u]){
        if(v==fa)continue;
        int q=0;
        while(!f[v][q])++q;
        ll s=f[v][q],t=qpow(s,p-2);
        memset(hh,0,sizeof(ll)*(len-dep[v]+1));
        for(int i=0;i<=len-dep[v];i++){
            for(int j=q+1;j<=dep[v]&&j<=i+q;j++){
                hh[i]-=f[v][j]*hh[i+q-j]%p;
            }
            hh[i]=(hh[i]%p+p+h[i+q])%p;
            hh[i]=hh[i]*t%p;
        }
        for(int i=0;i<=len-dep[v];i++){
            for(int j=q;j<=dep[v];j++){
                f[u][j+1]+=hh[i]*f[v][j]%p*j%p*inv[i+j]%p;
                ans+=hh[i]*f[v][j]%p*i%p*inv[i+j]%p*sz[v]%p;
            }
        }
    }
    for(int i=0;i<=dep[u];i++)f[u][i]%=p;
}
void solve(){
    cin>>n;for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y;g[x]+=y;g[y]+=x;
    }
    inv[1]=1;for(int i=2;i<=n;i++)inv[i]=(p-p/i)*inv[p%i]%p;
    ans=0;dfs(1,0);
    cout<<ans%p<<"\n";
}
bool Med;
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int C,T;cin>>C>>T;while(T--)solve();return 0;
}