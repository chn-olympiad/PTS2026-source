#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int maxn=30005;

void init(int c, int t) {
    return;
}
bool vis[maxn];
std::vector<int> perm(int n) {
    vector<int> res;
    for(int i=0;i<n;++i) res.emplace_back(0);
    for(int i=0;i<n;++i) vis[i]=0;
    int top=n-1;
    int l=0  ,vl=res[l]=query(1,n-1);l++;vis[vl]=1;
    int r=n-1,vr=res[r]=query(0,n-2);r--;vis[vr]=1;
    while(l<=r){
        if(vl<vr){
            int tmp=query(0,r-1);
            if(tmp<vr){
                vr=res[r]=tmp;
                r--;vis[vr]=1;
            }else{
                assert(tmp==vr);
                while(vis[top]) --top;
                res[r]=top;
                r--;vis[top]=1;
            }
        }else{
            int tmp=query(l+1,n-1);
            if(tmp<vl){
                vl=res[l]=tmp;
                l++;vis[vl]=1;
            }else{
                assert(tmp==vl);
                while(vis[top]) --top;
                res[l]=top;
                l++;vis[top]=1;
            }
        }
    }
    return res;
}