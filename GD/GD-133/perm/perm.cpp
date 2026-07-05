#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define rep(i, a, b) for(int i = (a) ; i <= (b) ; i++)
void init(int c, int t){

}
map<pair<int, int>, int> mp;
int ask(int l, int r, int n){
    if(l == 0 && r == n - 1) return n;
    if(mp.count({l, r})) return mp[{l, r}];
    return mp[{l, r}] = query(l, r);
}
int pos[200000 + 10];
int fa[200000 + 10], flag[200000 + 10];
int Find(int x){
    return fa[x] == x ? x : fa[x] = Find(fa[x]);
}
vector<int> perm(int n){
    mp.clear();
    vector<int> ans(n);
    rep(i, 0, n){
        fa[i] = i;
        flag[i] = 0;
        pos[i] = 0;
        if(i < n) ans[i] = 0;
    }
    int idx = n - 1;
    while(idx >= 0 && ask(0, idx, n) > 0)
        idx--;
    idx++;
    pos[0] = idx;
    ans[idx] = 0;
    flag[0] = 1;
    fa[idx] = idx + 1;
    int cur = ask(0, idx, n);
    int r = idx + 1;
    while(r < n){
        int que = ask(0, r, n);
        if(que > cur){
            flag[cur] = 1;
            pos[cur] = r;
            ans[r] = cur;
            fa[r] = r + 1;
            cur = que;
        }
        r++;
    }
    cur = ask(idx, n - 1, n);
    rep(i, 0, cur - 1){
        if(!flag[i])
            pos[i] = idx;
    }
    int l = idx - 1;
    while(l >= 0){
        int que = ask(l, n - 1, n);
        if(que > cur){
            flag[cur] = 1;
            pos[cur] = l;
            ans[l] = cur;
            fa[l] = l + 1;
            rep(i, cur + 1, que - 1)
                if(!flag[i])
                    pos[i] = l;
            cur = que;
        }
        l--;
    }
    rep(i, 0, n - 1){
        if(flag[i]) continue;
        int x = Find(pos[i]);
        ans[x] = i;
        fa[x] = x + 1;
    }
    return ans;
}