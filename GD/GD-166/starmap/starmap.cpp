#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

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
#define u32 unsigned
#define i64 long long
#define u64 unsigned long long

typedef pair<int,int> pii;

const int N=505;
const int M=250005;

int cc,T;
int e[M],ne[M],h[N],tot;
bool G[N][N];
bool vis[265];

void add(int a,int b) {
    e[tot]=b,ne[tot]=h[a],h[a]=tot++;
}

void init(int c,int t) {
    cc=c,T=t;
}

int ans;

void dfs(int n,int k,int d) {
    if (d>=20) return;
    int sum=0;
    _rep(i,1,n) _rep(j,i+1,n) if (G[i][j]) sum++;
    ans=max(ans,sum);
    _rep(i,1,(1<<n)-1) if (!vis[i]) {
        int j=i,popc=0;
        while (j) popc+=(j&1),j>>=1;
        if (popc!=k) continue;
        _rep(j,1,n) _rep(t,j+1,n) if (((i>>(j-1))&1) && ((i>>(t-1))&1)) {
            G[j][t]^=1;
            G[t][j]^=1;
        }
        vis[i]=true;
        dfs(n,k,d+1);
        vis[i]=false;
        _rep(j,1,n) _rep(t,j+1,n) if (((i>>(j-1))&1) && ((i>>(t-1))&1)) {
            G[j][t]^=1;
            G[t][j]^=1;
        }
    }
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    if (cc<=2) {
        memset(G,0,sizeof(G));
        memset(vis,0,sizeof(vis));
        _rep(i,0,m-1) G[u[i]][v[i]]=G[v[i]][u[i]]=1;
        ans=0;
        dfs(n,k,1);
        report(ans);
    } else if (5<=cc && cc<=7) {
        memset(h,-1,sizeof(h)),tot=0;
        memset(G,0,sizeof(G));
        _rep(i,0,m-1) add(u[i],v[i]),add(v[i],u[i]),G[u[i]][v[i]]=G[v[i]][u[i]]=1;
        vector<vector<int>> res;
        int cnt=0;
        while (cnt<p) {
            bool ok=false;
            _rep(i,1,n) _rep(j,i+1,n) if (!G[i][j]) _rep(t,j+1,n) {
                if (!G[i][t] && !G[j][t] && cnt<p) {
                    vector<int> op;
                    op.emplace_back(i);
                    op.emplace_back(j);
                    op.emplace_back(t);
                    res.emplace_back(op);
                    G[i][j]^=1;
                    G[j][i]^=1;
                    G[i][t]^=1;
                    G[t][i]^=1;
                    G[j][t]^=1;
                    G[t][j]^=1;
                    ok=true;
                    cnt++;
                }
            }
            if (ok) continue;
            _rep(i,1,n) {
                _rep(j,i+1,n) {
                    _rep(t,j+1,n) {
                        if (!G[i][t] && !G[j][t] && cnt<p) {
                            vector<int> op;
                            op.emplace_back(i);
                            op.emplace_back(j);
                            op.emplace_back(t);
                            res.emplace_back(op);
                            G[i][j]^=1;
                            G[j][i]^=1;
                            G[i][t]^=1;
                            G[t][i]^=1;
                            G[j][t]^=1;
                            G[t][j]^=1;
                            ok=true;
                            cnt++;
                        }
                    }
                }
            }
            if (!ok) break;
        }
        int ans=0;
        _rep(i,1,n) _rep(j,i+1,n) if (G[i][j]) ans++;
        report(ans);
        _iter(it,res) invert(*it);
    }
}

/*
void report(int c);
void invert(vector<int> s);
*/