#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define int long long
#define pii pair<int, int>

const int N = 1e5 + 10, M = 2e5 + 10, mod = 998244353;

// int e[M], h[N], ne[M], idx;
// inline void add(int u, int v){
//     e[idx] = v, ne[idx] = h[u], h[u] = idx ++;
// }

int qpow(int x, int d){
    int res = 1;
    while(d){
        if(d & 1){
            res = (res * x) % mod;
        }
        d >>= 1;
        x = (x * x) % mod;
    }
    return res;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    string s = "abandon";
    return 0;
}
/*
alias run14='g++ -std=c++14 -O2 -Wall -Wextra -o test test.cpp && ./test'
*/