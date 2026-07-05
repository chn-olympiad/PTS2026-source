#include "perm.h"
#include<cstring>
#include<iostream>
#include<unordered_map>
using namespace std;
const int N=3e4+5;

int a[N];
int stck[N],top;

int C;
int n;

void init(int c,int t){
    C=c;
    return;
}
unordered_map<long long,int> mp;

int Query(int l,int r){
    long long h=1LL*l*(1e9)+r;
    if(mp.count(h)){
        return mp[h];
    }
    int tmp=query(l,r);
    // cout<<"ask"<<l<<","<<r<<": "<<tmp<<endl;
    return mp[h]=tmp;
}

int get0(){
    int L=0,R=n-1;
    while(L<R){
        int mid=L+R>>1;
        if(Query(0,mid))R=mid;
        else L=mid+1;
    }
    return L;
}


vector<int> perm(int nn){
    n=nn;
    memset(a,-1,sizeof(a));
    mp.clear();
    top=0;
    int id0;
    if(C==9 || C==10)id0=0;
    else id0=get0();
    a[id0]=0;
    int l=id0,r=id0;
    // cout<<id0<<": "<<0<<endl;
    for(int k=1;k<n-1;k++){
        if(Query(l,r)>k){
            // cout<<stck[top]<<": "<<k<<endl;
            a[stck[top--]]=k;
            continue;
        }
        
        if(Query(0,r)>k){
            while(Query(l,r)<=k){
                l--;
                stck[++top]=l;
            }
            top--;
            // cout<<l<<": "<<k<<endl;
            a[l]=k;
        }else{
            while(Query(l,r)<=k){
                r++;
                stck[++top]=r;
            }
            top--;
            // cout<<r<<": "<<k<<endl;
            a[r]=k;
        }
    }
    vector<int> ans;
    for(int i=0;i<n;i++){
        if(a[i]==-1)a[i]=n-1;
        ans.push_back(a[i]);
    }
    return ans;
}
