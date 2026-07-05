#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
int a[601][601];
void init(int c, int t)
{
    return ;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    for(int i=0;i<m;i++) a[u[i]]a[v[i]]=a[v[i]][u[i]]=1;
    report((n*(n-1))/2);
}
