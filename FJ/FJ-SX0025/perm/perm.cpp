#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4;
void init(int c, int t) {
    return;
}
int a[N+2],flag[N+2];
vector<int> perm(int n) {
    for(int i=0;i<n;i++){
        flag[i]=0;
        a[i]=0;
    }
    int pos=n-1;
    for(int i=0;i<n-1;i++){
        a[i]=query(i+1,n-1);
        if(a[i]==0){
            pos=i;
            break;
        }
    }
    for(int i=n-1;i>pos;i--) a[i]=query(0,i-1);
    vector<int> p(n,0);
    p[pos]=0;
    p[0]=a[0];
    p[n-1]=a[n-1];
    flag[0]=1;
    flag[a[0]]=1;
    flag[a[n-1]]=1;
    for(int i=1;i<pos;i++){
        if(a[i]!=a[i-1]){
            p[i]=a[i];
            flag[a[i]]=1;
        }
    }
    for(int i=n-2;i>pos;i--){
        if(a[i]!=a[i+1]){
            p[i]=a[i];
            flag[a[i]]=1;
        }
    }
    int x=p[0],y=p[n-1];
    int l=1,r=n-2;
    for(int i=n-1;i>0;i--) if(!flag[i]){
        while(p[l]!=0){
            x=p[l];
            l++;
        }
        while(p[r]!=0){
            y=p[r];
            r--;
        }
        if((x>y&&l<pos)||r<=pos){
            p[l]=i;
            l++;
        }
        else{
            p[r]=i;
            r--;
        }
    }
    // for(int i=0;i<n;i++) cout<<a[i]<<" ";
    // cout<<"\n";
    // for(int i=0;i<n;i++) cout<<p[i]<<" ";
    // cout<<"\n";
    return p;
}
