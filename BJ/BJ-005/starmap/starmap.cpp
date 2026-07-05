#include "starmap.h"
#include <vector>
#include <algorithm>
#include <iostream>
#include <bitset>
const int MAXN = 505;
int deg[MAXN],id[MAXN][MAXN],idtop;
bool typ[MAXN];
std::vector <int> g[75 * 75 * 5];
std::bitset <75 * 75 + 5> f1[75 * 75 + 5],f2[75 * 75 + 5];
std::bitset <MAXN * MAXN + 5> a,ini;
void init(int c,int t){
}
void getans(int n,int k){
    if(n > 70){
        return;
    }
    int top = 0;
    for(int i = 1;i <= k + 1;i++){
        g[++top].clear();
        for(int j = 1;j <= k + 1;j++){
            if(i != j){
                g[top].push_back(j);
            }
        }
    }
    for(int i = 1;i <= k + 2;i++){
        for(int j = i + 1;j <= k + 2;j++){
            g[++top].clear();
            for(int K = 1;K <= k + 2;K++){
                if(i != K && j != K){
                    g[top].push_back(K);
                }
            }
        }
    }
    for(int i = k + 3;i <= n;i++){
        for(int j = 1;j <= k;j++){
            g[++top].clear();
            for(int K = 1;K <= k;K++){
                if(j != K){
                    g[top].push_back(K);
                }
            }
            g[top].push_back(i);
        }
        for(int j = k + 1;j <= i - 1;j++){
            g[++top].clear();
            for(int K = 1;K <= k - 2;K++){
                g[top].push_back(K);
            }
            g[top].push_back(j);
            g[top].push_back(i);
        }
    }
    for(int i = 1;i <= idtop;i++){
        f1[i].reset();
        f2[i].reset();
    }
    for(int i = 1;i <= top;i++){
        std::bitset <75 * 75 + 5> now1,now2;
        for(int j = 0;j < g[i].size();j++){
            for(int K = j + 1;K < g[i].size();K++){
                now1[id[g[i][j]][g[i][K]]] = 1;
            }
        }
        now2[i] = 1;
        for(int j = 1;j <= idtop;j++){
            if(now1[j]){
                if(!f1[j][j]){
                    f1[j] = now1;
                    f2[j] = now2;
                    break;
                }
                now1 ^= f1[j];
                now2 ^= f2[j];
            }
        }
    }
    std::bitset <75 * 75 + 5> res,ini2,a2;
    for(int i = 1;i <= idtop;i++){
        ini2[i] = ini[i];
        a2[i] = a[i];
    }
    for(int i = 1;i <= idtop;i++){
        if(ini2[i] != a2[i]){
            ini2 ^= f1[i];
            res ^= f2[i];
        }
    }
    for(int i = 1;i <= top;i++){
        if(res[i]){
            invert(g[i]);
        }
    }
}
void starmap(int n,int m,int k,int p,std::vector <int> u,std::vector <int> v){
    idtop = 0;
    for(int i = 1;i <= n;i++){
        for(int j = i + 1;j <= n;j++){
            id[i][j] = ++idtop;
        }
    }
    ini.reset();
    a.set();
    for(int i = 0;i < m;i++){
        ini[id[u[i]][v[i]]] = 1;
    }
    if(k % 4 == 2){
        report(n * (n - 1) / 2);
        getans(n,k);
        return;
    }
    if(k % 4 == 0){
        int ret = n * (n - 1) / 2;
        if(ret % 2 != m % 2){
            ret--;
        }
        report(ret);
        a[idtop] = 0;
        getans(n,k);
        return;
    }
    for(int i = 1;i <= n;i++){
        deg[i] = 0;
    }
    for(int i = 0;i < m;i++){
        deg[u[i]]++;
        deg[v[i]]++;
    }
    int cnt[2] = {0,0};
    std::vector <int> vec[2];
    for(int i = 1;i < n;i++){
        cnt[deg[i] % 2]++;
        vec[deg[i] % 2].push_back(i);
    }
    int ret = 0,ps = 0,flg = 0;
    if(k % 4 == 3){
        for(int i = 0;i < n;i += 2){
            int tmp = (n - 1) * (n - 2) / 2;
            if((n - 1) % 2){
                tmp -= i / 2;
            }
            else{
                tmp -= (n - 1 - i) / 2;
            }
            tmp += std::min(n - 1 - i,cnt[1]) + std::min(i,cnt[0]);
            if(ret < tmp){
                ret = tmp;
                ps = i;
            }
        }
    }
    else{
        for(int i = 0;i < n;i += 2){
            int tmp = (n - 1) * (n - 2) / 2;
            if((n - 1) % 2){
                tmp -= i / 2;
            }
            else{
                tmp -= (n - 1 - i) / 2;
            }
            tmp += std::min(n - 1 - i,cnt[1]) + std::min(i,cnt[0]);
            int flag = 0;
            if(tmp % 2 != m % 2){
                if(tmp < n * (n - 1) / 2){
                    tmp--;
                    flag = 1;
                }
                else{
                    tmp -= 3;
                    flag = 2;
                }
            }
            if(ret < tmp){
                ret = tmp;
                ps = i;
                flg = flag;
            }
        }
    }
    report(ret);
    int now = 0;
    for(int i = 1;i <= n;i++){
        typ[i] = 0;
    }
    for(int i = 0;i < vec[0].size();i++){
        if(now < ps){
            now++;
            typ[vec[0][i]] = 1;
        }
    }
    for(int i = 0;i < vec[1].size();i++){
        if(now < ps){
            now++;
            typ[vec[1][i]] = 1;
        }
    }
    int pre = 0;
    for(int i = 1;i < n;i++){
        if(((n - 1) % 2 && typ[i]) || (!((n - 1) % 2) && !typ[i])){
            if(!pre){
                pre = i;
            }
            else{
                a[id[pre][i]] = 0;
                pre = 0;
            }
        }
    }
    for(int i = 1;i < n;i++){
        if((deg[i] % 2 && !typ[i]) || (!(deg[i] % 2) && typ[i])){
            a[id[i][n]] = 1;
        }
        else{
            a[id[i][n]] = 0;
        }
    }
    if(flg){
        if(flg == 1){
            for(int i = 1;i <= n;i++){
                for(int j = i + 1;j <= n;j++){
                    for(int K = j + 1;K <= n;K++){
                        if((int)a[id[i][j]] + (int)a[id[i][K]] + (int)a[id[j][K]] == 2){
                            a[id[i][j]] = !a[id[i][j]];
                            a[id[i][K]] = !a[id[i][K]];
                            a[id[j][K]] = !a[id[j][K]];
                            flg = 0;
                            break;
                        }
                    }
                    if(!flg){
                        break;
                    }
                }
                if(!flg){
                    break;
                }
            }
        }
        else{
            a[id[1][2]] = a[id[1][3]] = a[id[2][3]] = 0;
        }
    }
    if(k == 3){
        for(int i = 1;i < n;i++){
            for(int j = i + 1;j < n;j++){
                if(a[id[i][j]] != ini[id[i][j]]){
                    std::vector <int> tmp;
                    tmp.push_back(i);
                    tmp.push_back(j);
                    tmp.push_back(n);
                    invert(tmp);
                }
            }
        }
        return;
    }
    getans(n,k);
}
