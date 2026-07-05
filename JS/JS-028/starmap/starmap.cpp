#include "starmap.h"
#include<bits/stdc++.h>
#ifdef LOCAL
#define debug(...) fprintf(stderr,__VA_ARGS__)
#else
#define debug(...) __VA_ARGS__
#endif
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
using namespace std;
const int N=505;
int tcid;
void init(int c, int t) {
    tcid=c;
    return;
}
int deg[N];
bool ed[N][N];
set<int> G[N];
int fa[N];
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    // if(5<=tcid&&tcid<=7) {
        #define odd(u) ((n-1-deg[u])&1)
        rep(i,1,n) deg[i]=fa[i]=0;
        rep(i,0,m-1) deg[u[i]]++,deg[v[i]]++;
        int cnt=0;
        rep(i,1,n) cnt+=odd(i);
        report(n*(n-1)/2-cnt/2);
        rep(i,1,n) G[i].clear();
        rep(i,1,n) rep(j,1,n) ed[i][j]=0;
        rep(i,0,m-1) {
            if(odd(u[i])&&odd(v[i])) deg[u[i]]--,deg[v[i]]--;
            else ed[u[i]][v[i]]=ed[v[i]][u[i]]=1;
        }
        rep(i,1,n) rep(j,1,n) if(odd(i)&&odd(j)) deg[i]++,deg[j]++,ed[i][j]=ed[j][i]=1;
        rep(i,1,n) rep(j,1,i-1) if(!ed[i][j]) G[i].insert(j),G[j].insert(i);
        // rep(i,1,n) for(int j:G[i]) if(i<j) debug("(%d,%d)\n",i,j);
        rep(i,1,n) while(!G[i].empty()) {
            memset(fa,0,sizeof(fa));
            int u=i;
            fa[u]=-1;
            while(1) {
                // debug("u=%d\n",u);
                int v=*G[u].begin();
                if(v==fa[u]) v=*next(G[u].begin());
                if(fa[v]) {
                    // debug("(%d,%d)\n",u,v);
                    vector<int> C;
                    for(int w=u;w!=v&&w;w=fa[w]) C.push_back(w),G[w].erase(fa[w]),G[fa[w]].erase(w);
                    C.push_back(v),G[u].erase(v),G[v].erase(u);
                    int k=C.size();
                    // debug("cycle: ");
                    // for(int u:C) debug("%d ",u);
                    // debug("\n");
                    assert(k>=3);
                    rep(i,0,k-3) invert({C[0],C[i+1],C[i+2]});
                    break;
                }
                fa[v]=u,u=v;
            }
        }
    // }
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -Wall -fsanitize=address,undefined -DLOCAL
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static -Wall -DLOCAL
for i in 4; do echo $i; ./starmap < starmap$i.in > starmap$i.out; diff starmap$i.out starmap$i.ans -Z; done
*/