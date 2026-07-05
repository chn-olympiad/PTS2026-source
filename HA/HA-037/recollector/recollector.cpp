#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define siz(s) ((int)s.size())
#define P pair<int,int>
#define fi first
#define se second
#define a(x) array<int,x>
inline void cn(int &x,int y){
    x=min(x,y);
}
inline void cm(int &x,int y){
    x=max(x,y);
}
bool stm;
void ot(vector<int> a,string s=""){
    cerr<<s<<":";
    for(auto nw:a)cerr<<nw<<' ';
    cerr<<'\n';
}
const int N=5e3+10,mod=998244353,inf=1e18;
int qpow(int x,int y){
    int ans=1;
    while(y){
        if(y&1)ans=ans*x%mod;
        x=x*x%mod;y>>=1;
    }
    return ans;
}
int n,sz[N],f[N][N],fl[N],fr[N],g[N*2],l,r,sum,inv[N*2];
vector<int> e[N];
inline void ad(int &x,int y){
    x=(x+y)%mod;
}
void del(int u){
    
    int lm=r;
    l-=fl[u];r-=fr[u];
    // return;
    int iv=qpow(f[u][fl[u]],mod-2);
    // assert(iv);//@@@@@@@@@@@@@@@@@@@
    for(int i=0;i<=r;i++){
        int ed=i+fl[u];
        int s=g[ed];
        //i+fl[u]~ max(0ll,i+fl[u]-fr[u])
        for(int j=max(0ll,ed-fr[u]);j<i;j++)ad(s,-f[u][ed-j]*g[j]);
        g[i]=s*iv%mod;
    }
    for(int i=r+1;i<=lm;i++)g[i]=0;
}
int num;
void add(int u){
    // return;
    for(int i=r;i>=l;i--){
        for(int j=fl[u];j<=fr[u];j++){
            ad(g[i+j],f[u][j]*g[i]);
            // ++num;
        }
        g[i]=0;
    }
    l+=fl[u];r+=fr[u];
}
void dfs(int u,int fa){
    sz[u]=1;
    int son=0;
    fl[u]=inf;fr[u]=-inf;
    for(auto v:e[u]){
        if(v==fa)continue;
        son=1;
        dfs(v,u);
        sz[u]+=sz[v];
        fl[u]=min(fl[u],fl[v]+1);
        fr[u]=max(fr[u],fr[v]+1);
    }
    for(int i=0;i<=sz[u]+2;i++)f[u][i]=0;
    if(!son){
        fl[u]=fr[u]=1;
        f[u][1]=1;
    }else{
        for(int i=0;i<=sz[u]+2;i++)g[i]=0;
        l=r=0;g[0]=1;
        for(auto v:e[u]){
            if(v==fa)continue;
            add(v);
        }
        for(auto v:e[u]){
            if(v==fa)continue;
            del(v);
            int p=0;
            for(int j=fl[v];j<=fr[v];j++){
                int nw=0;
                for(int i=l;i<=r;i++)ad(nw,f[v][j]*g[i]%mod*j%mod*inv[i+j]);
                ad(f[u][j+1],nw);
                ad(p,nw);
            }
            ad(sum,(1-p)*sz[v]);
            add(v);
        }
    }
}
void init(){
    // memset(f,0,sizeof f);
    memset(g,0,sizeof g);l=r=0;sum=0;
    for(int i=0;i<=n+2;i++){
        e[i].clear();
    }
    num=0;
}
void solve(){
    cin>>n;
    init();
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        e[u].pb(v);e[v].pb(u);
    }
    dfs(1,0);
    // cerr<<num<<'\n';
    cout<<(sum%mod+mod)%mod<<'\n';
}
bool edm;
signed main(){
    //read!!!
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cerr<<&edm-&stm<<'\n';
    if(abs(&edm-&stm)>500000000)cerr<<"MLE!!!\n";
    for(int i=0;i<N*2;i++)inv[i]=qpow(i,mod-2);
    int stc=clock();
    int T;cin>>T>>T;
    while(T--)solve();
    cerr<<'\n'<<(clock()-stc)*1e3/CLOCKS_PER_SEC;
    return 0;
}
/*
2k 15min
*/