#include "starmap.h"
const int N=500;
int a[N+5][N+5];
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    report(n*(n-1)/2);
    if(k==2){
        for(int i=1;i<=n;++i){
            for(int j=1;j<=n;++j) a[i][j]=0;
        }
        for(int i=0;i<m;++i) a[u[i]][v[i]]=1;
        for(int i=1;i<n;++i){
            for(int j=i+1;j<=n;++j){
                if(!a[i][j]) invert(std::vector<int>{i,j});
            }
        }
    }
}
