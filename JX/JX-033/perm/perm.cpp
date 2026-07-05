#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
unordered_map<int,unordered_map<int,int> >mp;

void init(int c,int t){
    return;
}
int cz(int l,int r,int x){
    int mid;
    if(x==0)l=0,r=n-1;
    if(x!=0){
        int al,ar;
        if(mp[l][n-1])al=mp[l][n-1];
        else {
            al=query(l,n-1);
            mp[l][n-1]=al;
        }
        if(mp[1][r])ar=mp[1][r];
        else {
            ar=query(1,r);
            mp[1][r]=ar;
        }
        if(al!=x && ar!=x){
            for(int i=l;i<=r;i++){
                if(a[i]!=-1){
                    a[i]=x;
                    return -1;
                }
            }
        }else if(al==x){
            l=0;
        }
        else if(ar==x){
            r=n-1;
        }
    }
    int ans=0;
    while(l<=r){
        mid=(l+r)/2;
        int v;
        if(mp[l][mid])v=mp[l][mid];
        else {
            v=query(l,mid);
            mp[l][mid]=v;
        }
        if(v!=x)ans=mid,r=mid-1;
        else l=mid+1;
    }
    return ans;
}
vector<int> perm(int n){
    vector<int>a(n);
    for(int i=0;i<n;i++)a[i]=n-1;
    int lm=n-1,rm=0;
    for(int i=0;i<n-1;i++){
        int id=cz(lm,rm,i);
        if(id!=-1){
            a[id]=i;
            lm=min(lm,i),rm=max(rm,i);
        }
    }
    return a;
}
