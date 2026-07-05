#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

int Tid;

void init(int c, int t){
    Tid = c;
    return;
}

int n;

const int N = 30009;

bool vis[N];
vector<int> kk;

vector<int> perm(int n){
    kk.clear();
    memset(vis, 0, sizeof(vis));
    ::n = n;
    vector<int> ans(n, -1);
    int l = 0, r = n-1, lx = query(1, n-1), rx = query(0, n-2);
    ans[0] = lx; ans[n-1] = rx;
    while(l+1 < r){
        if(lx < rx){
            int x = query(l, r-2);
            if(x == rx){
                // ans[r-1] = F();
                kk.push_back(r-1);
                r--;
            }else{
                ans[r-1] = x;
                r--; rx = x;
            }
        }else{
            int x = query(l+2, r);
            if(x == lx){
                // ans[l+1] = F();
                kk.push_back(l+1);
                l++;
            }else{
                ans[l+1] = x;
                l++; lx = x;
            }
        }
    }
    for(int i : ans) if(i != -1) vis[i] = 1;
    int cc = 0;
    for(int i = 0; i < n; i++){
        if(!vis[i]){
            // cerr<<"sy "<<i<<endl;
            // cc++;
            ans[kk.back()] = i;
            kk.pop_back();
        }
    }
    // cerr<<"cc: "<<cc<<endl;
    // cerr<<"kk: "<<kk.size()<<endl;
    // printf("ans: ");
    // for(int i : ans){
    //     printf("%d ", i);
    // }
    // puts("");
    return ans;
}