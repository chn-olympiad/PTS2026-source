#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vector<int> pre(n,0),suf(n,0);
    int zero = -1;
    for (int i = 0;i < n;i ++){
        pre[i] = (i != n - 1 ? query(i + 1,n - 1) : 0);
        if (pre[i] == 0){
            zero = i;
            break;
        }
    }
    for (int i = n - 1;i > zero;i --)suf[i] = query(0,i - 1);
    // for (int i = 0;i < n;i ++)
    //     printf("i %d pre %d suf %d\n",i,pre[i],suf[i]);

    vector<int> p(n,0),vis(n,0);
    vector<pair<int,int> > pos;
    p[0] = pre[0];
    vis[pre[0]] = true;
    for (int i = 1;i < zero;i ++){
        if (pre[i] != pre[i - 1]){
            p[i] = pre[i];
            vis[pre[i]] = true;
        }else pos.emplace_back(pre[i],i);
    }
    p[n - 1] = suf[n - 1];
    vis[suf[n - 1]] = true;
    for (int i = n - 2;i > zero;i --){
        if (suf[i] != suf[i + 1]){
            p[i] = suf[i];
            vis[suf[i]] = true;
        }else pos.emplace_back(suf[i],i);
    }
    vis[0] = true;
    // printf("p:");
    // for (auto it : p)printf(" %d",it);
    // printf("\n");
    sort(pos.begin(),pos.end());
    int j = 0;
    for (auto it : pos){
        // printf("(%d,%d)\n",it.first,it.second);
        while (vis[j])j ++;
        vis[j] = true;
        p[it.second] = j;
        // printf("j %d\n",j);
    }
    return p;
}
