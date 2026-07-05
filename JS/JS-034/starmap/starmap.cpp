#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
#define test(x) cerr << "Test: " << (x) << '\n';
vector<vector<int> > c, Q;
void init(int c, int t) {
    return;
}
const int N = 520;
int g[N][N], up, K, o[N];
void dfs(int u,int len) {
    if (len==K) {
        vector<int> res(K);
        for (int i=1;i<=len;++i) res[i-1]=o[i];
        c.push_back(res);
        return ;
    }
    if (u==up+1) return ;
    dfs(u+1,len);
    o[++len]=u;
    dfs(u+1,len);
    o[len--]=0;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    c.clear(); Q.clear();
    up=n; K=k;
    for (int i=1;i<=n;++i) for (int j=1;j<=n;++j) g[i][j]=0;
    for (int i=0;i<m;++i) {
        g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    }
    dfs(1,0); // test(c.size());
    for (int _=1;_<=p;++_) {
        int ok=1;
        for (auto v:c) {
            int len=v.size(),cnt=0;
            for (int i=0;i<len;++i) for (int j=i+1;j<len;++j) {
                cnt+=g[v[i]][v[j]]==0;
            }
            int tot=(len-1)*len/2;
            if (cnt>tot/2) {
                for (int i=0;i<len;++i) for (int j=i+1;j<len;++j) g[v[i]][v[j]]^=1;
                Q.push_back(v); // test(cnt);
                // for (int x:v) cout<<x<<' '; cout<<endl;
                ok=0; break;
            }
        }
        if (ok) break;
    }
    int cnt=0;
    for (int i=1;i<=n;++i) for (int j=i+1;j<=n;++j) cnt+=g[i][j];
    report(cnt);
    for (auto v:Q) invert(v);
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static && ./starmap
*/