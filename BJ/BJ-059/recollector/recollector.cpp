#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define pii pair<int,int>
#define LL unsigned long long
#define FRE(f) freopen(f".in","r",stdin);freopen(f".out","w",stdout);
#ifdef DBD
void db(auto&&x,auto&&...y){cerr<<x<<",";if constexpr(sizeof...(y))db(y...);}
#define Z(x...) cerr<<"#"<<__LINE__<<" "<<#x<<" = ";db(x);cerr<<"\n";
#define ZZ(x,l,r) cerr<<"#"<<__LINE__<<" "<<#x<<" = ";fr(IT,l,r)cout<<x[IT]<<" ";cerr<<"\n";
#else
#define Z(...)
#define ZZ(...)
#endif
#define eb emplace_back
// #define int LL
#define all(x) (x).begin(),(x).end()
// you can do it
LL KK;

mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
int rnd(int l,int r){return gen()%(r-l+1)+l;}
const int N=5e3+33,mod=998244353;
int C,T;
int dep[N],sz[N],hd[N],fa[N],n;
vector<int>eg[N];
void dfs1(int u,int p){
    fa[u]=p;
    sz[u]=1;dep[u]=dep[p]+1;
    hd[u]=1;
    for(int v:eg[u])if(v!=p){
        dfs1(v,u);
        sz[u]+=sz[v];
        hd[u]=max(hd[u],hd[v]+1);
    }
    Z(u,hd[u],sz[u]);
}
LL G[N],an[N],inv[N];
LL F[N][N];
void dfs2(int u){
    if(eg[u].size()==0){
        F[u][1]=1;
        return;
    }
    for(int v:eg[u]){
        dfs2(v);
    }

    static LL sd[N];
    static LL sf[N][N];
    int siz=(int)eg[u].size()-1;
    {
        fr(i,0,n)sf[siz+1][i]=(i==0);
        sd[siz+1]=0;
        for(int it=siz; it>=0;it--){
            int v=eg[u][it];
            sd[it]=sd[it+1]+hd[v];
            fr(i,0,sz[u])sf[it][i]=0;
            fr(i,0,sd[it]){
                fr(j,0,min(i,hd[v])){
                    sf[it][i]=(sf[it][i]+F[v][j]*1LL*sf[it+1][i-j])%mod;
                }
            }
        }
    }

    //choose a hson
    fr(i,1,n)G[i]=0;    
    G[0]=1;

    int sg=0;
    for(int it=0;it<=siz;it++){
        int v=eg[u][it];
        
        static LL H[N];
        fr(i,0,sz[u])H[i]=0;
        rf(i,sg+sd[it+1],0){
            fr(j,0,min(i,sg)){
                H[i]=(H[i]+G[j]*1LL*sf[it+1][i-j])%mod;
            }
        }
        
        fr(i,1,sg+sd[it+1]+hd[v]){
            LL ann=0;
            fr(j,0,min(i,hd[v])){
                ann=(ann+F[v][j]*1LL*H[i-j]%mod*j)%mod;
            }
            an[u]=(an[u]+ann*1LL*inv[i]%mod*(sz[u]-1-sz[v]))%mod;
        }
        fr(j,0,hd[v]){
            LL f=0;
            fr(i,(j==0?1:0),sg+sd[it+1]+hd[v]-j){
                f=(f+H[i]*1LL*inv[i+j])%mod;
            }
            F[u][j+1]=(F[u][j+1]+f*1LL*j%mod*F[v][j])%mod;
        }
        rf(i,sg+hd[v],0){
            LL S=0;
            fr(j,0,min(i,hd[v])){
                S=(S+G[i-j]*F[v][j])%mod;
            }
            G[i]=S;
        }
        sg+=hd[v];

        
    }
    for(int v:eg[u])an[u]=(an[u]+an[v])%mod;
    
}
void so(){
    cin>>n;
    fr(i,1,n-1){
        int u,v;
        cin>>u>>v;
        eg[u].eb(v);
        eg[v].eb(u);
    }
    dfs1(1,0);
    if(hd[1]==n){
        cout<<0<<"\n";
        
    }else{

        fr(i,2,n){
            eg[i].erase(find(all(eg[i]),fa[i]));
        }
        dfs2(1);
        LL ans=an[1];
        ans=(ans%mod+mod)%mod;
        cout<<ans<<"\n";
    }
    fr(i,1,n)eg[i].clear();
    fr(i,1,n){
        an[i]=0;
        fr(j,0,sz[i])F[i][j]=0;
    }
}
signed main(){
    FRE("recollector");
    ios::sync_with_stdio(0);
    cin.tie(0);

    inv[1]=1;
    fr(i,2,N-1){
        inv[i]=(mod-1LL*(mod/i)*inv[mod%i]%mod);
    }

    cin>>C>>T;
    while(T--)so();
    return 0;
}