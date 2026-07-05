#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define ll int
const ll inf = 1e9;
#define Max(x,y) x = max(x,y)
#define Min(x,y) x = min(x,y)
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
void init(int c, int t) {
    return;
}
const ll N = 505;
ll nn;
ll d[N];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    nn = n;
    ll i,j;
    fr(i,1,n) d[i] = 0;
    fr(i,0,m-1) d[u[i]]++, d[v[i]]++;
    if (k&1){
        ll ans = 0;
        fr(i,1,n) ans += ((n-1-d[i])/2)*2 + d[i];
        // printf("ans = %lld\n",ans);
        ans /= 2;
        report(ans);
        return ;
    }
    else {
        ll ans = n*(n-1)/2;
        if ((m&1)!=((n*(n-1)/2)&1) && !((k*(k-1)/2)&1)) ans--;
        report(ans);
        return ;
    }
    // printf("ans = %d\n",ans/2);
    // ans /= 2;
    // report(ans);
    // exit(0);
}
//g++ grader.cpp starmap.cpp -o a -std=gnu++14 -O2 -static