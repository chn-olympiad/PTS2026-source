#include "perm.h"
void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    std::vector<int> ANS;
    ANS.resize(n);
    int l=0,r=n-1,mid,ans=0;
    while (l<=r){
        mid=(l+r)>>1;
        if (query(0,mid)){ans=mid;r=mid-1;}else{l=mid+1;}
    }
    ANS[ans]=0;
    for (int cur=1,l=ans,r=ans;cur<n;++cur){
        if (!l){ANS[++r]=cur;continue;}
        if (r==n-1){ANS[--l]=cur;continue;}
        if (query(l-1,r)==cur){ANS[++r]=cur;}else{ANS[--l]=cur;}
    }
    return ANS;
}
