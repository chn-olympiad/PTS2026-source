#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int f[1005][1005];
vector<int> t;
vector<vector<int> > g;
void init(int c, int t){

}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
    srand(time(0));
    int T = 10000, ans = m;
    while(T--){
        memset(f, 0, sizeof(f));
        for(int i = 0; i < m; i++){
            f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
        }
        for(int i = 1; i <= p; i++){
            t.clear();
            for(int j = 1; j <= k; j++){
                t.push_back(rand() % n + 1);
            }
            sort(t.begin(), t.end());
            int flag = 0;
            for(int j = 1; j < k; j++){
                if(t[j] == t[j - 1]){
                    flag = 1;
                    break;
                }
            }
            if(flag){
                continue;
            }
            for(int i = 0; i < k; i++){
                for(int j = i + 1; j < k; j++){
                    f[t[i]][t[j]] ^= 1, f[t[j]][t[i]] ^= 1;
                }
            }
        }
        int sum = 0;
        for(int i = 1; i <= n; i++){
            for(int j = i + 1; j <= n; j++){
                sum += f[i][j];
            }
        }
        ans = max(ans, sum);
    }
    report(ans);
    T = 10000;
    while(T--){
        memset(f, 0, sizeof(f));
        for(int i = 0; i < m; i++){
            f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
        }
        g.clear();
        for(int i = 1; i <= p; i++){
            t.clear();
            for(int j = 1; j <= k; j++){
                t.push_back(rand() % n + 1);
            }
            sort(t.begin(), t.end());
            int flag = 0;
            for(int j = 1; j < k; j++){
                if(t[j] == t[j - 1]){
                    flag = 1;
                    break;
                }
            }
            if(flag){
                continue;
            }
            for(int i = 0; i < k; i++){
                for(int j = i + 1; j < k; j++){
                    f[t[i]][t[j]] ^= 1, f[t[j]][t[i]] ^= 1;
                }
            }
            g.push_back(t);
        }
        int sum = 0;
        for(int i = 1; i <= n; i++){
            for(int j = i + 1; j <= n; j++){
                sum += f[i][j];
            }
        }
        if(sum == ans){
            for(auto i : g){
                invert(std::vector<int> i);
            }
        }
    }
    return;
}
