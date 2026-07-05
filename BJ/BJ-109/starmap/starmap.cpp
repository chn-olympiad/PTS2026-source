#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int C,T;
int t[505][505];

void init(int c, int t) {
    C=c,T=t;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    //printf("%d %d %d %d\n",n,m,k,p);
        int U,V;
    for(int i=1;i<=n;i++) t[i][0]=0;
    for(int i=0;i<m;i++){
        U=u.back(),V=v.back();
        u.pop_back(),v.pop_back();
        t[U][++t[U][0]]=V;
        t[V][++t[V][0]]=U;
    }
    int ans=0;
    if(k%2==1) for(int i=1;i<=n;i++) if((n-1-t[i][0])&1) ans++;
    report((n*(n-1)-ans)/2);
}
