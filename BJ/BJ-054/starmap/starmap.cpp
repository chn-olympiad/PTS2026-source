#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int C,T;
void init(int c, int t) {
    C = c,T = t;
    return;
}
inline int id(int x,int y,int n){
    x++,y++;
    return (n - 1 + n - (x - 1)) * (x - 1) / 2 + y - x - 1;
}
long long g[1 << 10],ori;
bool f[1 << 28];
int cnt[1 << 20];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    int ans = 0;
    if(C <= 100){
        ori = 0;
        for(int i = 0;i < u.size();i++){
            ori += (1 << id(u[i],v[i],n));
        }
        int tot = 0;
        for(int i = 1;i < (1 << id(n - 1,n,n));i++) if(f[i]) ans = max(ans,cnt[i]);
        for(int i = 1;i < (1 << n);i++){
            cnt[i] = 0;
            for(int j = 0;j < n;j++) cnt[i] += ((i >> j) & 1);
            if(cnt[i] != k) continue;
            ++tot;
            g[tot] = 0;
            for(int j = 0;j < n;j++){
                if(!((i >> j) & 1)) continue;
                for(int kk = j + 1;kk < n;kk++){
                    if(!((i >> kk) & 1)) continue;
                    //cout << j << '?' << kk <<'?' << id(j,kk,n) <<' ';
                    g[tot] += (1ll << id(j,kk,n));
                }
            }
            //cout << i << '*' << g[tot] << ' ';
        }
        f[0] = 1;
        for(int j = 1;j <= tot;j++) for(int i = 1;i < (1 << id(n - 1,n,n));i++) f[i] = max(f[i],f[i ^ g[j]]);//,cout << i << '?' << f[i] << ' ';
        for(int i = 1;i < (1 << id(n - 1,n,n));i++){
            if(!f[i]) continue;
            int cnt2 = 0,t = id(n - 1,n,n);
            for(int j = 0;j < t;j++) cnt2 += (((i ^ ori) >> j) & 1);
            if(f[i]) ans = max(ans,cnt2);
        }
        report(ans);
        return;
    }
}
