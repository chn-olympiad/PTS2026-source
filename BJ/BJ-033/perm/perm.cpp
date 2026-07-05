#include "perm.h"
#include <bits/stdc++.h>
int conf[30005],p0=0;
int pre[30005];
int suf[30005];
int conf2[30005],cnt=0;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::memset(conf,39999,sizeof(conf));
    std::memset(conf2,0,sizeof(conf2));
    std::memset(pre,0,sizeof(pre));
    std::memset(suf,0,sizeof(suf));
    cnt=0;
    /*
    query(0, 3);
    query(3, 4);
    query(1, 5);
    query(3, 5);
    */
    int lsta=n+1;
    int i=1;
    for(;i<n;i++){
        int k=query(i+1-1,n-1);
        if(k!=lsta){
            conf[i]=k;
//            std::cerr<<" co1 : "<<i<<" "<<k<<std::endl;
        }
        lsta=k;
        if(k==0)break;
    }
    lsta=0;p0=i;
    if(i==n-1&&lsta!=0)conf[n]=0,p0=n;
    for(;i<n;i++){
        int k=query(1-1,i-1);
        if(k!=lsta){
            conf[i]=lsta;
//            std::cerr<<" co2 : "<<i<<" "<<lsta<<std::endl;
        }
        lsta=k;
    }
    conf[n]=lsta;
    for(int i=1;i<=n;i++){
        if(conf[i]<=1e8)conf2[++cnt]=conf[i];
    }
    pre[0]=-1;
    for(int i=1;i<=n;i++){
        if(conf[i]<=1e8)pre[i]=conf[i];
        else pre[i]=pre[i-1];
    }
    suf[n+1]=-1;
    for(int i=n;i>=1;i--){
        if(conf[i]<=1e8)suf[i]=conf[i];
        else suf[i]=suf[i-1];
    }
    std::sort(conf2+1,conf2+1+cnt);
    conf2[cnt+1]=-1;
//    for(int i=1;i<=cnt+1;i++)std::cerr<<conf2[i]<<" ";
//    std::cerr<<std::endl;
    int l=p0,r=p0;
    for(int i=0,j=1;i<n;i++){
        while(i<n&&i==conf2[j])i++,j++;
        if(i>=n)break;
        while(l>=1&&conf[l]<=1e8)l--;
        while(r<=n&&conf[r]<=1e8)r++;
        if(l>0&&pre[l]<=i)conf[l]=i;
        else if(r<=n&&suf[r]<=i)conf[r]=i;
        else {

            std::vector<int> ans;
            for(int i=1;i<=n;i++)ans.push_back(conf[i]>1e8?-1:conf[i]);
        }
    }
    std::vector<int> ans;
    for(int i=1;i<=n;i++)ans.push_back(conf[i]);
    return ans;
}
