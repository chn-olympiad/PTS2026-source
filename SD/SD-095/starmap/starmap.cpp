#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

int mp[25][25], C;
void init(int c, int t){
	C = c;
    return ;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
    if(5 <= C){
        vector<int> du;
        du.clear();
        for(int i = 0; i < n; i++) du.push_back(0);

        for(int i = 0; i < m; i++){
            du[u[i] - 1]++; du[v[i] - 1]++;
        }
        if(k % 2 == 0) report(n * (n - 1) / 2);
        else {
            int sum = 0;
            for(int i = 0; i < n; i++) sum += ((du[i] % 2) != (n - 1) % 2);
            report(n * (n - 1) / 2 - sum / 2);
        }
    } else {
        vector<int> vec, res;
        vec.clear(); res.clear();
        for(int S = 0; S < (1 << n); S++){
            if(__builtin_popcount(S) == k){
                vec.push_back(S);
            }
        }

        for(int i = 0; i < m; i++){
            u[i]--; v[i]--;
        }

        memset(mp, 0, sizeof(mp));
        for(int i = 0; i < m; i++){
            mp[u[i]][v[i]] ^= 1;
            mp[v[i]][u[i]] ^= 1;
        }
        for(int i = 1; i <= p; i++){
            int maxn = -1e9, S = 0;
            for(auto it : vec){
                int cnt = 0;
                for(int x = 0; x < n; x++){
                    for(int y = 0; y < n; y++){
                        if((it & (1 << x)) && (it & (1 << y)) && x != y){
                            int qwq = mp[x][y];
                            if(qwq == 1) cnt--;
                            else cnt++;
                        }
                    }
                }
                if(cnt > maxn) {
                    maxn = cnt;
                    S = it;
                }
            }

            if(maxn <= 0) break;
            res.push_back(S);

            for(int x = 0; x < n; x++){
                for(int y = 0; y < n; y++){
                    if((S & (1 << x)) && (S & (1 << y)) && x != y){
                        mp[x][y] ^= 1;
                    }
                }
            }
        }
        int cnt = 0;
        for(int i = 0; i < n; i++) for(int j = 0; j < n; j++) if(mp[i][j]) cnt++;
        report(cnt / 2);
        for(auto it : res) {
            vector<int> q;
            q.clear();
            for(int i = 0; i < n; i++) if((it >> i) % 2 == 1) q.push_back(i + 1);
            invert(q);
        }
    }
}

