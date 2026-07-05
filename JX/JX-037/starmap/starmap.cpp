#include <iostream>
#include <vector>
#include <cstring>
#include "starmap.h"
using namespace std;
const int M = 1e6 + 5;
const int N = 1e2 + 5;
int d[N][N];
int kkk;
void init(int c, int t){

}
vector<vector<int> > ok;
int vis[M];
vector<int> ans;
int huan(vector<int> ve){
    int cnt = 0;
    for(int i : ve){
        for(int j : ve){
            if(i == j) continue;
            cnt += d[i][j];
        }
    }
    return cnt / 2;
}
void upd(vector<int> ve){
    for(int i : ve){
        for(int j : ve){
            d[i][j] ^= 1;
        }
    }
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
    ok.clear();
    ans.clear();
    memset(d, 0, sizeof(d));
    memset(vis, 0, sizeof(vis));
    for(int i = 0;i < u.size();i++){
        d[u[i]][v[i]] = d[v[i]][u[i]] = 1;
    }
    for(int i = 1;i < (1 << n) - 1;i++){
        if(__builtin_popcount(i) == k){
            vector<int> vvv;
//            cerr << ":::";
            for(int j = 1;j <= n;j++){
                if((i >> (j - 1)) & 1){
                    vvv.push_back(j);
                }
            }
//            cerr << '\n';
            ok.push_back(vvv);
        }
    }
    for(int i = 1;i <= p;i++){
        int mn = 0x3f3f3f3f, mnind = -1;
        for(int j = 0;j < ok.size();j++){
            if(vis[j]) continue;
            int h = huan(ok[j]);
            if(h < mn){
                mn = h, mnind = j;
            }
        }
        if(mn * 2 < k * (k - 1) / 2){
            ans.push_back(mnind);
            vis[mnind] = 1;
            upd(ok[mnind]);
        }
    }
    vector<int> vvv;
    for(int i = 1;i <= n;i++){
        vvv.push_back(i);
    }
//    cerr << "::::" << huan(vvv) << '\n';
    report(huan(vvv));
    for(int i : ans){
        invert(ok[i]);
    }
}
