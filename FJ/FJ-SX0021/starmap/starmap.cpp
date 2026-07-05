#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
vector<int>ans;
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v) {
    if(k==1){
        report(u.size());
        return ;
    }
    report(n*(n-1)/2);
        for(int j=1;j<=k;++j)ans.push_back(j);
    for(int i=0;i<u.size();++i){
        ans[0]=u[i];
        ans[1]=v[i];
        invert(ans);
    }
}