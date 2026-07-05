#include <bits/stdc++.h>
#include "starmap.h"
#define rep(i,a,b,c)    for(int i=(a);i<=(b);i+=(c))
#define per(i,a,b,c)    for(int i=(a);i>=(b);i-=(c))
#define i32 signed
#define pb push_back
#define vint vector<int>
#define pii pair<int,int>
#define vpii vector<pii>
using namespace std;
bool Mbe;

const int mod=998244353;
const int maxn=520;
const int inf=(sizeof(int)==4?0x3f3f3f3f:0x3f3f3f3f3f3f3f3f);

int fpow(int x,int y){
    int ret=1;
    for(;y;y>>=1,x=1ll*x*x%mod) if(y&1) ret=1ll*ret*x%mod;
    return ret;
}
template<typename T> void chkmin(T &x,const T y){    x=(x<y?x:y);}

void init(int ,int ){

}
bitset<maxn> gr[maxn];
vint adj[maxn];
int deg[maxn];
int fa[maxn];
int get(int u){
    return (u==fa[u]?u:fa[u]=get(fa[u]));
}
void starmap(int n,int m,int k,int p,vint U,vint V){
    rep(i,0,n,1)    adj[i].clear(),deg[i]=0;
    rep(i,0,n,1)    rep(j,0,n,1)    gr[i][j]=0;
    rep(i,0,n-1,1)  fa[i]=i;
    rep(i,0,n-1,1)  rep(a,0,min(i,k-1),1)   if(k-1-a<=n-1-i){
        fa[get(i)]=get(i-a+(k-1-a));
    }
    rep(i,1,m,1){
        adj[U[i-1]].pb(V[i-1]);adj[V[i-1]].pb(U[i-1]);
        deg[U[i-1]]++;deg[V[i-1]]++;
        gr[U[i-1]][V[i-1]]=gr[V[i-1]][U[i-1]]=1;
    }
    if(k==3){
       int ans=0,su=0;
        rep(i,1,n,1){
            if(k%2 && (deg[i]%2!=(n-1)%2))  ans+=n-2,su+=(n-2-deg[i])/2;
            else                            ans+=n-1,su+=(n-1-deg[i])/2;
        }
        report(ans/2);
        rep(i,1,n,1){
            vint vec;
            rep(j,1,n,1)    if(i!=j && !gr[i][j]) vec.pb(j);
            while(vec.size()>=2){
                int a=vec.back();vec.pop_back();int b=vec.back();vec.pop_back();
                invert((vint){i,a,b});
            gr[a].flip(b);gr[b].flip(a);
            gr[i].flip(a);gr[i].flip(b);
            gr[a].flip(i);gr[b].flip(i);
            }
        }
        return ;
    }
    // rep(i,0,n-1,1)  cerr<<get(i)<<" "<<get(n-1)<<" "<<get(n-2)<<endl;
    vector<array<int,3>> vv;
    int fqd=0;
    // rep(i,1,k,1)  rep(j,1,k,1)  if(i!=j)    gr[i][j]^=1;
    rep(i,1,n,1){
        vint vec;
        per(j,n,1,1)    if(i!=j && !gr[i][j]) vec.pb(j);
        while(vec.size()>=2){
            int a=vec.back();vec.pop_back();int b=vec.back();vec.pop_back();
            vv.pb({i,a,b});fqd++;
            // invert((vint){i,a,b});
            gr[a].flip(b);gr[b].flip(a);
            gr[i].flip(a);gr[i].flip(b);
            gr[a].flip(i);gr[b].flip(i);
        }
    }
    int ans=0;
    // if(k%2==0)  ans=n*(n-1)/2;
    // if(k%2==0)  return report(n*(n-1)/2),void(0);
    // rep(i,1,n,1)    ans+=()
    rep(i,1,n,1){
        if(k%2 && (deg[i]%2!=(n-1)%2))  ans+=n-2,assert(get(deg[i])==get(n-2));
        else                            ans+=n-1,assert(get(deg[i])==get(n-1));
    }
    // rep(i,1,n,1)    rep(j,i+1,n,1)  ans+=gr[i][j];
    // report(ans);
    ans/=2;
    // cerr<<"QwQ"<<ans<<" "<<(fqd%2)<<endl;
    if(ans==(n*(n-1))/2 && k%2 && fqd%2 && ans%2!=m%2)    ans-=3;
    if((k*(k-1)/2)%2==0 && ans%2!=m%2)  ans--;
    sort(deg+1,deg+1+n);
    // rep(i,1,n,1)    cerr<<deg[i]<<" \n"[i==n];
    // rep(i,1,n,1)    cerr<<gr[i].count()<<" \n"[i==n];
    // cerr<<"!!!"<<ans<<" "<<k*(k-1)/2<<" "<<m<<" "<<k<<" "<<n<<endl;
    report(ans);
    // if(k==3 || vv.size()%2==0)  report(ans);
    // else{
    //     int del=inf;
    //     for(auto [x,y,z]:vv){
    //         chkmin(del,gr[x][y]+gr[y][z]+gr[z][x]);
    //     }
    //     cerr<<k<<":"<<"---\n";
    //     report(ans-(del*2-3));
    // }
    // int ans=0,su=0;
    // rep(i,1,n,1){
    //     // ans+=get(deg[i]);
    //     // if(k==3){
    //         // while(deg[i]+2<n-1) deg[i]+=2;
    //     // }
    //     // while(deg[i]+4<n-1) deg[i]+=4;
    //     // ans+=deg[i];
    //     if(k%2 && (deg[i]%2!=(n-1)%2))  ans+=n-2,su+=(n-2-deg[i])/2,assert(get(deg[i])==get(n-2));
    //     else                            ans+=n-1,su+=(n-1-deg[i])/2,assert(get(deg[i])==get(n-1));
    // }
    // cerr<<"O.o"<<su<<endl;
    // // if(k!=3){
    //     // if(su%2){
    //         // ans-=3;
    //     // }
    // // }
    // while(m+2<=ans/2) m+=2;
    // cerr<<n<<" "<<m<<" "<<k<<" "<<m<<endl;
    // // cerr<<"???"<<n<<" "<<deg[1]<<" "<<deg[2]<<endl;
    // report(ans/2);
}

/*
bool Med;
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cerr<<"Used:"<<fixed<<setprecision(2)<<" "<<(&Mbe-&Med)/1048576.0<<endl;
    return 0;
}
*/