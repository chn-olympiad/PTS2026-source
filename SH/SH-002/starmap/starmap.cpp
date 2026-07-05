#include "starmap.h"
#include<cstdio>
#include<vector>
#include<cstring>
#include<iostream>
#include<algorithm>
using namespace std;
typedef long long LL;
const int N=509;
int n,m,k;
bool g[N][N],g1[N];
void init(int c, int t) {
    return;
}
void starmap(int _n, int _m, int _k, int p, std::vector<int> _u, std::vector<int> _v) {
    memset(g,0,sizeof(g));
    n=_n,m=_m,k=_k;
    for(int i=0;i<m;i++) g[_u[i]][_v[i]]=1;
    memcpy(g1,g[1],sizeof(g[1]));
    for(int i=2;i<=n;i++) for(int j=i+1;j<=n;j++) if(!g[i][j]) g1[i]^=1,g1[j]^=1;
    vector<int> vec;
    for(int i=2;i<=n;i++) if(!g1[i]) vec.push_back(i);
    // printf("vec: "); for(int &x:vec) printf("%d ",x); puts("");
    report(n*(n-1)/2-(vec.size()+1>>1));
    for(int i=2;i<=n;i++) for(int j=i+1;j<=n;j++) if(!g[i][j]) invert(vector<int>({1,i,j}));
    for(int i=0;i+1<vec.size();i+=2) invert(vector<int>({1,vec[i],vec[i+1]}));
}
