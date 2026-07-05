#include "perm.h"
#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
void init(int c, int t) {
    return;
}
int a[30009],b[30009];
vector<int> ans;
std::vector<int> perm(int n){
    ans.clear();ans.resize(n,-1);
    for(int i=0;i<n;i++)a[i]=-1;
    for(int i=0;i<n;i++)b[i]=0;
    int flag=-1;
    for(int i=n-1,mn=INF;i;--i){
        int t=query(0,i-1);
        b[t]=1;a[i]=t;
        if(t<mn)mn=t,ans[i]=t;
        if(!t){flag=i;break;}
    }
    for(int i=0,mn=INF;i<flag;i++){
        int t=query(i+1,n-1);
        b[t]=1;a[i]=t;
        if(t<mn)mn=t,ans[i]=t;
    }
    int l=0,r=n-1,t=n-1;
    while(l<=r){
        while(l<n&&(~ans[l]))++l;
        while(r>=0&&(~ans[r]))--r;
        if(l>r)return ans;
        while(b[t])--t;
        if(a[l]>a[r]){
            ans[l]=t;b[t]=1;
        }
        else{
            ans[r]=t;b[t]=1;
        }
    }
    return ans;
}
