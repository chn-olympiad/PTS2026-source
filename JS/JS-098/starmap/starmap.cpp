#include "starmap.h"
const int N = 550;
int a[N][N];

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=0;i<m;i++) a[u[i]][v[i]]=1;
    report(n*(n-1)/2);

}
