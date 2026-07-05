#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 500 + 10;
int du[N];
void init(int c, int t) {
    
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    for(int i = 1; i <= n; i++) du[i] = 0;
    for(int i = 0; i < m; i++)  du[u[i]]++, du[v[i]]++;
    int ans = 0;
    for(int i = 1; i <= n; i++){
        if((n - 1 - du[i]) & 1) ans++;
    }
    report(n * (n - 1) / 2 - ans / 2);
}