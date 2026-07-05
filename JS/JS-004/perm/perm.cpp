#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){
    return;
}
vector<int> perm(int n){
    vector<int> ans(n),vis(n); int it=n-1;
    for(int i=0;i<n;i++) vis[i]=0;
    int l=0,r=n-1;
    ans[l]=query(l+1,r); vis[ans[l]]=1;
    ans[r]=query(l,r-1); vis[ans[r]]=1;
    int minl=ans[l],minr=ans[r];
    while(l<r-1){
        if(minl<minr){
            int tmp=query(l,r-2);
            if(tmp<minr){
                ans[r-1]=tmp; vis[ans[r-1]]=1;
            }
            else{
                while(vis[it]) it--;
                ans[r-1]=it; vis[ans[r-1]]=1;
            }
            r--;
            minr=min(minr,ans[r]);
        }
        else{
            int tmp=query(l+2,r);
            if(tmp<minl){
                ans[l+1]=tmp; vis[ans[l+1]]=1;
            }
            else{
                while(vis[it]) it--;
                ans[l+1]=it; vis[ans[l+1]]=1;
            }
            l++;
            minl=min(minl,ans[l]);
        }
    }
    return ans;
}
