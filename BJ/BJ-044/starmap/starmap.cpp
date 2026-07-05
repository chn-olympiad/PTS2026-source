#include "starmap.h"

void init(int c, int t) {
    return;
}
int ds[509];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=1;i<=n;i++){
        ds[i]=0;
    }
    for(int i=0;i<m;i++){
        ds[u[i]]++,ds[v[i]]++;
    }
    int g;
    g=2*(k-1);
    int ans;
    ans=0;
    for(int i=1;i<=n;i++){
        int z;
        z=n-1-(ds[i]-(n-1-ds[i]));
        z%=g;
        z/=2;
        ds[i]=n-1-z;
        ans+=ds[i];
        //cout<<ds[i]<<endl;
    }
    ans/=2;
    report(ans);
}
