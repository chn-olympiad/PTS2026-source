#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    ;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    vector<int> deg(n, 0);
    for(int i = 0; i < m; i++) {
        u[i]--, v[i]--;
        deg[u[i]]++, deg[v[i]]++;
    }
    int ans1, ans2, ans;
    if(~k & 1) {
        ans1 = n * (n - 1) / 2;
        if((k * (k - 1) / 2) & 1) {
            ans2 = n * (n - 1) / 2;
        }
        else {
            ans2 = n * (n - 1) / 2;
            if((n * (n - 1) / 2 - m) & 1) ans2--;
        }
        ans = ans2;
    }
    else if((k * (k - 1) / 2) & 1) {
        ans1 = n * (n - 1) / 2;
        int ct = 0;
        for(int i = 0; i < n; i++) if((deg[i] ^ n ^ 1) & 1) ct++;
        ans1 -= ct >> 1;
        ans = ans1;
    }
    else  {
        ans1 = n * (n - 1) / 2;
        int ct = 0;
        for(int i = 0; i < n; i++) if((deg[i] ^ n ^ 1) & 1) ct++;
        ans1 -= ct >> 1;
        if((ans1 ^ m) & 1) {
            ans1--;
            if(n * (n - 1) / 2 - ans1 == 1) ans1 -= 2;
        }
        ans = ans1;    
    }
    report(ans);
    return ;
}