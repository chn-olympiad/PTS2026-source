#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int MaxN=520;
void init(int c, int t) {
    return;
}
vector<int>G1[MaxN];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=0;i<m;i++){
        G1[u[i]].push_back(v[i]);
        G1[v[i]].push_back(u[i]);
    }
}
