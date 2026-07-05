#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int T){

}
vector<int> perm(int n){
    vector<int> pre(n), suf(n), pl(n, -1), ans(n, -1);
    auto get = [&](int l, int r){
        return min(pre[r], suf[l]);
    };
    pre[n-1] = n;
    int pl0 = -1;
    for(int i = n-2; i >= -1; i--){
        if(i >= 0)pre[i] = query(0, i);
        if(i == -1 || !pre[i]){
            pl0 = i+1;
            suf[0] = n;
            for(int j = 1; j <= pl0; j++)suf[j] = query(j, n-1);
            break;
        }
        if(pre[i] < pre[i+1])pl[pre[i]] = i+1;
    }
    ans[pl0] = 0;
    int l = pl0, r = pl0;
    int now = 1;
    vector<int> empty;
    while(l > 0 || r < n-1){
        if(now == n-1){
            if(l > 0)ans[--l] = now++;
            else ans[++r] = now++;
            break;
        }
        int nowl = now, nowr = pre[r] - 1;
        while(nowl <= nowr){
            if(suf[l-1] > suf[l])ans[--l] = nowl++;
            else empty.emplace_back(--l);
            while(nowl < suf[l] && nowl <= nowr){
                ans[empty.back()] = nowl++;
                empty.pop_back();
            }
        }
        now = nowr + 1;
        if(now == n)break;
        for(int i = r+1; i < pl[now]; i++)empty.emplace_back(i);
        r = pl[now];
        for(int i = now+1; i < get(l, r); i++)ans[empty.back()] = i, empty.pop_back();
        ans[r] = now++;
        now = get(l, r);
    }
    while(now < n){
        ans[empty.back()] = now++;
        empty.pop_back();
    }
    return ans;
}
