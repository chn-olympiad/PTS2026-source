#include "starmap.h"
#include<bits/stdc++.h>
#define siz(s) ((int)s.size())
#define pb push_back
#define P pair<int,int>
#define fi first
#define se second
#define a(x) array<int,x>
#define bs bitset<N> 
#define ll long long
using namespace std;
void init(int c, int t) {
    return;
}
bool stm;
const int N=505*505/2,M=505,inf=1e9;
int n,m,k,lm,bh[M][M],up;
inline int id(int x,int y){
    if(x>y)swap(x,y);
    return bh[x][y];
}
mt19937 seed(chrono::steady_clock::now().time_since_epoch().count());
int rnd(int x,int y){
    return uniform_int_distribution<int> (x,y)(seed);
}
inline void cm(int &x,int y){
    x=max(x,y);
}

namespace sub1{
    const int M=20,N=M*M/2;
    const int K=5e4+10;
    int tot;
    vector<vector<int> > ff;
    struct xx{
        bitset<N> f[N];
        bitset<K> g[N];
        int cnt;
        void init(){
            cnt=0;
            for(int i=0;i<N;i++)f[i].reset(),g[i].reset();
        }
        int ins(bs nw,int pn){
            vector<int> p;
            int fl=0,ed=0;
            for(int i=1;i<=up;i++){
                if(!nw[i])continue;
                if(f[i].any()){
                    nw^=f[i];p.pb(i);
                }else{
                    f[i]=nw;cnt++;
                    fl=1;
                    ed=i;
                    break;
                }
            }
            if(fl){
                g[ed][pn]=1;
                for(auto nw:p)g[ed]^=g[nw];
            }
            return fl;
        }
        void bd(){
            for(int i=2;i<=up;i++){
                for(int j=1;j<i;j++){
                    if(f[j][i]){
                        f[j]^=f[i];
                        g[j]^=g[i];
                    }
                }
            }
        }
        int vis[N];
        int dp[N][1<<18|11],h[N],ps[N];
        bool jl[N][1<<18|11];
        void upd(int &f,bool &rs,int fn,int nw){
            if(fn>f){
                f=fn;rs=nw;
            }
        }
        void solve(bs x){
            memset(ps,-1,sizeof ps);
            int num=-1;
            for(int i=1;i<=up;i++){
                if(!f[i].any()){
                    ps[i]=++num;
                }
            }
            for(int i=1;i<=up;i++){
                h[i]=0;
                for(int j=i;j<=up;j++){
                    if(ps[j]>=0&&f[i][j])h[i]|=1ll<<ps[j];
                }
            }
            // cerr<<num+1<<'\n';
            int S=1<<num+1;
            for(int i=0;i<=up+1;i++)for(int s=0;s<S;s++)dp[i][s]=-inf,jl[i][s]=0;
            dp[1][0]=0;
            for(int i=1;i<=up;i++){
                for(int s=0;s<S;s++){
                    int &fn=dp[i][s];
                    if(fn<0)continue;
                    int nw=x[i];
                    if(ps[i]>=0)nw^=(s>>ps[i]&1);
                    upd(dp[i+1][s],jl[i+1][s],fn+nw,0);
                    if(f[i][i])upd(dp[i+1][s^h[i]],jl[i+1][s^h[i]],fn+(nw^1),1);
                }
            }
            int ans=-inf,nw=0;
            for(int s=0;s<S;s++){
                if(dp[up+1][s]>ans){
                    ans=dp[up+1][s];
                    nw=s;
                }
            }
            report(ans);
            bitset<K> zz(0);
            for(int i=up+1;i>=2;i--){
                if(jl[i][nw]){
                    zz^=g[i-1];
                    nw^=h[i-1];
                }
            }
            int gs=0;
            for(int i=0;i<=tot;i++){
                if(zz[i]){
                    ++gs;
                    invert(ff[i]);
                }
            }
            // cerr<<gs<<'\n';
        }
        // void op(){
        //     for(int i=1;i<=up;i++){
        //         for(int j=1;j<=up;j++)cout<<f[i][j];
        //         cout<<'\n';
        //     }
        // }
    }d;
    vector<int> p;
    void dfs(int u,int c){
        if(c==k){
            // assert(siz(p)==k);
            ff.pb(p);++tot;
            bs nw(0);
            for(int i=0;i<siz(p);i++){
                for(int j=i+1;j<siz(p);j++){
                    nw[id(p[i],p[j])]=1;
                }
            }
            d.ins(nw,tot);
            return;
        }
        if(u==n+1)return;
        p.pb(u);dfs(u+1,c+1);p.pop_back();
        dfs(u+1,c);
    }
    void solve(bs st){
        ff.clear();
        d.init();
        tot=-1;
        p.clear();
        dfs(1,0);
        d.bd();
        d.solve(st);
    }
}
bool edm;
void starmap(int nn, int mm, int kk, int pp, std::vector<int> uu,
    std::vector<int> vv) {
    cerr<<&edm-&stm<<'\n';
    if(abs(&edm-&stm)>200000000)cerr<<"MLE!!\n";
    up=0;
    n=nn;m=mm;k=kk;lm=pp;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            bh[i][j]=++up;
        }
    }
    bitset<sub1::N> rr(0);
    for(int i=0;i<m;i++){
        rr[id(uu[i],vv[i])]=1;
    }
    sub1::solve(rr);
    
}
/*
7min
*/