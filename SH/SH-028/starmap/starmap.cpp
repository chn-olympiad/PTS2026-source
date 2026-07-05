#include <bits/stdc++.h>
#include "starmap.h"
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
using namespace std;
const int N=505;
int deg[N];

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u,
    vector<int> v) {
    int ans=n*(n-1)/2,cur=0;
    for(int i=1;i<=n;i++) deg[i]=0;
    for(int i=0;i<m;i++) deg[u[i]]++,deg[v[i]]++;
    for(int i=1;i<=n;i++) deg[i]=n-1-deg[i];
    for(int i=1;i<=n;i++)
    {
        deg[i]%=(k-1);
        cur+=min(deg[i],k-1-deg[i]);
    }
    report(ans-cur/2);
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static && ./starmap