#include "starmap.h"
#include<bits/stdc++.h>
#define N 505
using namespace std;
int c,t;
vector<int> g[N];
bitset<N> vis[N];
void init(int c, int t) {
    ::c=c,::t=t;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
        memset(vis,0,sizeof(vis));
    for(int i=1;i<=n;i++) g[i].clear();
    for(int i=0;i<m;i++) g[u[i]].push_back(v[i]),g[v[i]].push_back(v[i]),vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
    vector<int> res;
    for(int i=1;i<=n;i++){
        int cnt=vis[i].count();
        int l=(n-1-cnt)/(k-1);
        int tot=0;
        cout<<cnt<<" "<<i<<" "<<l*(k-1)<<"\n";
        for(int j=1;j<=n;j++) if(i!=j&&tot<l*(k-1)&&!vis[i][j]){
            vis[i][j]=vis[j][i]=1;
            tot++;
        }
        cout<<vis[5][6]<<"\n";
    }
    
    for(int i=1;i<=n;i++) cout<<vis[i].count()<<"\n";
    int r=0;
    for(int i=1;i<=n;i++) r+=vis[i].count();
    cout<<r/2<<"\n";
    // report(6);
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
}
