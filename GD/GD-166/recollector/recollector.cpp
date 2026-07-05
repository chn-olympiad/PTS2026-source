#include <bits/stdc++.h>
using namespace std;

#define int long long

#define endl '\n'
#define FRR(file) freopen(file,"r",stdin)
#define FRW(file) freopen(file,"w",stdout)
#define TIMESTAMP cerr<<fixed<<setprecision(3)<<(double)clock()/CLOCKS_PER_SEC<<"s"<<endl;
#define _rep(i,a,b) for (int i=(a);i<=(b);++i)
#define _rrep(i,a,b) for (int i=(a);i>=(b);--i)
#define _reps(i,a,b,c) for (int i=(a);i<=(b);c)
#define _rreps(i,a,b,c) for (int i=(a);i>=(b);c)
#define _graph(i,u) for (int i=h[u];~i;i=ne[i])
#define _iter(it,a) for (auto it=(a).begin();it!=(a).end();++it)
#define _riter(it,a) for (auto it=(a).rbegin();it!=(a).rend();++it)
#define i32 signed
#define i64 long long
#define u32 unsigned
#define u64 unsigned long long

typedef pair<int,int> pii;

const int N=5005;
const int M=10005;
const int mod=998244353;

int c,T,n;
int e[M],ne[M],h[N],tot;
int pre[N][N];
int suf[N][N];
int g[N][N];
int dep[N],mxdep[N];
int presz[N],sufsz[N];
int sz[N];
int pr[N],su[N];
int inv[N];
int f[N];

void add(int a,int b) {
    e[tot]=b,ne[tot]=h[a],h[a]=tot++;
}

int exgcd(int a,int b,i64& x,i64& y) {
    if (!b) {
        x=1,y=0;
        return a;
    }
    int d=exgcd(b,a%b,y,x);
    y-=a/b*x;
    return d;
}

int inverse(int a) {
    i64 x,y;
    exgcd(a,mod,x,y);
    x=(x%mod+mod)%mod;
    return x;
}

void init(int u,int fa,int d) {
    dep[u]=mxdep[u]=d,sz[u]=1;
    f[u]=0;
    _graph(i,u) {
        if (e[i]==fa) continue;
        init(e[i],u,d+1);
        mxdep[u]=max(mxdep[u],mxdep[e[i]]);
        sz[u]+=sz[e[i]];
    }
}

void init_inv() {
    _rep(i,1,N-1) inv[i]=inverse(i);
}

void dfs(int u,int fa) {
    bool leaf=true;
    _graph(i,u) {
        if (e[i]==fa) continue;
        leaf=false;
        dfs(e[i],u);
    }
    if (leaf) g[u][1]=1;
    else {
        vector<int> vec;
        _graph(i,u) if (e[i]!=fa) vec.emplace_back(e[i]);
        int las=0;
        _iter(it,vec) {
            int v=*it;
            pr[v]=las;
            if (!las) {
                _rep(i,1,mxdep[v]-dep[u]) {
                    pre[v][i]=g[v][i];
                }
                presz[v]=sz[v];
            } else {
                _rep(i,1,presz[las]) _rep(j,1,mxdep[v]-dep[u]) {
                    pre[v][i+j]=(pre[v][i+j]+(i64)pre[las][i]*g[v][j])%mod;
                }
                presz[v]=presz[las]+sz[v];
            }
            las=v;
        }
        las=0;
        _riter(it,vec) {
            int v=*it;
            su[v]=las;
            if (!las) {
                _rep(i,1,mxdep[v]-dep[u]) {
                    suf[v][i]=g[v][i];
                }
                sufsz[v]=sz[v];
            } else {
                _rep(i,1,sufsz[las]) _rep(j,1,mxdep[v]-dep[u]) {
                    suf[v][i+j]=(suf[v][i+j]+(i64)suf[las][i]*g[v][j])%mod;
                }
                sufsz[v]=sufsz[las]+sz[v];
            }
            las=v;
        }
        _iter(it,vec) {
            int v=*it;
            int las=pr[v];
            int nex=su[v];
            // cout<<"dfs: "<<las<<" "<<v<<" "<<nex<<endl;
            _rep(i,1,mxdep[v]-dep[u]) if (g[v][i]) {
                if (!las && !nex) {
                    g[u][i+1]=(g[u][i+1]+g[v][i])%mod;
                    f[v]=(f[v]+g[v][i])%mod;
                } else if (!las) {
                    _rep(r,1,sufsz[nex]) {
                        // if (u==2 && i+1==2) {
                            // cout<<"ggg: ";
                            // cout<<g[v][i]<<" "<<suf[nex][r]<<" | "<<i<<" "<<r<<endl;
                        // }
                        int inc=(i64)g[v][i]*suf[nex][r]%mod*i%mod*inv[i+r]%mod;
                        g[u][i+1]=(g[u][i+1]+inc)%mod;
                        f[v]=(f[v]+inc)%mod;
                    }
                } else if (!nex) {
                    _rep(l,1,presz[las]) {
                        int inc=(i64)g[v][i]*pre[las][l]%mod*i%mod*inv[i+l]%mod;
                        g[u][i+1]=(g[u][i+1]+inc)%mod;
                        f[v]=(f[v]+inc)%mod;
                    }
                } else {
                    _rep(l,1,presz[las]) if (pre[las][l]) _rep(r,1,sufsz[nex]) {
                        int inc=(i64)g[v][i]*pre[las][l]%mod*suf[nex][r]%mod*i%mod*inv[i+l+r]%mod;
                        g[u][i+1]=(g[u][i+1]+inc)%mod;
                        f[v]=(f[v]+inc)%mod;
                    }
                }
            }
        }
    }
}

// void test() {
//     cout<<"5/6: "<<5*inv[6]%mod<<endl;
//     cout<<"1/2: "<<1*inv[2]%mod<<endl;
//     cout<<"1/3: "<<1*inv[3]%mod<<endl;
//     cout<<"2/3: "<<2*inv[3]%mod<<endl;
//     cout<<"8/3: "<<8*inv[3]%mod<<endl;
//     cout<<"1/4: "<<1*inv[4]%mod<<endl;
// }

i32 main() {
    FRR("recollector.in");
    FRW("recollector.out");
    // FRR("recollector7.in");
    // FRW("my.out");
    init_inv();
    // test();
    scanf("%lld %lld",&c,&T);
    while (T--) {
        memset(h,-1,sizeof(h)),tot=0;
        _rep(i,0,N-1) _rep(j,0,N-1) pre[i][j]=suf[i][j]=g[i][j]=0;
        scanf("%lld",&n);
        _rep(i,1,n-1) {
            int a,b;
            scanf("%lld %lld",&a,&b);
            add(a,b),add(b,a);
        }
        init(1,0,1);
        dfs(1,0);
        // _rep(i,1,n) _rep(j,1,3) printf("g[%lld][%lld] = %lld\n",i,j,g[i][j]);
        // _rep(i,1,n) printf("f[%lld] = %lld\n",i,f[i]);
        int ans=0;
        _rep(i,2,n) ans=(ans+(i64)(1LL-f[i])*sz[i])%mod;
        // printf("pre[6][1] = %lld\n",pre[6][1]);
        // printf("suf[4][1] = %lld\n",suf[4][1]);
        ans=(ans%mod+mod)%mod;
        printf("%lld\n",ans);
        // TIMESTAMP
    }
    return 0;
}

/*
0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/