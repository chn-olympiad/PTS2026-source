#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

void init(int c, int t){}

bool ins[10][10];
vector<int> vc;

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
    for(int i = 0; i < (1 << n); i++)
        if(__builtin_popcount(i) == k) vc.push_back(i);
    const int len = vc.size();
    int ans = 0, mx = 0;
    for(int i = 0; i < (1 << len); i++){
        memset(ins, 0, sizeof ins);
        for(int j = 0; j < m; j++)
            ins[u[j]][v[j]] = ins[v[j]][u[j]] = 1;
        for(int j = 0; j < len; j++)
            if((i >> j) & 1)
                for(int l = 0; l < len; l++) if((vc[j] >> l) & 1)
                    for(int r = l + 1; r < len; r++) if((vc[j] >> r) & 1)
                        ins[l + 1][r + 1] ^= 1, ins[r + 1][l + 1] ^= 1;
        int sum = 0;
        for(int l = 1; l <= n; l++)
            for(int r = l + 1; r <= n; r++)
                sum += ins[l][r];
        if(sum > ans){
            ans = sum;
            mx = i;
        }
    }
    report(ans);
    for(int i = 0; i < len; i++)
        if((mx >> i) & 1){
            vector<int> tmp;
            for(int j = 1; j <= n; j++)
                if((vc[i] >> j - 1) & 1)
                    tmp.push_back(j);
            invert(tmp);
        }
}