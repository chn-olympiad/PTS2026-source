#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C,T;
int p;
std::vector<int> ans,pos,bk1,bk2;
int ask(int l,int r){
    return min(bk2[l],bk1[r]);
}
void init(int c, int t) {
    C=c; T=t;
    return;
}
std::vector<int> perm(int n) {
    ans=std::vector<int>(n,-1);
    n=ans.size();
    bk1.resize(n);
    bk2.resize(n);
    pos.clear();
    p=0;
    bk1[n-1]=n;
    for(int i=n-2;i>=0;i--){
        bk1[i]=query(0,i);
        if(!bk1[i]){
            p=i+1;
            break;
        }
    }
    ans[p]=0;
    for(int i=p;i>0;i--){
        bk2[i]=query(i,n-1);
    }
    bk2[0]=n;
    for(int me=1,l=p,r=p;me<n;){
        int op=ask(l,n-1)>me;
        if(op){
            for(int i=r+1;i<n;i++){
                int ret=ask(l,i);
                if(ret>me){
                    r=i;
                    ans[r]=me;
                    break;
                }
                pos.push_back(i);
            }
        }else{
            for(int i=l-1;i>=0;i--){
                int ret=ask(i,r);
                if(ret>me){
                    l=i;
                    ans[l]=me;
                    break;
                }
                pos.push_back(i);
            }
        }
        int nw=ask(l,r);
        for(int i=me+1;i<nw;i++){
            ans[pos.back()]=i;
            pos.pop_back();
        }
        me=nw;
    }
    return ans;
}
