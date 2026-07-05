#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 505;
int ind[N];
void init(int c, int t) ;
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for(int i = 1; i <= n; i++) ind[i] = 0;
    for(int i = 0; i < m; i++) ind[u[i]]++, ind[v[i]]++;
    int ans = 0;
    for(int i = 1; i <= n; i++) {
        if(ind[i] % 2 == (n - 1) % 2) ans += n - 1;
        else ans += n - 2;
    }
    ans = ans / 2;
    report(ans);
    vector<int> tmp;
    for(int i = 1; i <= k; i++) tmp.push_back(i);
    invert(tmp);
}
