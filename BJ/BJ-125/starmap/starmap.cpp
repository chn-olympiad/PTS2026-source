#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
bitset<100> a[100],ans[100];
int tmp[100],flag[100],ans2[100][100];
inline void add(bitset<100> tmp2,bitset<100> anss,int n,int k){
    for(int i = 1;i <= n * n;i++){
        if(!tmp2[i]){
            continue;
        }
        if(!flag[i]){
            a[i] = tmp2;
            ans[i] = anss;
            ans[i][i] = 1;
            flag[i] = 1;
            for(int j = 1;j <= k;j++){
                ans2[i][j] = tmp[j];
            }
            break;
        }else{
            tmp2 ^= a[i];
            anss ^= ans[i];
        }
    }
}
inline void check(int n,int k){
    bitset<100> tmp2 = 0,tmp3 = 0;
    for(int i = 1;i <= k;i++){
        for(int j = i + 1;j <= k;j++){
            tmp2[(tmp[i] - 1) * n + tmp[j]] = 1;
        }
    }
    add(tmp2,tmp3,n,k);
}
inline void dfs(int x,int l,int n,int k){
    if(x > k){
        check(n,k);
        return;
    }
    for(int i = l;i <= n;i++){
        tmp[x] = i;
        dfs(x + 1,i + 1,n,k);
    }
}
bitset<100> tmpp,tmpp2,tmpp3;
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v) {
    if(n > 8){
        report(n * (n - 1) / 2);
        return;
    }
    for(int i = 1;i <= n * n;i++){
        a[i] = 0;
        flag[i] = 0;
    }
    int s = 0;
    dfs(1,1,n,k);
    int cnt = 0;
    for(int i = 1;i <= n * n;i++){
        if(flag[i]){
            cnt++;
        }
    }
    int anss = cnt;
    for(int i = 0;i < m;i++){
        tmpp[(u[i] - 1) * n + v[i]] = 1;
    }
    for(int i = 0;i < (1 << cnt);i++){
        tmpp2 = tmpp;
        int cnt2 = 0;
        for(int j = 1;j <= n * n;j++){
            if(flag[j]){
                cnt2++;
                if(i & (1 << (cnt2 - 1))){
                    tmpp2 ^= a[j];
                }
            }
        }
        cnt2 = 0;
        for(int j = 1;j <= n * n;j++){
            if(tmpp2[j]){
                cnt2++;
            }
        }
        if(cnt2 > anss){
            anss = cnt2;
        }
    }
    report(anss);
    for(int i = 0;i < (1 << cnt);i++){
        tmpp2 = tmpp;
        tmpp3 = 0;
        int cnt2 = 0;
        for(int j = 1;j <= n * n;j++){
            if(flag[j]){
                cnt2++;
                if(i & (1 << (cnt2 - 1))){
                    tmpp2 ^= a[j];
                    tmpp3 ^= ans[j];
                }
            }
        }
        cnt2 = 0;
        for(int j = 1;j <= n * n;j++){
            if(tmpp2[j]){
                cnt2++;
            }
        }
        if(cnt2 == anss){
            for(int j = 1;j <= n * n;j++){
                if(tmpp3[j]){
                    vector<int> inv;
                    for(int l = 1;l <= k;l++){
                        inv.push_back(ans2[j][l]);
                    }
                    invert(inv);
                }
            }
            break;
        }
    }
}
