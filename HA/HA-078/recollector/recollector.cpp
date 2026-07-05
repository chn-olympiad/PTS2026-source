#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline ll read(){
    ll x=0;int f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
    while(isdigit(ch)){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}
    return x*f;
}
const int N=5e3+5,mod=998244353;
inline ll qpow(ll x,int y){
    ll z=1;
    while(y){
        if(y&1) z=z*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return z;
}
ll inv[N];
int n,sz[N],len[N],f[N][N],tmp[N],res[N],g[N],cut[N];
vector<int> v[N],s[N];
void dfs(int x,int fa){
    sz[x]=1;len[x]=1;f[x][1]=1;
    int nwl=1;
    for(auto u:v[x]){
        if(u==fa) continue;
        dfs(u,x);
        sz[x]+=sz[u];
        len[x]=max(len[x],len[u]+1);
        nwl+=len[u];
        for(int i=1;i<=nwl;i++){
            tmp[i]=0;
            for(int j=1;j<=len[u]&&i-j>=1;j++){
                tmp[i]=(tmp[i]+f[x][i-j]*f[u][j]);
            }
            f[x][i]=tmp[i];
        }
    }
    if(sz[x]==1){
        // cout<<x<<' '<<len[x]<<endl;
        // for(int i=1;i<=len[x];i++) cout<<f[x][i]<<" ";
        // cout<<endl;
        return;
    }
    for(int i=0;i<=nwl;i++) g[i]=0;
    for(auto u:v[x]){
        if(u==fa) continue;
        for(int i=len[u];i<=nwl;i++) tmp[i]=f[x][i];
        for(int i=1;i<=nwl-len[u];i++){
            res[i]=f[x][i+len[u]]*qpow(f[u][len[u]],mod-2)%mod;
            // cout<<f[u][len[u]]<<endl;
            for(int j=1;j<=len[u];j++){
                tmp[i+j]=(tmp[i+j]+(ll)mod*mod-(ll)res[i]*f[i][j])%mod;
            }
        }
        for(int i=2;i<=len[u];i++){
            for(int j=1;j<=nwl-len[u];j++){
                g[i]=(g[i]+(ll)res[j]*f[u][i-1]%mod*inv[j+i-1])%mod;
            }
            cut[u]=(cut[u]+(ll)(i-1)*g[i])%mod;
        }
        // cout<<cut[u]<<endl;
    }
    for(int i=1;i<=nwl;i++) f[x][i]=0;
    for(int i=1;i<=len[x];i++) f[x][i]=(ll)(i-1)*g[i]%mod;
    // cout<<x<<' '<<len[x]<<endl;
    // for(int i=1;i<=len[x];i++) cout<<f[x][i]<<" ";
    // cout<<endl;
    return;
}
void Main(){
    n=read();
    int a,b;
    for(int i=2;i<=n;i++){
        a=read();b=read();
        v[a].push_back(b);
        v[b].push_back(a);
    }
    dfs(1,0);
    ll ans=0;
    for(int i=1;i<=n;i++) ans=(ans+(ll)cut[i]*sz[i])%mod;//,cout<<cut[i]<<endl;
    printf("%lld\n",ans);
    for(int i=1;i<=n;i++){
        // cout<<res[i]<<' '<<f[i]<<' '<<cut[i]<<endl;
        sz[i]=cut[i]=len[i]=tmp[i]=0;
    }
    return;
}
void init(int x){
    for(int i=1;i<=x;i++) inv[i]=qpow(i,mod-2);
}
int T;
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init(5000);
    T=read();T=read();
    while(T--) Main();
    return 0;
}
// 8:46 idea++ O(n^2)
// 8:47 start coding ...
// 8:48 O(n^2*logV)???
// 9:10 finish coding , start debuging...
// ???? finish debuging . idea is hacked
// 12:13 idea++
// 12:49 finish coding , start debuging...
// 13:?? wo mei zhao le , wo yi ji ku