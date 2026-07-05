#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
queue<int> q;
map<pair<int,int>,int> mp;
void init(int c,int t){}
int Query(int l,int r){
    if (mp.count({l,r})) return mp[{l,r}];
    return mp[{l,r}] = query(l,r);
}
vector<int> perm(int n){
    mp.clear();
    vector<int> ans(n);
    int l = 0,r = n - 1;
    while (l < r){
        int mid = (l + r) / 2;
        if (Query(l,mid)) r = mid;
        else l = mid + 1;
    }
    ans[l] = 0;
    int cnt = 1;
    for (int i = 1; i < n; i++){
        int al = Query(0,r),ar = Query(l,n - 1);
        if (al != i && ar != i){
            ans[q.front()] = i;
            q.pop();
            continue;
        }
        if (al != i){
            int cur = 0;
            for (int j = 15; j >= 0; j--) if (cur + (1 << j) < l && Query(cur + (1 << j),r) != i) cur += (1 << j);
            ans[cur] = i;
            for (int j = cur + 1; j < l; j++) q.push(j);
            l = cur;
            cnt++;
        }
        if (ar != i){
            int cur = n - 1;
            for (int j = 15; j >= 0; j--) if (cur - (1 << j) > r && Query(l,cur - (1 << j)) != i) cur -= (1 << j);
            ans[cur] = i;
            for (int j = r + 1; j < cur; j++) q.push(j);
            r = cur;
            cnt++;
        }
    }
    return ans;
}//💯 pls