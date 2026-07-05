#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    std::vector<int> a(n+19);
    int tt=0;
    for(int i=0;i<m;i++){
        a[u[i]]^=1;a[v[i]]^=1;
        if(u[i]!=n&&v[i]!=n)tt++;
    }
    int sm=0;
    for(int i=1;i<=n;i++)sm+=(a[i]^1);
    if(k%4==3)report(n*(n-1)/2-sm/2);
    else if(k%4==1){
        sm-=(a[n]^1);
//            std::cerr<<sm<<" aa"<<tt<<" "<<std::endl;
        if(((n-2)*(n-1)/2+tt+sm/2)&1){
//            std::cerr<<sm<<" bb"<<tt<<" "<<std::endl;
            if(sm>1)report(n*(n-1)/2-sm/2-(a[n]^1));
            else report(n*(n-1)/2-3-(a[n]^1));
        }
        else report(n*(n-1)/2-sm/2-(a[n]^1));
    }
    else report(n*(n-1)/2-((n*(n-1)/2-m)&1));
}
