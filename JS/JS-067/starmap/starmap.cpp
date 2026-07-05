#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t)
{
    return;
}
int f[509][509];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    for(int i=0;i<m;i++)
    {
        f[u[i]][v[i]]=1;
        f[v[i]][u[i]]=1;;
    }


    return;
}
