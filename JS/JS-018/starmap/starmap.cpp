#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return ;
}
bool e[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    memset(e,0,sizeof(e));
    for(int i=0;i<m;++i)
        e[u[i]][v[i]]=true;
    report(n*(n-1)/2);
    if(k==2) {
        vector <int> rep;
        for(int i=1;i<=n;++i)
            for(int j=i+1;j<=n;++j)
                if(!e[i][j] && i!=j) {
                    rep.clear();
                    rep.push_back(i);
                    rep.push_back(j);
                    invert(rep);
                }
    }
    return ;
}