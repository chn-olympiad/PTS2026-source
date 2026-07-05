#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

void init(int c, int t) {
    return;
}

vector<int> E[310];

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=1;i<=n;i++)
        E[i].clear();
    for(int i=0;i<m;i++){
        E[u[i]].push_back(v[i]);
        E[v[i]].push_back(u[i]);
    }
    if(k^1==0){
        report(n*(n-1)/2);
    }else{
        int ans=0;
        for(int i=1;i<=n;i++){
            int isfull=(E[i].size()^(n-1))&1;
            ans+=n-1-isfull;
        }
        report(ans/2);
    }
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
