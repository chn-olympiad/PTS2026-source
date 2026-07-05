#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int query(int l,int r);
void init(int c, int t){
    return;
}
std::vector<int> perm(int n){
    vector<int>a;
    vector<bool>b;
    a.resize(n,-1);
    b.resize(n);
    int l=0,r=n-1,last=n,k=n-1;
    a[0]=query(1,n-1);
    b[a[0]]=1;
    while(l<r){
        if(a[l]==-1){
            a[l]=query(l+1,r);
            if(b[a[l]]){
                while(b[k])k--;
                a[l]=k;
            }
            b[a[l]]=1;
        }
        if(a[r]==-1){
            a[r]=query(l,r-1);
            if(b[a[r]]){
                while(b[k])k--;
                a[r]=k;
            }
            b[a[r]]=1;
        }
        if(a[l]<a[r])r--;
        else l++;
    }
    a[l]=0;
    return a;
}
