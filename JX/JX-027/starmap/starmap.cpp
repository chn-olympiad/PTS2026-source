#include "starmap.h"
#include <bits/stdc++.h>
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    //int tt[100][100] = {0}; 
  //  mp.clear();
    int l = 0,maxn = 0;
    int t[110][110];
    memset(t,0,sizeof(t));
    bool s[100][100] = {0};
    bool h[100][100] = {0};
    for (int i = 0; i < (1 << n); i++){
        int sum = 0;
        for (int j = 1; j <= n; j++){
            if ((i&(1 << (j - 1))) > 0) sum++;
        }
        if (sum == k){
            int hh = 0;
            l++;
            for (int j = 1; j <= n; j++){
                if ((i&(1 << (j - 1))) > 0) t[l][++hh] = j;
            }
        }
    }
    for (int i = 0; i < m; i++){
        s[u[i]][v[i]] = 1;
        s[v[i]][u[i]] = 1;
    }
    if (l <= 22){
        int maxn = 0,tt = 0;
        for (int i = 0; i < (1 << l); i++){
            memcpy(h,s,sizeof(h));
            for (int f = 1; f <= l; f++){
                if ((i&(1 << (f - 1))) > 0){
                    for (int j = 1; j <= k; j++){
                        for (int s = j + 1; s <= k; s++){
                            h[t[f][j]][t[f][s]] ^= 1;
                            h[t[f][s]][t[f][j]] ^= 1;
                        }
                    }
                }
            }
        int sum = 0;
        for (int j = 1; j <= n; j++){
            for (int s = 1; s < j; s++){
                if (h[j][s] == 1) sum++;
            }
        }
        if (sum > maxn) maxn = sum,tt = i;
        }    
        report(maxn);
        for (int i = 1; i <= l; i++){
            if ((tt&(1 << (i - 1))) > 0){
                std::vector<int> q;
                for (int j = 1; j <= k; j++) q.push_back(t[i][j]);
                invert(q);
            }
        }
    }else{
        report(n*(n - 1)/2);
    }
}

