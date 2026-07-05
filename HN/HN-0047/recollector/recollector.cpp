#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N=5005,mod=998244353;


int n,sz[N],hl[N],hr[N];
LL f[N][N],inv[N];
vector<int> G[N];
LL qpow(LL a,LL b){
    LL sum=1;
    for(;b;b>>=1,a=a*a%mod) if(b&1) sum=sum*a%mod;
    return sum;
}
void init(){
    inv[1]=1;
    for(int i=2;i<N;i++) inv[i]=inv[mod%i]*(-mod/i)%mod;
}
void read(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
}

void clear(){
    for(int i=1;i<=n;i++){
        G[i].clear();
    }
}

LL ans,t[N],g[N],h[N];
void dfs(int x,int fa){
    sz[x]=1;
    hl[x]=n,hr[x]=0;
    for(int y:G[x]) if(y!=fa){
        dfs(y,x);
        hl[x]=min(hl[x],hl[y]+1);
        hr[x]=max(hr[x],hr[y]+1);
    }
    for(int i=0;i<=n;i++) g[i]=0;
    g[0]=1;
    int gr=0;
    for(int y:G[x]) if(y!=fa){
        for(int i=0;i<=n;i++) t[i]=g[i],g[i]=0;
        for(int i=0;i<=gr;i++) for(int j=hl[y];j<=hr[y];j++){
            (g[i+j]+=t[i]*f[y][j])%=mod;
        }
        gr+=hr[y];
        sz[x]+=sz[y];
    }
    for(int i=0;i<=n;i++) f[x][i]=0;
    if(sz[x]==1){
        f[x][1]=1;
        hl[x]=hr[x]=1;
        return ;
    }
    for(int y:G[x]) if(y!=fa){
        for(int i=0;i<=n;i++) h[i]=g[i],t[i]=0;
        int id=0;
        while(id<hr[y] && (f[y][id]%mod)==0) id++;
        LL inv_f=qpow(f[y][id],mod-2);
        int lim=n;
        for(int i=id;i<=gr-hr[y]+id;i++){ //
            t[i-id]=inv_f*h[i]%mod;
            for(int j=hl[y];j<=hr[y];j++) (h[i-id+j]-=t[i-id]*f[y][j])%=mod;
        }
        for(int i=hl[y];i<=hr[y];i++) for(int j=0;j<=gr-hr[y];j++){
            LL res=inv[i+j]*i%mod;
            LL val=f[y][i]*t[j]%mod;
            (ans+=(1-res)*val%mod*sz[y])%=mod;
            (f[x][i+1]+=res*val)%=mod;
        }
    }
}

void work(){
    ans=0;
    dfs(1,0);
    cout<<(ans+mod)%mod<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int tid,T=1;
    cin>>tid>>T;
    init();
    while(T--){
        read();
        work();
        clear();
    }
    cerr<<1.0*clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}