#include<bits/stdc++.h>
#include "starmap.h"
#define vi vector<int>
using namespace std;
#define rep(i, l, r) for(int i = (l); i <= (r); i ++)
#define per(i, r, l) for(int i = (r); i >= (l); i --)
const int N = 510;
int C, cnt;
bool e[N][N];
vector<vi> ans;
void init(int c, int t) {
    C = c;
}
int ch(int n){
    int ans = 0;
    rep(i, 1, n)rep(j, i + 1, n)ans += e[i][j];
    return ans;
}
int mi;
vi fi, now;
void dfs(int x, int c, int s, int n, int k){
    if(c == k){
        if(s <= mi){
            fi = now;
            mi = s;
        }
        return;
    }
    if(x == n + 1 || s > mi || c + n - x + 1 < k)return;
    dfs(x + 1, c, s, n, k);
    c ++;for(auto i : now)if(e[i][x])s ++;
    now.push_back(x);
    dfs(x + 1, c, s, n, k);
    now.pop_back();
}
bool upd(int n, int k){
    mi = N * N;
    now.clear();
    dfs(1, 0, 0, n, k);
    if(mi * 2 >= k * (k - 1) / 2)return 0;
    for(auto i : fi)
        for(auto j : fi){
            if(i == j)continue;
            e[i][j] = !e[i][j];
        }
    ans.push_back(fi);
    cnt ++;
    return 1;
}
void starmap(int n, int m, int k, int p, vi u, vi v){
    rep(i, 1, n)rep(j, 1, n)e[i][j] = 0;
    rep(i, 0, m - 1)e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    ans.clear();
    cnt = 0;
    while(upd(n, k)){if(cnt == p)break;}
    report(ch(n));
    for(auto i : ans)invert(i);
}