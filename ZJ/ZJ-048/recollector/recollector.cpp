#include<bits/stdc++.h>
#define For(i,j,k) for(int i=(j);i<=(k);i++)
#define ForD(i,j,k) for(int i=(j);i>=(k);i--)
#define int long long
#define endl '\n'
using namespace std;
bool Mbe;
const int N=5e3+5,mod=998244353;
void Add(int &x,int y){x+=y; if(x>=mod) x-=mod;}
int add(int x,int y){x+=y; if(x>=mod) x-=mod; return x;}
int qpow(int a,int b){
    int ans=1;
    while(b){
        if(b&1) ans=ans*a%mod;
        a=a*a%mod; b>>=1;
    }
    return ans;
}
vector<int> E[N];
#define pb emplace_back
int fa[N],sz[N];
int dist[N];
int p[N][N];
int res[N];
int inv[N];
void dfs(int u){
    dist[u]=1,sz[u]=1;
    bool flg=0;
    for(int v:E[u]) if(v!=fa[u]){
        flg=1;
        fa[v]=u;
        dfs(v);
        dist[u]=max(dist[u],dist[v]+1);
        sz[u]+=sz[v];
    }
    static int P[N];
    memset(P,0,sizeof P);
    P[0]=1;
    int len=0;
    for(int o:E[u]) if(o!=fa[u]){
        static int tmp[N];
        memset(tmp,0,sizeof tmp);
        For(i,0,dist[o]) For(j,0,len) Add(tmp[i+j],p[o][i]*P[j]%mod);
        memcpy(P,tmp,sizeof P);
        len+=dist[o];
    }
    for(int v:E[u]) if(v!=fa[u]){
        static int tmp[N],Ptmp[N];
        memset(tmp,0,sizeof tmp);
        memcpy(Ptmp,P,sizeof Ptmp);
        int Inv=qpow(p[v][dist[v]],mod-2);
        ForD(i,len-dist[v],0){
            tmp[i]=Ptmp[i+dist[v]]*Inv%mod;
            For(j,0,dist[v]) Add(Ptmp[i+j],mod-p[v][j]*tmp[i]%mod);
        }
        For(i,0,dist[v]) For(j,0,len-dist[v]){
            Add(p[u][i+1],p[v][i]*tmp[j]%mod*i%mod*inv[i+j]%mod);
            Add(res[v],p[v][i]*tmp[j]%mod*j%mod*inv[i+j]%mod);
        }
    }
    if(!flg) p[u][1]=1;
}
void solve(){
    int n; cin>>n;
    inv[1]=1;
    For(i,2,n) inv[i]=(mod-mod/i)*inv[mod%i]%mod;
    For(i,1,n) E[i].clear(),res[i]=0;
    For(i,1,n) memset(p[i],0,sizeof p[i]);
    For(i,1,n-1){
        int u,v; cin>>u>>v;
        E[u].pb(v),E[v].pb(u);
    }
    dfs(1);
    // cerr<<p[2][0]<<' '<<p[2][1]<<' '<<p[2][2]<<endl;
    int ans=0;
    For(i,2,n) Add(ans,res[i]*sz[i]%mod);
    cout<<ans<<endl;
}
bool Med;
signed main(){
    fprintf(stderr,"%.3lf MB\n",(&Mbe-&Med)/1048576.0);
    freopen("recollector.in","r",stdin), freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0),cout.tie(0);
    int cid,_=1;
    cin>>cid>>_;
    while(_--) solve();
    cerr<<1e3*clock()/CLOCKS_PER_SEC<<" ms\n";
    return 0;
}