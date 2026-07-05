#include<bits/stdc++.h>
#include<vector>
#include"perm.h"
void init(int c,int t){
    return ;
}
std::vector<int> perm(int n){
    std::vector<int>ans(n),bk(n),stk;
    int tp=0;
    for(int i=0;i<n;i++)bk[i]=0,ans[i]=n;
    int p,mex=n;
    for(int i=0;i<n-1;i++){
        int x=query(i+1,n-1);
        if(x<mex)ans[i]=x,mex=x,bk[x]=1;
        if(mex==0){
            p=i;
            break;
        }
        else p=i+1;
    }
    mex=n;
    for(int i=n-1;i>p;i--){
        int x=query(0,i-1);
        if(x<mex)ans[i]=x,mex=x,bk[x]=1;
        if(mex==0)break;
    }
    for(int i=0;i<n;i++)if(bk[i]==0)stk.push_back(i),tp++;
    int l=0,r=n-1,pr1,pr2;
    for(int i=tp;i>=1;i--){
        while(ans[l]!=n)pr1=ans[l],l++;
        while(ans[r]!=n)pr2=ans[r],r--;
        if(pr1>=pr2)ans[l]=stk[i-1];
        else ans[r]=stk[i-1];
    }
    return ans;
}
