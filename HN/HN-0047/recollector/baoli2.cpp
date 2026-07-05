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
    for(int y:G[x]) if(y!=fa){
        dfs(y,x);
    }
    for(int i=0;i<=n;i++) g[i]=0;
    g[0]=1;
    for(int y:G[x]) if(y!=fa){
        for(int i=0;i<=sz[x]+sz[y];i++) t[i]=g[i],g[i]=0;
        for(int i=0;i<=sz[x];i++) for(int j=0;j<=sz[y];j++){
            (g[i+j]+=t[i]*f[y][j])%=mod;
        }
        sz[x]+=sz[y];
    }
    for(int i=0;i<=sz[x];i++) f[x][i]=0;
    if(sz[x]==1){
        f[x][1]=1;
        return ;
    }
    // cout<<"dfsg::"<<x<<'\n';
    // for(int i=0;i<=sz[x];i++) cout<<(g[i]+mod)%mod<<' '; cout<<'\n';
    for(int y:G[x]) if(y!=fa){
        for(int i=0;i<=sz[x];i++) t[i]=0;
        t[0]=1;
        for(int z:G[x]) if(z!=fa && z!=y){
            for(int i=0;i<=sz[x];i++) h[i]=t[i],t[i]=0;
            for(int i=0;i<=sz[x];i++) for(int j=0;j<=sz[z];j++){
                (t[i+j]+=h[i]*f[z][j])%=mod;
            }
        }
        // for(int i=0;i<=sz[x];i++) h[i]=g[i],t[i]=0;
        // int id=0;
        // while(id<sz[y] && (f[y][id]%mod)==0) id++;
        // LL inv_f=qpow(f[y][id],mod-2);
        // for(int i=id;i<=sz[x];i++){
        //     t[i-id]=inv_f*h[i]%mod;
        //     for(int j=0;j<=sz[y];j++) (h[i-id+j]-=inv_f*h[i]%mod*f[y][j])%=mod;
        // }
        for(int i=0;i<=sz[y];i++) for(int j=0;j<=sz[x]-sz[y];j++){
            LL res=inv[i+j]*i%mod,val=f[y][i]*t[j]%mod;
            (ans+=(1-res)*val%mod*sz[y])%=mod;
            (f[x][i+1]+=res*val)%=mod;
        }
    }
    // cout<<"dfsf::"<<x<<'\n';
    // for(int i=0;i<=sz[x];i++) cout<<(f[x][i]+mod)%mod<<' '; cout<<'\n';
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