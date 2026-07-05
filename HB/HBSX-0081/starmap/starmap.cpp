#include "starmap.h"
void init(int c, int t)
{
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    int g[100][100];
    for(i=0;i<m;i++){
        g[u[i]][v[i]]=1;
        g[v[i]][u[i]]=1;
    }
    cnt=m;
    hdx();
}