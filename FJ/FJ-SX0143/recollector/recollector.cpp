#include<bits/stdc++.h>
#define re register
#define ll long long
using namespace std;
inline ll read(){
    ll sum=0,f=1; char c=getchar();
    for(;c<'0'||'9'<c;c=getchar()) if(c=='-') f=-f;
    for(;'0'<=c&&c<='9';c=getchar()) sum=(sum<<1)+(sum<<3)+c-'0';
    return sum*f;
}
inline int Max(re int x,re int y){return x>y?x:y;}
const int mod=998244353;
inline int add(re int x,re int y){return ((ll)x+y)%mod;}
inline int mul(re int x,re int y){return (ll)x*y%mod;}
inline void Add(re int &x,re int y){x=add(x,y);}
inline void Mul(re int &x,re int y){x=mul(x,y);}
inline int qpow(re int x,re int y){
    int sum=1,now=x;
    while(y){
        if(y&1) Mul(sum,now);
        Mul(now,now),y>>=1;
    }
    return sum;
}
/*-----------------*/
const int N=5010;
int T,n,h[N],si[N],dp[N][N];
int f[N][N],F[N][N],g[N],G[N],ans;
vector<int> e[N];

int inv[N];
inline void init(){
    inv[0]=inv[1]=1;
    for(re int i=2;i<N;i++)
        inv[i]=mul(mod-mod/i,inv[mod%i]);
}

inline void dfs(re int u,re int fa){
    int sum=0; si[u]=h[u]=1;
    for(auto v:e[u]) if(v!=fa) dfs(v,u);

    if(e[u].size()==0+(fa!=0)) return f[u][1]=F[u][1]=1,void();
    if(e[u].size()==1+(fa!=0)){
        for(auto v:e[u]){
            if(v==fa) continue; si[u]=si[v]+1,h[u]=h[v]+1;
            for(re int i=1;i<=h[v];i++) f[u][i+1]=f[v][i];
            for(re int i=1;i<=h[v];i++) F[u][i+1]=F[v][i];
        }
        return;
    }

    for(auto v:e[u]){
        if(v==fa) continue;
        si[u]+=si[v];
        h[u]=Max(h[u],h[v]+1);
    }

    dp[u][0]=1;
    for(auto v:e[u]){
        if(v==fa) continue;
        for(re int i=0;i<=sum;i++)
        for(re int j=1;j<=h[v];j++)
            Add(g[i+j],mul(dp[u][i],f[v][j]));
        for(re int i=0;i<=sum+h[v];i++) dp[u][i]=g[i];
        for(re int i=0;i<=sum+h[v];i++) g[i]=0;
        sum+=h[v];
    }

    for(auto v:e[u]){
        if(v==fa) continue;
        int xxx=1; while(!F[v][xxx]) xxx++;
        for(re int i=1;i<=sum;i++) g[i]=G[i]=0;
        for(re int i=2;i<=sum;i++) G[i]=dp[u][i];
        for(re int i=xxx+1;i<=sum;i++){
            g[i-xxx]=mul(G[i],F[v][xxx]);
            if(g[i-xxx]){
                for(re int j=i-xxx+1;j<=sum;j++){
                    if(j-i+xxx>h[v]) break;
                    Add(G[j],mod-mul(g[i-xxx],f[v][j-(i-xxx)]));
                }
            }
        }
        for(re int i=1;i<=h[v];i++)
        for(re int j=1;j<=sum-h[v];j++){
            int P=mul(j,inv[i+j]),Px=f[v][i],Py=g[j];
            Add(ans,mul(si[v], mul(P, mul(Px, Py))));
        }
        for(re int i=1;i<=sum-1;i++) g[i]=0;
    }

    for(auto v:e[u]){
        if(v==fa) continue;
        int xxx=1; while(!F[v][xxx]) xxx++;
        for(re int i=1;i<=sum;i++) g[i]=G[i]=0;
        for(re int i=2;i<=sum;i++) G[i]=dp[u][i];
        for(re int i=xxx+1;i<=sum;i++){
            g[i-xxx]=mul(G[i],F[v][xxx]);
            if(g[i-xxx]){
                for(re int j=i-xxx+1;j<=sum;j++){
                    if(j-i+xxx>h[v]) break;
                    Add(G[j],mod-mul(g[i-xxx],f[v][j-(i-xxx)]));
                }
            }
        }
        for(re int i=1;i<=h[v];i++)
        for(re int j=1;j<=sum-h[v];j++){
            int Px=mul(i,inv[i+j]),Py=g[j];
            Add(f[u][i+1],mul(mul(Px,Py),f[v][i]));
        }
        for(re int i=1;i<=sum-1;i++) g[i]=0;
    }

    int xxx=1; while(!f[u][xxx]) xxx++;
    F[u][xxx]=qpow(f[u][xxx],mod-2);
}
inline void solve(){
    n=read(); ans=0;
    for(re int i=1;i<=n;i++) e[i].clear();
    for(re int i=1;i<n;i++){
        int u,v;
        u=read();v=read();
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(re int i=1;i<=n;i++)
    for(re int j=1;j<=n;j++) dp[i][j]=f[i][j]=F[i][j]=0;
    dfs(1,0); printf("%d\n",ans);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    read();T=read();init();
    while(T--) solve();
    return 0;
}