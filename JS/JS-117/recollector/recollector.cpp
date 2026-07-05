#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
const int SZ=1<<20;
char buf[SZ],*p1,*p2,ch;
int sgn;
#define _gc1 (p1==p2&&(p1=buf,p2=p1+fread(buf,1,SZ,stdin),p1==p2)?EOF:*p1++)
template<typename T>
void read(T &x){
    x=0; sgn=1;
    while((ch=_gc1)&&!isdigit(ch)){
        if(ch=='-') sgn=-1;
    }
    while(isdigit(ch)){
        x=x*10+(ch-'0');
        ch=_gc1;
    }
    x*=sgn;
}
#undef _gc1
template<typename T>
void chmax(T &x,T y){
    if(x<y) x=y;
}
template<typename T>
void chmin(T &x,T y){
    if(x>y) x=y;
}
int C;
namespace Solve{ //O(n^3)
    const int N=5005,MOD=998244353;
    ll qpow(ll a,ll b){
        ll c=1;
        while(b){
            if(b&1) c=c*a%MOD;
            a=a*a%MOD; b>>=1;
        }
        return c;
    }
    ll inv[N*5];
    void precalc(){
        for(int i=1;i<N*5;i++){
            inv[i]=qpow(i,MOD-2);
        }
    }
    int n;
    vector<int> G[N];
    int dfn[N],bott[N],tot;
    int sz[N],dep[N],hson[N];
    int mdep[N];
    ll f[N][N],ans[N];
    void dfs0(int u,int fa){
        sz[u]=1;
        dep[u]=1;
        hson[u]=0;
        mdep[u]=n+1;
        for(int i=0;i<(int)G[u].size();i++){
            int v=G[u][i];
            if(v==fa){
                G[u].erase(G[u].begin()+i);
                i--; continue;
            }
            dfs0(v,u); 
            sz[u]+=sz[v];
            chmax(dep[u],dep[v]+1);
            chmin(mdep[u],dep[v]+1);
            if(dep[v]>dep[hson[u]]){
                hson[u]=v;
            }
        }
        if(mdep[u]==n+1) mdep[u]=1;
    }
    void dfs2(int u){
        for(int i=0;i<(int)G[u].size();i++){
            int v=G[u][i];
            if(v==hson[u]){
                G[u].erase(G[u].begin()+i);
                i--;
            }
        }
        if(hson[u]) G[u].insert(G[u].begin(),hson[u]);
        dfn[u]=++tot;
        for(int v:G[u]){
            dfs2(v);
        }
        bott[u]=tot;
    }
    void dfs1(int u){
        if(!G[u].size()){
            f[u][1]=1;
            return ;
        }
        int maxn=0,z=0;
        for(int v:G[u]){
            dfs1(v);
            maxn+=dep[v];
            z+=mdep[v];
        }
        int m=sz[u],h=dep[u],t=G[u].size();
        vector<ll> g(m+1);
        vector<vector<ll>> gl(t,vector<ll>(m+1));
        vector<vector<ll>> gr(t,vector<ll>(m+1));
        for(int i=0;i<t;i++){
            int v=G[u][i];
            if(i==0){
                for(int j=1;j<=m;j++){
                    if(j<=dep[v]) g[j]=f[v][j];
                }
            }
            else{
                for(int j=1;j<=m;j++){
                    for(int k=1;k<=dep[v]&&k<=j;k++){
                        g[j]+=gl[i-1][j-k]*f[v][k];
                    }
                    g[j]%=MOD;
                }
            }
            gl[i]=g;
            fill(g.begin(),g.end(),0);
        }
        for(int i=t-1;i>=0;i--){
            int v=G[u][i];
            if(i==t-1){
                for(int j=1;j<=m;j++){
                    if(j<=dep[v]) g[j]=f[v][j];
                }
            }
            else{
                for(int j=1;j<=m;j++){
                    for(int k=1;k<=dep[v]&&k<=j;k++){
                        g[j]+=gr[i+1][j-k]*f[v][k];
                    }
                    g[j]%=MOD;
                }
            }
            gr[i]=g;
            fill(g.begin(),g.end(),0);
        }
        // cerr<<u<<": \n";
        // for(int i=0;i<=m;i++) cerr<<g[i]<<' ';cerr<<'\n';
        for(int q=0;q<t;q++){
            int v=G[u][q];
            vector<ll> p(m+1);
            if(t==1) p[0]=1;
            else if(q==0) p=gr[1];
            else if(q==t-1) p=gl[t-2];
            else{
                for(int i=0;i<=m;i++)
                    for(int j=0;i+j<=m;j++)
                        (p[i+j]+=gl[q-1][i]*gr[q+1][j])%=MOD;
            }
            ll sum=0;
            for(int i=2;i<=h;i++){
                for(int j=0;j<=sz[u];j++){
                    ll s=f[v][i-1]*p[j]%MOD*(i-1)%MOD*inv[i-1+j]%MOD;
                    if(s==0) continue;
                    f[u][i]+=s;
                    // (ans[dfn[v]]+=1-s+MOD)%=MOD;
                    // (ans[bott[v]+1]-=1-s)%=MOD;
                    sum+=s;
                    //cerr<<"! "<<i<<' '<<j<<' '<<v<<' '<<dfn[v]<<' '<<bott[v]+1<<' '<<s<<' '<<(1-s+MOD)%MOD<<'\n';
                }
                f[u][i]%=MOD;
            }
            (ans[dfn[v]]+=1-sum+MOD)%=MOD;
            (ans[bott[v]+1]-=1-sum)%=MOD;
        }
        // cerr<<'\n';
    }
    void main(){
        for(int i=0;i<=n+2;i++){
            G[i].clear(); ans[i]=0;
            for(int j=0;j<=n+2;j++){
                f[i][j]=0;
            }
        }
        tot=0;
        read(n);
        for(int i=1;i<n;i++){
            int u,v; 
            read(u); read(v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs0(1,1);
        dfs2(1);
        dfs1(1);
        ll res=0;
        // for(int i=1;i<=n;i++) cerr<<dep[i]<<' ';cerr<<'\n';
        // for(int i=1;i<=n;i++) cerr<<mdep[i]<<' ';cerr<<'\n';
        // for(int i=1;i<=n;i++) cerr<<dfn[i]<<' ';cerr<<'\n';
        // for(int i=1;i<=n;i++) cerr<<bott[i]<<' ';cerr<<'\n';
        // for(int i=1;i<=n;i++) cerr<<(ans[i]+MOD)%MOD<<' ';cerr<<'\n';
        // for(int i=1;i<=n;i++) cerr<<(ans[dfn[i]]+MOD)%MOD<<' ';cerr<<'\n';

        for(int i=1;i<=n;i++){
            ans[i]+=ans[i-1];
            ans[i]=(ans[i]%MOD+MOD)%MOD;
            res+=ans[i];
        }
        cout<<res%MOD<<'\n';

        // for(int i=1;i<=n;i++){
        //     for(int j=1;j<=n;j++){
        //         cerr<<f[i][j]<<' ';
        //     }
        //     cerr<<'\n';
        // }
        // cerr<<'\n';
        // for(int i=1;i<=n;i++) cerr<<ans[dfn[i]]<<' ';
        // cerr<<'\n';
        // for(int i=1;i<=10;i++) cerr<<inv[i]<<' ';cerr<<"\n\n\n";
        // cerr<<inv[20]<<'\n';
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    Solve::precalc();
    int T=1;
    read(C);
    read(T);
    while(T--){
        Solve::main();
    }
    return 0;
}
// recoll 
// recoll 
// recoll 
// recoll 
// recoll 
// recoll 
// recoll 
// evil