#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    int t=k*(k-1)/2,g=min(m%t,t-m%t),ans;
    ans=(n*(n-1)/2-g)/t*t;
    if(ans+max(m%t,t-m%t)>n*(n-1)/2) ans+=g;
    else ans+=max(m%t,t-m%t);
    report(ans);
}
