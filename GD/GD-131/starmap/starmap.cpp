#include <bits/stdc++.h>
#include "starmap.h"
#define pb emplace_back
#define pii pair <int, int>
#define chkmx(a, b) (a = max(a, (b)))
#define chkmn(a, b) (a = min(a, (b)))
using namespace std;
const int N = 500 + 5, T = 500;
int mp[N][N];
random_device rd;
mt19937_64 rnd(rd());
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    memset(mp, 0, sizeof(mp));
    vector <vector <int>> out;
    int ans = 0;
    for (int i = 0; i < m; i ++){
        int a = u[i], b = v[i];
        ans += (mp[min(a, b)][max(a, b)] = 1);
    }
    int cnt = T;
    while (cnt -- && out.size() < p){
        vector <int> ar; for (int i = 1; i <= n; i ++) ar.pb(i);
        shuffle(ar.begin(), ar.end(), rnd);
        ar.erase(ar.begin() + k, ar.end());
        int tot = 0;
        for (auto p : ar){
            for (auto to : ar) if (to > p){
                if (mp[p][to]) tot --;
                else tot ++;
            }
        }
        if (tot > 0){
            for (auto p : ar){
                for (auto to : ar) if (to > p){
                    mp[p][to] = 1- mp[p][to];
                }
            }
            ans += tot, out.pb(ar);
            cnt = T;
        }
    }
    report(ans);
    for (auto v : out) invert(v);
}
