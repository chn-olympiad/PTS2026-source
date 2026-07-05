#include "starmap.h"
#include<bits/stdc++.h>
#define ull unsigned long long
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define rep(k,l,r) for(int k=l;k<=r;++k)
#define per(k,r,l) for(int k=r;k>=l;--k)
#define chkmin(a,b) a=min(a,b)
#define chkmax(a,b) a=max(a,b)
#define cl(f,x) memset(f,x,sizeof(f))
using namespace std;
void init(int c, int t) {
    return;
}
const int N=5e2+5,M=1e6+5;
int deg[N],q[N],lastt[M],n;
bool mp[N][N],tpop[M],tpush[M];
vector<int> vec;
void dfs(int x) {
    rep(i,1,n) {
        if(mp[i][x]) {
            // debug("%d -> %d\n",i,x);
            mp[i][x]=mp[x][i]=false;
            dfs(i);
        }
    }
    vec.push_back(x);
}
void starmap(int _n, int m, int k, int p, vector<int> u,vector<int> v) {
    n=_n;
    rep(i,1,n)
        deg[i]=n-1;
    cl(mp,true);
    rep(i,0,m-1) {
        mp[u[i]][v[i]]=mp[v[i]][u[i]]=false;
        --deg[u[i]];
        --deg[v[i]];
    }
    rep(i,1,n)
        mp[i][i]=false;
    if(k==3) {
        int c=0,last=0;
        rep(i,1,n) {
            if(deg[i]&1) {
                if(last) {
                    mp[last][i]=!mp[last][i];
                    mp[i][last]=!mp[i][last];
                    last=0;
                    ++c;
                }else
                    last=i;
            }
        }
        report(n*(n-1)/2-c);
        // rep(i,1,n) {
        //     vec.clear();
        //     dfs(i);
        //     debug("start %d\n",i);
        //     for(auto x:vec)
        //         debug("%d ",x);
        //     debug("\n");
        //     cl(tpop,false);
        //     cl(tpush,false);
        //     cl(lastt,0);
        //     per(i,(int)vec.size()-1,0) {
        //         if(lastt[vec[i]]) {
        //             tpush[i]=true;
        //             tpop[lastt[vec[i]]]=true;
        //             debug("(%d,%d)\n",i,lastt[vec[i]]);
        //             lastt[vec[i]]=0;
        //         } else
        //             lastt[vec[i]]=i;
        //     }
        //     stack<int> s;
        //     rep(i,0,(int)vec.size()-2) {
        //         if(tpush[i])
        //             s.push(vec[i]);
        //         if(tpop[i]) {
        //             // debug("%d pop\n",i);
        //             s.pop();
        //             continue;
        //         }
        //         if(vec[i]==s.top()||(i>=1&&vec[i-1]==s.top()))
        //             continue;
        //         assert(!s.empty());
        //         vector<int> t;
        //         t.push_back(vec[i-1]);
        //         t.push_back(vec[i]);
        //         t.push_back(s.top());
        //         invert(t);
        //     }
        // }
        return;
    }
}
