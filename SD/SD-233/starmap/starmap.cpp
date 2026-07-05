#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int id[505][505] , n , k;
void init(int c, int t) {
    int num = 0;
    for (int i = 0;i < 8;++i){
        for (int j = i + 1;j < 8;++j){
            id[i][j] = id[j][i] = num;
            num++;
        }
    }
    return;
}
bool f[1 << 28];
int dfs(int s){
    //printf ("   %d\n" , s);
    int num = __builtin_popcount(s);
    if (f[s])return num;
    f[s] = 1;
    for (int x = 1;x < (1 << n);++x){
        if (__builtin_popcount(x) == k){
            int nxt = 0;
            for (int i = 0;i < n;++i){
                if (x & (1 << i)){
                    for (int j = i + 1;j < n;++j){
                        if (x & (1 << j)){
                            nxt ^= (1 << id[i][j]);
                        }
                    }
                }
            }
            num = max(num , dfs(s ^ nxt));
        }
    }
    return num;
}
void starmap(int n, int m, int k, int p, vector<int> u , vector<int> v) {
    if (n <= 8){
        ::n = n;
        ::k = k;
        memset (f , 0 , sizeof f);
        int st = 0;
        for (int i = 0;i < m;++i){
            int x = u[i] , y = v[i];
            st |= (1 << id[x][y]);
        }
        report(dfs(st));
    }else report(n * (n - 1) / 2);
}
/*
g++ grader.cpp starmap.cpp -o a  -Wall -O2 -std=gnu++14
*/
