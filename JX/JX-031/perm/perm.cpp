#include<bits/stdc++.h>
#include "perm.h"
#define vi vector<int>
#define PII pair<int, int>
#define xx first
#define yy second
using namespace std;
#define rep(i, l, r) for(int i = (l); i <= (r); i ++)
#define per(i, r, l) for(int i = (r); i >= (l); i --)
const int N = 3e4 + 10;
vector<PII> G[N];
int C, ls[N];
void init(int c, int t){
    C = c;
}
inline void add(int l, int r, int x){
    G[l].push_back({r, x});
}
vi perm(int n){
    int l = 0, r = n - 1, mid, L, R, now = 1;
    if(C >= 9 && C <= 10)r = 0;
    while(l <= r){
        mid = l + r >> 1;
        if(query(0, mid) > 0)r = mid - 1, L = R = mid;
        else l = mid + 1;
    }
    rep(i, 0, n - 1)G[i].clear(), ls[i] = -1;
    add(L, R, 0);
    while(now < n){
        int pos, val, ch;
        if(L != 0)ch = ls[L] == -1 ? (ls[L] = query(L, n - 1)) : ls[L];
        else ch = N;
        if(ch > now){
            pos = R + 1;
            for(; ; pos ++){
                val = query(L, pos);
                if(val > now)break;
            }
            R = pos;
        }else{
            pos = L - 1;
            for(; ; pos --){
                val = query(pos, R);
                if(val > now)break;
            }
            L = pos;
        }
        add(pos, pos, now);
        rep(i, now + 1, val - 1)add(L, R, i);
        now = val;
    }
    vi ans(n, 0);
    priority_queue<PII, vector<PII>, greater<PII>> q;
    rep(i, 0, n - 1){
        for(auto j : G[i])q.push(j);
        auto u = q.top();
        q.pop();
        ans[i] = u.yy;
    }
    return ans;
}