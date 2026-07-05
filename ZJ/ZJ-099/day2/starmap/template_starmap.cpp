#include "starmap.h"
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int ans=0;
    for(int i=0;2*i+1<k;i++){
        ans=std::max(ans,(n-1)*n/2-(n*(n-1)/2-m)%((k-1)*k/2-2*i));
    }
    report(ans);
}
