#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 3e4 + 3;
int n;
int a[N], mn[N];
bool vis[N];

void init(int c, int t){}
int res[N];
vector<int> pos[N];
int stk[N], p;

void cls(){
    memset(a, -1, sizeof a);
    memset(mn, 0, sizeof mn);
    memset(vis, 0, sizeof vis);
    memset(res, 0, sizeof res);
    for(int i = 0; i < N; i++)pos[i].clear();
    p = 0;
}

int ask(int l, int r){
    return query(l - 1, r - 1);
}

void getansl(int l, int r, int vl, int vr){
    // cerr<<"l\n";
    res[l] = 1;
    res[r] = vr;
    for(int i = l + 1; i < r; i++)
        res[i] = ask(l, i);
    for(int i = l; i <= r; i++)
        if(res[i] != res[i - 1])
            a[i] = res[i - 1], vis[a[i]] = 1;
        else mn[i] = res[i] + 1;
}

void getansr(int l, int r, int vl, int vr){
    // cerr<<"r\n";
    res[r] = 1;
    res[l] = vl;
    for(int i = l + 1; i < r; i++)
        res[i] = ask(i, r);
    for(int i = l; i <= r; i++)
        if(res[i] != res[i + 1])
            a[i] = res[i + 1], vis[a[i]] = 1;
        else mn[i] = res[i] + 1;
}

void solve(int l, int r, int mex, int vl, int vr){
    // cerr<<l<<' '<<r<<endl;
    int v1 = vl, v2 = vr;
    if(l > r)return;
    if(l == r)return a[l] = 0, vis[0] = 1, void();
    if(v1 == -1)v1 = ask(l + 1, r);
    if(v2 == -1)v2 = ask(l, r - 1);
    // cerr<<'\t'<<v1<<' '<<v2<<endl;
    if(v1 == 0)
        return getansl(l, r, 1, v2);
    if(v2 == 0)
        return getansr(l, r, v1, 1);
    if(v1 < mex)a[l] = v1, vis[v1] = 1;
    else mn[l] = mex + 1;
    if(v2 < mex)a[r] = v2, vis[v2] = 1;
    else mn[r] = mex + 1;
    if(v1 == v2 && v2 == mex)solve(l + 1, r - 1, min(v1, v2), -1, -1);
    if(v1 < v2)solve(l, r - 1, v2, v1, -1);
    if(v1 > v2)solve(l + 1, r, v1, -1, v2);
}

vector<int> perm(int n){
    // cerr<<";;;;;\n";
    cls();
    solve(1, n, n, -1, -1);
    for(int i = 1; i <= n; i++)
        if(a[i] == -1)
            pos[mn[i]].emplace_back(i);
    for(int i = 0; i < n; i++){
        // cerr<<i<<endl;
        for(int x: pos[i])stk[++p] = x;
        if(vis[i])continue;
        a[stk[p--]] = i;
    }
    vector<int> ans;
    for(int i = 1; i <= n; i++)
        ans.emplace_back(a[i]);
    // cerr<<"returned\n";
    return ans;
}