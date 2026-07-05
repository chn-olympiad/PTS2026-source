#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){
    
}
vector<int> perm(int n){
    int l=0,r=n-1,loc0,num=1;
    bool f[30005];
    vector<int> a(n,0);
    while(l<=r){
        printf("%d %d\n",l,r);
        int mid=(l+r)/2;
        if(query(mid,r)!=0){
            loc0=mid;
            l=mid+1;
        }
        else r=mid-1;
    }
    a[loc0]=0;
    f[0]=true;
    l=loc0,r=loc0;
    while(l>=1||r<n-1){
        if(l!=0){
            l--;
            int q=query(l,r);
            if(query(l,r)!=num){
                a[l]=num;
                f[num]=true;
                num=q;
            }
        }
        if(r!=n-1){
            r++;
            int q=query(l,r);
            if(query(l,r)!=num){
                a[r]=num;
                f[num]=true;
                num=q;
            }
        }/*
        l++;
        if(l!=0){
            l--;
            int q=query(l,r);
            if(query(l,r)!=num){
                a[l]=num;
                f[num]=true;
                num=q;
            }
        }
        r--;
        if(r!=n-1){
            r++;
            int q=query(l,r);
            if(query(l,r)!=num){
                a[r]=num;
                f[num]=0;
                num=q; AFOed-_-
            }I love ccf       
        }*/
    }
    num=0;
    for(int i=0;i<n;i++){
        if(i!=loc0&&a[i]==0){
            while(f[num]) num++;
            a[i]=num;
            f[num]=true;
        }
    }
    return a;
}