#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define P emplace_back
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
#define pii pair<int, int>
#define fi first
#define se second
#define all(a) a.begin(), a.end()
#define CLEAR(a, v) memset(a, v, sizeof(a))
const int N = 3e4 + 5;
void init(int c, int t) {}
vector<pii> res; vector<int> rem; int vis[N], ans[N];
int qry(int l, int r) {if(l > r) return 0; return query(l - 1, r - 1);}
std::vector<int> perm(int n) {
    res.clear(), rem.clear(); rep(i, 0, n + 1) vis[i] = 0, ans[i] = -1;
    int p = 0, Mn = n + 1;
    rep(i, 1, n) {
        int ret = qry(i + 1, n);
        if(ret < Mn) Mn = ret, ans[i] = ret, res.P(ret, i), vis[ret] = 1;
        if(ret == 0) {p = i; break;}
    }
    Mn = n + 1;
    per(i, n, p + 1) {
        int ret = qry(1, i - 1);
        if(ret < Mn) Mn = ret, ans[i] = ret, res.P(ret, i), vis[ret] = 1;
    }
    rep(i, 0, n - 1) if(!vis[i]) rem.P(i);
    sort(all(res)), reverse(all(res));
    for(auto [x, pos] : res) {
        if(pos > p) {
            int q = pos - 1; 
            while(ans[q] == -1) ans[q] = rem.back(), rem.pop_back(), q--;
        }
        if(pos < p) {
            int q = pos + 1; 
            while(ans[q] == -1) ans[q] = rem.back(), rem.pop_back(), q++;
        }
    }
    vector<int> anss; rep(i, 1, n) anss.P(ans[i]); return anss;
}