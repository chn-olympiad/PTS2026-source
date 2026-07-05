#include<bits/stdc++.h>
#include "perm.h"
int C;
void init(int c,int t){
    C=c;
    return ;
}

std::vector<int> perm(int n) {
    std::vector<int>q;
    if(C>=11&&C<=12){
        int k=0;
        while(query(k,k)==0)k++;
        if(k==0){
            for(int i=0;i<n;i++)q[i]=i;
            return q;
        }
        if(k==n-1){
            for(int i=0;i<n;i++)q[i]=n-1-i;
            return q;
        }
        int l=k,r=k,cnt=0;
        while(l>0&&r<n-1){
            int mm=query(0,r);
            while(cnt<mm){
                q[--l]=++cnt;
            }
            q[++r]=mm;
            mm=query(l,n-1);
            while(cnt<mm){
                q[++r]=++cnt;
            }
            q[--l]=mm;
        }
        while(l>0)q[--l]=++cnt;
        while(r<n-1)q[++r]=++cnt;
        return q;
    }
    q[n-1]=query(0,n-2);
    q[0]=query(1,n-1);
    int cnt=0;
    for(int i=1;i<n-1;i++){
        if(cnt==q[n-1]||cnt==q[0])cnt++;
        q[i]=cnt;
        cnt++;
    }
    return q;
}

//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
