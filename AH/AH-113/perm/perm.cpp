#include <bits/stdc++.h>
#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n){

    const int N=3e4+5;

    std::vector<int>ans(n),pre(n),suf(n);
    pre[n-1]=n;int i=n-2;
    while(i>=0&&pre[i+1])pre[i]=query(0,i),i--;
    suf[0]=n;i+=2;
    for(int j=1;j<=i;j++)suf[j]=query(j,n-1);//n-2-i+(i+2)=n


    for(int j=0;j<n;j++)ans[j]=-1;
    for(int j=1;j<n;j++)if(pre[j]!=pre[j-1])ans[j]=pre[j-1];
    for(int j=0;j<n-1;j++)if(suf[j]!=suf[j+1])ans[j]=suf[j+1];


    std::bitset<N>v;v.set();
    for(int j=0;j<n;j++)if(ans[j]!=-1)v[ans[j]]=0;
    std::vector<int>emp;int idx=0;
    for(int j=1;j<n;j++){
        if(ans[j]==-1)emp.push_back(j);
        if(pre[j]!=pre[j-1]){
            while(idx<pre[j]){
                if(v[idx]){
                    ans[emp.back()]=idx;
                    emp.pop_back();
                }
                idx++;
            }
        }
    }



    return ans;
}
