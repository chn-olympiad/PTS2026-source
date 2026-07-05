#include<bits/stdc++.h>
using namespace std;

#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,l,r) for(int i=(r);i>=(l);--i)
#define pr pair<int,int>
#define fi first
#define se second
#define pb push_back
#define all(x) (x).begin(),(x).end()
#define bg(x) (x).begin()
#define ed(x) (x).end()
#define sz(x) (int)(x).size()

#define N 5005
#define int long long

const int mod=998244353;
int id,n,f[N][N],g[N][N],l[N],siz[N];
int fac[N*2],iv[N*2];
vector<int>e[N];

inline void add(int &x,int y){
    x=(x+y+mod)%mod;
}

inline int qpow(int a,int b=mod-2){
    int ans=1;
    while(b){
        if(b&1){
            ans=ans*a%mod;
        }
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}

inline void init(int lim){
    fac[0]=1;
    rep(i,1,lim){
        fac[i]=fac[i-1]*i%mod;
    }
    iv[lim]=qpow(fac[lim]);
    per(i,1,lim-1){
        iv[i]=iv[i+1]*(i+1)%mod;
    }
    rep(i,1,lim){
        iv[i]=iv[i]*fac[i-1]%mod;
    }
}

struct backpack{
    int dp[N],dq[N];

    inline void init(){
        rep(i,0,n){
            dp[i]=dq[i]=0;
        }
        dp[0]=1;
    }

    inline void ins(int k){
        rep(i,0,n){
            rep(j,1,n){
                if(i+j>n){
                    break;
                }
                add(dq[i+j],dp[i]*f[k][j]%mod);
            }
        }
        rep(i,0,n){
            dp[i]=dq[i];
            dq[i]=0;
        }
    }

    inline void del(int k){
        per(i,0,n){
            rep(j,1,n){
                if(i+j>n){
                    break;
                }
                add(dq[i],dp[i+j]*qpow(f[k][j])%mod);
            }
        }

        rep(i,0,n){
            dp[i]=dq[i];
            dq[i]=0;
        }
    }

    inline int ask(int k){
        return dp[k];
    }
}t;

inline void dfs(int k,int fa){
    if(sz(e[k])==1&&e[k][0]==fa){
        f[k][1]=1;
        return;
    }
    for(int x:e[k]){
        if(x==fa){
            continue;
        }
        dfs(x,k);
    }

    for(int x:e[k]){
        if(x==fa){
            continue;
        }
        {
            t.init();
            for(int y:e[k]){
                if(y==fa||y==x){
                    continue;
                }
                t.ins(y);
            }
        }

        rep(i,1,n){
            if(!f[x][i]){
                continue;
            }
            rep(s,0,n){
                add(g[x][i],t.ask(s)*qpow(s+i)%mod*i%mod*f[x][i]%mod);
                // int val=t.ask(s)*iv[s+i]%mod*i%mod*f[x][i];
                // if(val){
                //     cout<<x<<' '<<s<<' '<<i<<'\n';
                // }
            }
        }
    }

    for(int x:e[k]){
        if(x==fa){
            continue;
        }
        rep(i,1,n){
            add(f[k][i+1],f[x][i]*g[x][i]%mod);
        }
    }
}

inline void pre(int k,int fa){
    l[k]=1;
    siz[k]=1;
    for(int x:e[k]){
        if(x==fa){
            continue;
        }
        pre(x,k);
        siz[k]+=siz[x];
        l[k]=max(l[k],l[x]+1);
    }
}

inline void sol(){
    cin>>n;
    rep(i,1,n){
        e[i].clear();
    }
    rep(i,1,n-1){
        int u,v;
        cin>>u>>v;
        if(u>v){
            swap(u,v);
        }
        e[u].pb(v);
        e[v].pb(u);
    }

    rep(i,1,n){
        rep(j,1,n){
            f[i][j]=g[i][j]=0;
        }
    }

    pre(1,0);
    dfs(1,0);

    int ans=0;

    rep(i,2,n){
        // cout<<g[i]<<'\n';
        int s=0;
        rep(j,1,n){
            add(s,g[i][j]);
        }
        add(ans,(1-s+mod)*siz[i]%mod);
    }

    cout<<ans<<'\n';
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    init(10000);

    int t;
    cin>>id>>t;

    while(t--){
        sol();
    }

    /*
    g++ recollector.cpp -o recollector -O2 -std=c++14 -Wall -Wextra -Wshadow
    */

    return 0;
}

/*
zheng jie tiao bu chulai.
wo cao ni ma.
*/