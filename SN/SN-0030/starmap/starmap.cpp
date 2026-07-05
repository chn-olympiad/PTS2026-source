#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define int long long
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    report(min(n*(n-1)/2,m+k*(k-1)/2*p));
}
