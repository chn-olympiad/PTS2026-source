#include <bits/stdc++.h>
#include "perm.h"

void init(int c,int t){
    return ;
}

std::vector<int> perm(int n){
    std::vector<int> a;
    std::queue<int> q;
    for(int i=1;i<=n;i++){
        a.push_back(-1);
    }
    int l=0,r=n-1,pp=-1;
    while(l<=r){
        int mid=(l+r)/2;
        if(query(l,mid)==0) l=mid+1;
        else r=mid-1,pp=mid;
    }
    int L=pp,R=pp,p=1;
    a[pp]=0;
    while(p<n){
        l=0,r=L-1,pp=-1;
        if(l<=r){
            int su=0;
            while(l<=r){
                int mid=(l+r)/2;
                int sum=query(mid,R);
                if(sum<=p) r=mid-1;
                else l=mid+1,pp=mid,su=sum;
            }
            if(pp!=-1){
                a[pp]=p;
                for(int i=pp+1;i<L;i++) q.push(i);
                for(int i=p+1;i<su;i++){
                    a[q.front()]=i;
                    q.pop();
                }
                L=pp;
                p=su;
                continue;
            }
        }
        l=R+1,r=n-1,pp=-1;
        if(l<=r){
            int su=0;
            while(l<=r){
                int mid=(l+r)/2;
                int sum=query(L,mid);
                if(sum<=p) l=mid-+1;
                else r=mid-1,pp=mid,su=sum;
            }
            if(pp!=-1){
                a[pp]=p;
                for(int i=R+1;i<pp;i++) q.push(i);
                for(int i=p+1;i<su;i++){
                    a[q.front()]=i;
                    q.pop();
                }
                R=pp;
                p=su;
                continue;
            }
        }
    }
    return a;
}
