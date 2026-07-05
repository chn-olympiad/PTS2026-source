#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<algorithm>
using std::cin;
using std::cout;
#define db(x...) fprintf(stderr,x)
struct Code {
    Code() {
        freopen("recollector.in","r",stdin);
        freopen("recollector.out","w",stdout);
        std::ios::sync_with_stdio(0);
        cin.tie(0),cout.tie(0);
        cout.flush();
    }
    ~Code() {
        cout.flush();
        fclose(stdin);
        fclose(stdout);
    }
} code;
using i64=long long;
const int N=5e3+11,Q=998244353;
int n;
int sz[N],d[N];
i64 f[N][N],g[N][N],tp[N];
i64 inv[N];
i64 rs;
std::vector<int> G[N];
i64 qp(i64 a,int k) {
    i64 rs=1;
    for(;k;k>>=1,a=a*a%Q)  
        if(k&1) rs=rs*a%Q;
    return rs; 
}
void clr() {
    rs=0;
    for(int i=1;i<=n;i++) {
        G[i].resize(0);
        for(int j=0;j<=sz[i];j++)
            f[i][j]=g[i][j]=0;
    }
}
void dfs(int u,int from) {
    g[u][0]=1;
    sz[u]=0;
    int deg=0;
    for(auto v:G[u]) {
        if(v==from) continue;
        dfs(v,u),deg++;
        for(int i=0;i<=sz[u];i++)
            for(int j=0;j<=sz[v];j++)
                (tp[i+j]+=g[u][i]*f[v][j])%=Q;
        sz[u]+=sz[v];
        for(int i=0;i<=sz[u];i++)
            g[u][i]=tp[i],tp[i]=0;
    }
    // db("\n\nDP %d ---------------------\n",u);
    // for(int i=0;i<=sz[u];i++)
    //     db("%lld%c",g[u][i]," \n"[i==sz[u]]);
    if(!deg) f[u][0]=1;
    else {
        for(auto v:G[u]) {
            if(v==from) continue;
            if(d[v]==-1) (rs+=sz[v])>=Q?rs-=Q:0;
            else {
                int t=sz[u]-sz[v];
                i64 invb=qp(f[v][d[v]],Q-2);
                for(int j=0;j<=t;j++) {
                    tp[j]=g[u][j+d[v]];
                    for(int k=d[v]+1;k<=std::min(sz[v],j+d[v]);k++)
                        (tp[j]+=Q-f[v][k]*tp[j+d[v]-k]%Q)>=Q?tp[j]-=Q:0;
                    (tp[j]*=invb)%=Q;
                } 
                // db("calc (%d -> %d)\n  ",u,v);
                // for(int j=0;j<=t;j++)
                //     db("%lld%c",tp[j]," \n"[j==t]);
                i64 sp=0;
                for(int k=0;k<=sz[v];k++) {
                    i64 p=0;
                    for(int s=0;s<=t;s++) {
                        // db("    %d %d: %lld %lld %lld\n",k,s,f[v][k],tp[s],inv[s+k]);
                        (p+=f[v][k]*tp[s]%Q*k%Q*inv[s+k]%Q)>=Q?p-=Q:0;
                    }
                    (sp+=p)>=Q?sp-=Q:0;
                    // db(" => %lld\n",rs);
                    (f[u][k]+=p)%=Q;
                }
                // db("  %lld\n",sp);
                (rs+=(Q+1-sp)*sz[v])%=Q;
                for(int j=0;j<=t;j++) tp[j]=0;
            }
        }
    }
    sz[u]++;
    d[u]=-1;
    for(int i=sz[u];i>=1;i--) {
        f[u][i]=f[u][i-1],f[u][i-1]=0;
        if(f[u][i]) d[u]=i;
    }
    // for(int i=0;i<=sz[u];i++)
    //     db("%lld%c",f[u][i]," \n"[i==sz[u]]);
    // db("d: %d\n",d[u]);
}
void slv() {
    cin>>n;
    for(int i=1;i<n;i++) {
        int u,v; cin>>u>>v;
        // int u=1,v=i+1;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for(int i=1;i<=n;i++) inv[i]=qp(i,Q-2);
    dfs(1,0);
    cout<<rs<<'\n';
}
int main() {
    int tid,T; cin>>tid>>T;
    while(T--) slv(),clr();
    return 0;
}