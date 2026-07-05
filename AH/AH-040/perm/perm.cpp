/*

    The end of the travel.
    Good luck & Have fun.
    wish bhy & cjl win.

*/

#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e4 +10;

int p[N],vis[N],num[N];
queue <int> q;
set <int> s;
int l,r,mex;

void init(int c, int t) {
    return;
}

void solve1(){
    while(l > 0){
        l --;
        int val = query(l,r);
        if(val > mex){
            p[l] = mex,vis[mex] = 1,mex = val;return;
        }
    }
}

void solve2(int n){
    while(r < n - 1){
        r ++;
        int val = query(l,r);
        if(val > mex){
            p[r] = mex,vis[mex] = 1,mex = val;return;
        }
    }
}

std::vector<int> perm(int n) {
    memset(p,0,sizeof(p));
    memset(vis,0,sizeof(vis));s.clear();
    l = 0,r = n - 1;

    while(l < r){
        int mid = (l + r) >> 1;
        if(query(l,mid) == 0) l = mid + 1;
        else r = mid;
    }vis[0] = 1;
    int p0 = l;mex = 1;
    while(0 < l || r < n - 1){
        if(l == 0) solve2(n);
        else if(r == n - 1) solve1();
        else if(query(0,r) > mex) solve1();
        else solve2(n);
    }
    int tot = 0,tp = 0;
    for(int i = 0;i < n;i ++) if(!vis[i]) s.insert(i);
    int mx = 0;
    for(int i = 0;i < p0;i ++){
        if(p[i]) mx = p[i];
        else{
            auto it = s.upper_bound(mx);
            p[i] = *it;s.erase(it);
        }
    }mx = 0;
    for(int i = n - 1;i > p0;i --){
        if(p[i]) mx = p[i];
        else{
            auto it = s.upper_bound(mx);
            p[i] = *it;s.erase(it);
        }
    }
    vector <int> per;
    for(int i = 0;i < n;i ++) per.push_back(p[i]);
    return per;
}
