#include <iostream>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <vector>
#include <stack>
#include <set>
#include <map>
#include <unordered_map>
#include <random>
#include <time.h>
#include <iomanip>

#define pi pair<int,int>
#define fi first
#define se second

#define int long long
// #define db long double
#define db double
#define i128 __int128

using namespace std;

const int N=5e3+10,M=1e4+10,mod=998244353;

int C;
int n,f[N][N],sz[N],maxn[N],dep[N],max_dep[N],p[M],ans;
vector<int> e[N];

inline void init(){
    p[0]=p[1]=1;
    for(int i(2);i<M;++i){
        p[i]=(mod-mod/i)*p[mod%i]%mod;
    }
}

inline int fastpow(int a,int b){
    int res=1;
    while(b){
        if(b&1){
            res=res*a%mod;
        }
        a=a*a%mod;
        b>>=1;
    }
    return res;
}

inline int inv(int a){
    return fastpow(a,mod-2);
}

inline void add(int &x,int y){
    x=x+y<mod?x+y:x+y-mod;
}

inline void deal(int u,int v,vector<int> son){
    vector<int> t(n+1,0),tmp(n+1,0);
    t[0]=1;
    int now=0;
    for(auto x:son){
        if(x==v){
            continue;
        }
        for(int i(0);i<=now;++i){
            tmp[i]=t[i];
            t[i]=0;
        }
        for(int i(now+max_dep[x]-dep[u]);i>=0;--i){
            for(int j(max(0ll,i-now));j<=min(i,max_dep[x]-dep[u]);++j){
                add(t[i],tmp[i-j]*f[x][j]%mod);
            }
        }
        now+=max_dep[x]-dep[u];
    }
    int sum=0;
    for(int i(0);i<=now;++i){
        for(int j(0);j<=max_dep[v]-dep[u];++j){
            if(i+j==0){
                continue;
            }
            add(f[u][j+1],t[i]*f[v][j]%mod*j%mod*p[i+j]%mod);
            add(sum,t[i]*f[v][j]%mod*i%mod*p[i+j]%mod);
        }
    }
    add(ans,sum*sz[v]%mod);
}

inline void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    max_dep[u]=dep[u];
    vector<int> son;
    sz[u]=1;
    for(auto v:e[u]){
        if(v==fa){
            continue;
        }
        son.push_back(v);
        dfs(v,u);
        max_dep[u]=max(max_dep[u],max_dep[v]);
        sz[u]+=sz[v];
    }
    if(son.empty()){
        f[u][1]=1;
        return;
    }
    for(auto v:son){
        deal(u,v,son);
    }
}

inline void sol(){
    ans=0;
    cin>>n;
    for(int i(0);i<=n;++i){
        for(int j(0);j<=n;++j){
            f[i][j]=0;
        }
        e[i].clear();
    }
    for(int i(1),a,b;i<n;++i){
        cin>>a>>b;
        e[a].push_back(b);
        e[b].push_back(a);
    }
    dfs(1,0);
    cout<<ans<<'\n';
    return;
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>C;
    int T;
    // T=1;
    cin>>T;
    init();
    while(T--){
        sol();
    }
    return 0;
}