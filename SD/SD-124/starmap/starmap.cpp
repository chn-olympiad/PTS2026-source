#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t);
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    vector<int> vec[505];
    for(int i=0;i<m;i++){
        vec[u[i]].push_back(v[i]);
        vec[v[i]].push_back(u[i]);
    }
    int ans=(n-1)*n/2;--k;
    for(int i=1;i<=n;i++){
        int un=n-1-vec[i].size();
        un%=k;
        ans-=min(un,k-un);
        // n-rem;
    }
    report(ans);
}
