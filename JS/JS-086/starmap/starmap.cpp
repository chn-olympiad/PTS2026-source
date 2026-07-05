#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 505;
int cc, tt;
void init(int c, int t) {
    cc = c, tt = t;
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    vector<vector<int> >f(n, vector<int>(n, 0));
    for(int i = 0; i < m; i++){
        --u[i], --v[i];
        f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
        if(u[i] > v[i]) swap(u[i], v[i]);
    }
    int all = (n - 1) * n / 2;
    int once = (k - 1) * k / 2;
    if(k == 2){
        report(all);
        for(int i = 0; i < n; i++){
            for(int j = i + 1; j < n; j++){
                if(!f[i][j]){
                    invert(vector<int>{i + 1, j + 1});
                }
            }
        }
        return;
    }
    if(k == 3){
        bitset<500>b[500];
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                if(i != j && !f[i][j]){
                    b[i][j] = 1;
                }
            }
        }
        bool flag = 1;
        vector<vector<int> >ans;
        while(flag){
            flag = 0;
            for(int x = 0; x < n; x++){
                if(b[x].count() >= 2){
                    flag = 1;
                    int y = b[x]._Find_first();
                    b[x][y] = 0, b[y][x] = 0;
                    int z = b[x]._Find_first();
                    b[x][z] = 0, b[z][x] = 0;
                    b[y][z] = b[z][y] = 1 - b[y][z];

                    ans.push_back(vector<int>{x + 1, y + 1, z + 1});
                    break;
                }
            }
        }
        int cnt = 0;
        for(int i = 0; i < n; i++){
            for(int j = i + 1; j < n; j++){
                if(b[i][j]) cnt++;
            }
        }
        report(all - cnt);
        for(auto it : ans){
            invert(it);
        }
        //cerr << 1.0 * clock() / CLOCKS_PER_SEC << 's' << '\n';
        return;
    }
}
