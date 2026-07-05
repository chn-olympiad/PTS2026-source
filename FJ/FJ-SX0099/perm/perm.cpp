#include <bits/stdc++.h>
#include "perm.h"
//64.735 pts?
// freopen
// ^ xiyinduzheyueduxingqu.
void init(int c,int t){
    //D2 score yisi is D1 de haojibei zemehuishine()
    // recall recall recall recall recollector
    // jiaosuanshipaohuixuanshou.
    // yeyao "womenshengfangzhidaoshijieqingpi!"
    // I like lty zyl yh.
    // woyaoshang FJ shengxuan mihuoxingweidashang!
}
int lb_l[30005];
int lb_r[30005];
int lb_ml[30005],lb_mr[30005];
std :: set<std :: pair<int,int> > lb_s[30005];
std :: vector<int> perm(int n){
    std :: vector<int> ans;
    const int inf = 1e9 + 712;
    for(int i = 0;i < n;i++) lb_l[i] = lb_ml[i] = 0,lb_r[i] = lb_mr[i] = n - 1;
    int l = 0,r = n - 1;
    while(l < r){
        int mid = (l + r >> 1);
        //assert(0 <= l && l <= mid && mid < n);
        //printf("%d %d\n",l,mid);
        if(query(l,mid)) r = mid;
        else l = mid + 1;
        //puts("o");
    }
    int hf = l;
    lb_l[0] = lb_r[0] = hf;
    for(int i = hf;i;i--){
        //assert(0 <= i && i <= n - 1);
        int x = query(i,n - 1);
        //if(i == 4) printf("]]]%d\n",x);
        lb_ml[x - 1] = std :: max(lb_ml[x - 1],i);
        lb_r[x] = i - 1;
    }
    for(int i = hf;i < n - 1;i++){
        //assert(0 <= i && i <= n - 1);
        int x = query(0,i);
        lb_mr[x - 1] = std :: min(lb_mr[x - 1],i);
        lb_l[x] = i + 1;
    }
    lb_r[n - 1] = std :: min(lb_r[n - 1],lb_mr[n - 1]);
    for(int i = n - 2;~i;i--){
        lb_r[i] = std :: min(lb_r[i],lb_mr[i] = std :: min(lb_mr[i],lb_mr[i + 1]));
    }
    lb_l[n - 1] = std :: max(lb_l[n - 1],lb_ml[n - 1]);
    for(int i = n - 2;~i;i--){
        lb_l[i] = std :: max(lb_l[i],lb_ml[i] = std :: max(lb_ml[i],lb_ml[i + 1]));
        /*if(i == 26){
            //printf("txjs %d %d\n",lb_l[i],lb_ml[i]);
        }*/
    }
    for(int i = 0;i < n;i++){
            //printf("%d %d %d\n",i,lb_l[i],lb_r[i]);
        lb_s[lb_l[i]].insert(std :: make_pair(lb_r[i],i));
    }
    for(int i = 0;i < n;i++){
        if(lb_s[i].empty()) continue;
        //printf("%d",i);
        auto it = lb_s[i].begin();
        ans.push_back(it -> second);
        lb_s[i].erase(it);
        if(lb_s[i].size() > lb_s[i + 1].size()){
            lb_s[i].swap(lb_s[i + 1]);
        }
        for(auto x : lb_s[i]){
            lb_s[i + 1].insert(x);
        }
        lb_s[i].clear();
    }

    //puts("");for(int x : ans) printf("%d ",x);
    return ans;
}
